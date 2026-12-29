#include "HeaderFile.h"
#include "Menufont.h"

/* OLED 驱动内部对象：菜单直接往显存里画，最后统一刷新一次。 */
extern unsigned char OLED_GRAM[144][8];

/* oledfont.h 里的 8x16 ASCII 字模，用于 Going 和数字选项。
 * oledfont.h 已经由 oled.c 包含，这里只声明，不再重复包含该头文件。 */
extern const unsigned char asc2_1608[][16];

#define Menu_Screen_Width   128
#define Menu_Visible_Rows   3
#define Menu_Title_Height   16
#define Menu_Row_Height     16
#define Menu_Text_X         12
#define Menu_Max_Depth      4

/* 菜单文字：Chinese_Text 非 0 时画 Menufont.h 的 16x16 汉字；
 * 否则画 Ascii_Text 的 8x16 ASCII 字符串。 */
typedef struct
{
    const uint8_t *Chinese_Text;
    uint8_t Chinese_Length;
    const char *Ascii_Text;
} Menu_Label;

/* 一个节点是一页：Title 既是本页标题，也是父页面里那一行的文字。
 * First_Child 是第一个子节点在 Menu_Node_Table[] 中的下标。
 * Child_Count 为 0 的页面就是最后的 Going 页。 */
typedef struct
{
    Menu_Label Title;
    uint8_t First_Child;
    uint8_t Child_Count;
} Menu_Node;

/* B1 返回时保存的状态：父页面、父光标、父页面列表滚动起点。 */
typedef struct
{
    uint8_t Page_Index;
    uint8_t Row_Index;
    uint8_t List_Start_Index;
} Menu_Return_Frame;

/* ----------------------------------------------------------------------------
 * 菜单文字（Menufont.h 中的 G_xxx 编号）
 * -------------------------------------------------------------------------- */
static const uint8_t Label_Main_Menu[]    = {G_ZHU, G_CAI, G_DAN};                         /* 主菜单 */
static const uint8_t Label_Basic_Trace[]  = {G_JI_BASE, G_CHU_BASE, G_XUN, G_JI};           /* 基础循迹 */
static const uint8_t Label_Scene[]        = {G_SAI, G_DAO, G_CHANG, G_JING};                /* 赛道场景 */
static const uint8_t Label_Figure_Eight[] = {G_BA, G_ZI, G_LU, G_XIAN, G_SHE, G_ZHI};       /* 八字路线设置 */
static const uint8_t Label_Ball_Route[]   = {G_QU, G_QIU, G_LU, G_XIAN, G_SHE, G_ZHI};      /* 取球路线设置 */
static const uint8_t Label_A_Start[]      = {G_A, G_DIAN, G_CHU_OUT, G_FA};                 /* A点出发 */
static const uint8_t Label_D_Start[]      = {G_D, G_DIAN, G_CHU_OUT, G_FA};                 /* D点出发 */

static const char Menu_Going_Text[] = "Going";

/* ----------------------------------------------------------------------------
 * 菜单树
 * ----------------------------------------------------------------------------
 * 0 主菜单
 *   |-- 1 基础循迹            （最后一页，显示 Going）
 *   `-- 2 赛道场景
 *       |-- 3 八字路线设置
 *       |   |-- 5 A点出发      （最后一页，显示 Going）
 *       |   `-- 6 D点出发      （最后一页，显示 Going）
 *       `-- 4 取球路线设置
 *           |-- 7  1,2,5       （最后一页，显示 Going）
 *           |-- 8  1,3,5
 *           |-- 9  2,4,5
 *           |-- 10 3,4,5
 *           |-- 11 1,2,6
 *           |-- 12 1,3,6
 *           |-- 13 2,4,6
 *           `-- 14 3,4,6
 *
 * 同一父节点的子节点必须在数组里连续存放。
 * Child_Count == 0 时，页面内容统一居中显示 Going。
 * -------------------------------------------------------------------------- */
static const Menu_Node Menu_Node_Table[] =
{
    {{Label_Main_Menu,    3, 0}, 1, 2},
    {{Label_Basic_Trace,  4, 0}, 0, 0},
    {{Label_Scene,        4, 0}, 3, 2},
    {{Label_Figure_Eight, 6, 0}, 5, 2},
    {{Label_Ball_Route,   6, 0}, 7, 8},
    {{Label_A_Start,      4, 0}, 0, 0},
    {{Label_D_Start,      4, 0}, 0, 0},
    {{0, 0, "1,2,5"}, 0, 0},
    {{0, 0, "1,3,5"}, 0, 0},
    {{0, 0, "2,4,5"}, 0, 0},
    {{0, 0, "3,4,5"}, 0, 0},
    {{0, 0, "1,2,6"}, 0, 0},
    {{0, 0, "1,3,6"}, 0, 0},
    {{0, 0, "2,4,6"}, 0, 0},
    {{0, 0, "3,4,6"}, 0, 0}
};

/* 菜单测试开关：上电默认 1，只运行菜单；以后测试完改成 0 可恢复小车循迹。 */
volatile uint8_t Menu_Test_Mode = 1;

/* ----------------------------------------------------------------------------
 * 菜单状态
 * -------------------------------------------------------------------------- */
static uint8_t Menu_Current_Page_Index = 0;
static uint8_t Menu_Selected_Row_Index = 0;
static uint8_t Menu_List_Start_Index = 0;
static Menu_Return_Frame Menu_Return_Stack[Menu_Max_Depth];
static uint8_t Menu_Return_Depth = 0;

/* ----------------------------------------------------------------------------
 * 底层绘制：全部只往 OLED_GRAM 写，不在这里刷新屏幕。
 * -------------------------------------------------------------------------- */
static void Menu_Draw_Glyph16(uint8_t X0, uint8_t Y0,
                              const uint8_t *Glyph, uint8_t Mode)
{
    uint8_t Page;
    uint8_t Column;
    uint8_t Row;
    uint8_t Data;
    uint8_t Lit;

    for (Page = 0; Page < 2; Page++)
    {
        for (Column = 0; Column < 16; Column++)
        {
            Data = Glyph[Page * 16 + Column];
            for (Row = 0; Row < 8; Row++)
            {
                Lit = (uint8_t)((Data >> Row) & 0x01);
                OLED_DrawPoint((uint8_t)(X0 + Column),
                               (uint8_t)(Y0 + Page * 8 + Row),
                               Lit ? Mode : (uint8_t)(!Mode));
            }
        }
    }
}

static void Menu_Draw_Ascii_Text(uint8_t X, uint8_t Y,
                                 const char *Text, uint8_t Mode)
{
    uint8_t Page;
    uint8_t Column;
    uint8_t Row;
    uint8_t Data;
    uint8_t Lit;
    const unsigned char *Glyph;

    while ((*Text >= ' ') && (*Text <= '~'))
    {
        Glyph = asc2_1608[(uint8_t)(*Text - ' ')];
        for (Page = 0; Page < 2; Page++)
        {
            for (Column = 0; Column < 8; Column++)
            {
                Data = Glyph[Page * 8 + Column];
                for (Row = 0; Row < 8; Row++)
                {
                    Lit = (uint8_t)((Data >> Row) & 0x01);
                    OLED_DrawPoint((uint8_t)(X + Column),
                                   (uint8_t)(Y + Page * 8 + Row),
                                   Lit ? Mode : (uint8_t)(!Mode));
                }
            }
        }
        X = (uint8_t)(X + 8);
        Text++;
    }
}

static void Menu_Draw_Label(const Menu_Label *Label,
                            uint8_t X, uint8_t Y, uint8_t Mode)
{
    uint8_t i;

    if (Label->Chinese_Text != 0)
    {
        for (i = 0; i < Label->Chinese_Length; i++)
        {
            Menu_Draw_Glyph16((uint8_t)(X + i * 16), Y,
                              menu_hzk[Label->Chinese_Text[i]], Mode);
        }
    }
    else if (Label->Ascii_Text != 0)
    {
        Menu_Draw_Ascii_Text(X, Y, Label->Ascii_Text, Mode);
    }
}

static uint16_t Menu_Label_Width(const Menu_Label *Label)
{
    if (Label->Chinese_Text != 0)
    {
        return (uint16_t)(Label->Chinese_Length * 16);
    }
    if (Label->Ascii_Text != 0)
    {
        return (uint16_t)(strlen(Label->Ascii_Text) * 8);
    }
    return 0;
}

/* 让选中的行始终显示在 3 行窗口内，支持 8 项列表滚动。 */
static void Menu_Update_List_Start(void)
{
    const Menu_Node *Current_Node = &Menu_Node_Table[Menu_Current_Page_Index];

    if (Current_Node->Child_Count <= Menu_Visible_Rows)
    {
        Menu_List_Start_Index = 0;
        return;
    }

    if (Menu_Selected_Row_Index < Menu_List_Start_Index)
    {
        Menu_List_Start_Index = Menu_Selected_Row_Index;
    }
    else if (Menu_Selected_Row_Index >=
             (uint8_t)(Menu_List_Start_Index + Menu_Visible_Rows))
    {
        Menu_List_Start_Index =
            (uint8_t)(Menu_Selected_Row_Index - Menu_Visible_Rows + 1);
    }

    if (Menu_List_Start_Index >
        (uint8_t)(Current_Node->Child_Count - Menu_Visible_Rows))
    {
        Menu_List_Start_Index =
            (uint8_t)(Current_Node->Child_Count - Menu_Visible_Rows);
    }
}

void Menu_Init(void)
{
    Menu_Current_Page_Index = 0;
    Menu_Selected_Row_Index = 0;
    Menu_List_Start_Index = 0;
    Menu_Return_Depth = 0;
}

/* ----------------------------------------------------------------------------
 * 最后一级页面的功能入口
 * ----------------------------------------------------------------------------
 * 在最后一级 Going 页按 Key_Event_Ok 时，Menu_HandleEvent() 会调用这里。
 * 页面编号和 Menu_Node_Table[] 中的编号一致：
 *   1  -> 基础循迹
 *   5  -> A点出发
 *   6  -> D点出发
 *   7  -> 1,2,5
 *   8  -> 1,3,5
 *   9  -> 2,4,5
 *   10 -> 3,4,5
 *   11 -> 1,2,6
 *   12 -> 1,3,6
 *   13 -> 2,4,6
 *   14 -> 3,4,6
 *
 * 你写好的功能函数，在对应 case 里直接调用即可。
 * 如果函数写在 Car.c 里，记得在 Car.h（或本文件顶部）先声明函数原型。
 * -------------------------------------------------------------------------- */
static void Menu_ExecuteAction(void)
{
    switch (Menu_Current_Page_Index)
    {
        case 1:
            Car_Trace_Going();
            break;

        case 5:
            Car_A_Going();
            break;

        case 6:
            Car_D_Going();
            break;

        case 7:
            Luxian_125_Going();
            break;

        case 8:
            Luxian_135_Going();
            break;

        case 9:
            Luxian_245_Going();
            break;

        case 10:
            Luxian_345_Going();
            break;

        case 11:
            Luxian_126_Going();
            break;

        case 12:
            Luxian_136_Going();
            break;

        case 13:
            Luxian_246_Going();
            break;

        case 14:
            Luxian_346_Going();
            break;

        default:
            break;
    }
}

/* ----------------------------------------------------------------------------
 * 按键处理
 * ----------------------------------------------------------------------------
 * Key_Event_Up / Key_Event_Down：在可选项之间移动。
 * Key_Event_Back：有上一级就退回去；在首页时不动作。
 * Key_Event_Enter：进入当前选中项；在最后一级 Going 页不动作。
 * Key_Event_Ok：只在最后一级 Going 页执行对应功能。
 * -------------------------------------------------------------------------- */
void Menu_HandleEvent(uint8_t Key_Event)
{
    const Menu_Node *Current_Node = &Menu_Node_Table[Menu_Current_Page_Index];
    uint8_t Child_Index;

    if (Key_Event == Key_Event_Up)
    {
        if (Current_Node->Child_Count > 1)
        {
            if (Menu_Selected_Row_Index == 0)
            {
                Menu_Selected_Row_Index = (uint8_t)(Current_Node->Child_Count - 1);
            }
            else
            {
                Menu_Selected_Row_Index--;
            }
            Menu_Update_List_Start();
        }
    }
    else if (Key_Event == Key_Event_Down)
    {
        if (Current_Node->Child_Count > 1)
        {
            Menu_Selected_Row_Index++;
            if (Menu_Selected_Row_Index >= Current_Node->Child_Count)
            {
                Menu_Selected_Row_Index = 0;
            }
            Menu_Update_List_Start();
        }
    }
    else if (Key_Event == Key_Event_Back)
    {
        if (Menu_Return_Depth > 0)
        {
            Menu_Return_Depth--;
            Menu_Current_Page_Index =
                Menu_Return_Stack[Menu_Return_Depth].Page_Index;
            Menu_Selected_Row_Index =
                Menu_Return_Stack[Menu_Return_Depth].Row_Index;
            Menu_List_Start_Index =
                Menu_Return_Stack[Menu_Return_Depth].List_Start_Index;
        }
    }
    else if (Key_Event == Key_Event_Enter)
    {
        if ((Current_Node->Child_Count > 0) &&
            (Menu_Return_Depth < Menu_Max_Depth))
        {
            Child_Index = (uint8_t)(Current_Node->First_Child +
                                    Menu_Selected_Row_Index);
            Menu_Return_Stack[Menu_Return_Depth].Page_Index =
                Menu_Current_Page_Index;
            Menu_Return_Stack[Menu_Return_Depth].Row_Index =
                Menu_Selected_Row_Index;
            Menu_Return_Stack[Menu_Return_Depth].List_Start_Index =
                Menu_List_Start_Index;
            Menu_Return_Depth++;
            Menu_Current_Page_Index = Child_Index;
            Menu_Selected_Row_Index = 0;
            Menu_List_Start_Index = 0;
        }
    }
    else if (Key_Event == Key_Event_Ok)
    {
        /* 只在最后一级 Going 页执行功能；中间页面按 OK 不动作。 */
        if (Current_Node->Child_Count == 0)
        {
            Menu_ExecuteAction();
        }
    }
    else
    {
        /* Key_Event_None 在这里不改变菜单状态。 */
    }
}

/* ----------------------------------------------------------------------------
 * 绘制当前页面
 * -------------------------------------------------------------------------- */
void Menu_Draw(void)
{
    const Menu_Node *Current_Node = &Menu_Node_Table[Menu_Current_Page_Index];
    const Menu_Node *Child_Node;
    uint16_t Title_Width;
    uint8_t Title_X;
    uint8_t Going_X;
    uint8_t Visible_Row;
    uint8_t Child_Row;
    uint8_t Child_Index;
    uint8_t Y;

    memset(OLED_GRAM, 0, sizeof(OLED_GRAM));

    /* 顶部标题居中 */
    Title_Width = Menu_Label_Width(&Current_Node->Title);
    Title_X = (uint8_t)((Menu_Screen_Width - Title_Width) / 2);
    Menu_Draw_Label(&Current_Node->Title, Title_X, 0, 1);

    if (Current_Node->Child_Count == 0)
    {
        /* 最后一级页面：内容区居中显示 Going */
        Going_X = (uint8_t)((Menu_Screen_Width -
                             (uint16_t)(strlen(Menu_Going_Text) * 8)) / 2);
        Menu_Draw_Ascii_Text(Going_X, 32, Menu_Going_Text, 1);
    }
    else
    {
        /* 当前页面最多显示 3 行，超出时由 Menu_List_Start_Index 滚动 */
        for (Visible_Row = 0; Visible_Row < Menu_Visible_Rows; Visible_Row++)
        {
            Child_Row = (uint8_t)(Menu_List_Start_Index + Visible_Row);
            if (Child_Row >= Current_Node->Child_Count)
            {
                break;
            }

            Child_Index = (uint8_t)(Current_Node->First_Child + Child_Row);
            Child_Node = &Menu_Node_Table[Child_Index];
            Y = (uint8_t)(Menu_Title_Height + Visible_Row * Menu_Row_Height);

            if (Child_Row == Menu_Selected_Row_Index)
            {
                /* 选中行反白高亮，不加前面的小圆点 */
                Menu_Draw_Label(&Child_Node->Title, Menu_Text_X, Y, 0);
            }
            else
            {
                Menu_Draw_Label(&Child_Node->Title, Menu_Text_X, Y, 1);
            }
        }
    }

    OLED_Refresh();
}

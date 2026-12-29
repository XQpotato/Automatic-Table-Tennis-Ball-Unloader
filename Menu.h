#ifndef __MENU_H
#define __MENU_H

#include "HeaderFile.h"

/* 菜单测试开关：1 = 只运行菜单，不执行小车循迹；0 = 执行原小车代码。 */
extern volatile uint8_t Menu_Test_Mode;

/* 菜单初始化：把状态复位到首页。 */
void Menu_Init(void);

/* 处理一个按键事件。事件编号来自 Car.c 的 Key_GetEvent()：
 *   Key_Event_Back  -> 返回上一级
 *   Key_Event_Up    -> 光标上移
 *   Key_Event_Down  -> 光标下移
 *   Key_Event_Enter -> 进入当前选中项
 *   Key_Event_Ok    -> 最后一级 Going 页执行对应功能
 */
void Menu_HandleEvent(uint8_t Key_Event);

/* 画出当前页面。 */
void Menu_Draw(void);

#endif

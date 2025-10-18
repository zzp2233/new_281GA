// #include "include.h"
// #include "func.h"
// #include "func_menu.h"

// #define TRACE_EN    0

// #if TRACE_EN
// #define TRACE(...)              printf(__VA_ARGS__)
// #else
// #define TRACE(...)
// #endif

// #define DY_TO_DDEG                          4                   //y变化1单位deg变化0.4度（*10=4）
// #define DX_TO_DDEG                          4                   //y变化1单位deg变化0.4度（*10=4）

// #define FOCUS_AUTO_TICK_EXPIRE              10                  //松手后自动对齐焦点单位时间(ms)
// #define FOCUS_AUTO_STEP                     5                   //松手后自动对齐焦点单位时间步进
// #define FOCUS_AUTO_STEP_DIV                 16

// #define DRAG_AUTO_SPEED                     60                  //拖动松手后的速度

// #define MENU_GEAR_CNT                       ((int)(sizeof(tbl_menu_gear) / sizeof(tbl_menu_gear[0])))

// #define ENTERING_ANIMATION_CNT              80
// #define ANIMATION_TICK_EXPIRE               5

// #define ICON_START_SIZE                     40

// enum
// {
//     COMPO_ID_GEARLIST = 1,
//     COMPO_ID_GEAR,
//     COMPO_ID_txt,
// };

// typedef struct f_menu_gear1_t_
// {
//     compo_gearlist_t *gearlist;
//     bool flag_drag;                 //开始拖动
//     bool flag_move_auto;            //自动移到坐标
//     u32 tick;
//     s32 focus_deg;
//     s32 focus_ddeg;
//     s32 focus_degstep;
//     int moveto_idx;                 //设定自动移到的目标菜单
//     s32 moveto_deg;                 //设定自动移到的角度（10倍）

//     int animation_cnt;

//     s32 deg_last;
//     s16 deg_gear;
//     s32 focus_x_ddeg;
// } f_menu_gear1_t;
// #if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
// static compo_gearlist_item_t tbl_menu_gear[] =
// {
// #if UTE_MODULE_SCREENS_ACTIVITY_SUPPORT
//     {.func_sta=FUNC_ACTIVITY,                     .res_addr=UI_BUF_I351001_4_LIST_00_BIN,                   .str_idx=STR_EVREY_DAY_ACTIVITY},                 //活动
// #endif //UTE_MODULE_SCREENS_ACTIVITY_SUPPORT
// #if UTE_MODULE_SCREENS_SLEEP_SUPPORT
//     {.func_sta=FUNC_SLEEP,                     .res_addr=UI_BUF_I351001_4_LIST_01_BIN,                   .str_idx=STR_SLEEP},                 //睡眠
// #endif //UTE_MODULE_SCREENS_SLEEP_SUPPORT
// #if UTE_MODULE_SCREENS_HEARTRATE_SUPPORT
//     {.func_sta=FUNC_HEARTRATE,                     .res_addr=UI_BUF_I351001_4_LIST_02_BIN,                   .str_idx=STR_HEART_RATE},                 //心率
// #endif //UTE_MODULE_SCREENS_HEARTRATE_SUPPORT
// #if UTE_MODULE_SCREENS_CALL_SUPPORT
//     {.func_sta=FUNC_CALL,                     .res_addr=UI_BUF_I351001_4_LIST_03_BIN,                   .str_idx=STR_PHONE},                 //通话
// #endif //UTE_MODULE_SCREENS_CALL_SUPPORT
// #if UTE_MODULE_SCREENS_SPORT_SUPPORT
//     {.func_sta=FUNC_SPORT,                     .res_addr=UI_BUF_I351001_4_LIST_04_BIN,                   .str_idx=STR_SPORTS},                 //锻炼
// #endif //UTE_MODULE_SCREENS_SPORT_SUPPORT
// #if 0
//     {.func_sta=FUNC_CALL,                     .res_addr=UI_BUF_I351001_4_LIST_05_BIN,                   .str_idx=STR_PHONE},                 //运动记录
// #endif
// #if UTE_MODULE_BLOODPRESSURE_SUPPORT || UTE_MODULE_SCREENS_BLOOD_PRESSURE_SUPPORT
//     {.func_sta=FUNC_BLOOD_OXYGEN,                     .res_addr=UI_BUF_I351001_4_LIST_06_BIN,                   .str_idx=STR_BLOOD_PRESSURE},                 //血压
// #endif //UTE_MODULE_BLOODPRESSURE_SUPPORT || UTE_MODULE_SCREENS_BLOOD_PRESSURE_SUPPORT
// #if UTE_MODULE_BLOODOXYGEN_SUPPORT || UTE_MODULE_SCREENS_BLOOD_OXYGEN_SUPPORT
//     {.func_sta=FUNC_BLOOD_OXYGEN,                     .res_addr=UI_BUF_I351001_4_LIST_07_BIN,                   .str_idx=STR_BLOOD_OXYGEN},                 //血氧
// #endif //UTE_MODULE_BLOODOXYGEN_SUPPORT || UTE_MODULE_SCREENS_BLOOD_OXYGEN_SUPPORT
// #if UTE_MODULE_SCREENS_PRESSURE_SUPPORT
//     {.func_sta=FUNC_PRESSURE,                     .res_addr=UI_BUF_I351001_4_LIST_08_BIN,                   .str_idx=STR_STRESS},                 //压力
// #endif //UTE_MODULE_SCREENS_PRESSURE_SUPPORT
// #if UTE_MODULE_SCREENS_WEATHER_SUPPORT
//     {.func_sta=FUNC_WEATHER,                     .res_addr=UI_BUF_I351001_4_LIST_09_BIN,                   .str_idx=STR_WEATHER},                 //天气
// #endif //UTE_MODULE_SCREENS_WEATHER_SUPPORT
// #if UTE_MODULE_SCREENS_MESSAGE_SUPPORT
//     {.func_sta=FUNC_MESSAGE,                     .res_addr=UI_BUF_I351001_4_LIST_10_BIN,                   .str_idx=STR_MESSAGE},                 //消息
// #endif //UTE_MODULE_SCREENS_MESSAGE_SUPPORT
// #if UTE_MODULE_SCREENS_CAMERA_SUPPORT
//     {.func_sta=FUNC_CAMERA,                     .res_addr=UI_BUF_I351001_4_LIST_11_BIN,                   .str_idx=STR_CAMERA},                 //拍照
// #endif //UTE_MODULE_SCREENS_CAMERA_SUPPORT
// #if UTE_MODULE_SCREENS_MUSIC_SUPPORT
//     {.func_sta=FUNC_BT,                     .res_addr=UI_BUF_I351001_4_LIST_12_BIN,                   .str_idx=STR_MUSIC},                 //音乐
// #endif //UTE_MODULE_SCREENS_MUSIC_SUPPORT
// #if UTE_MODULE_SCREENS_BREATHE_SUPPORT
//     {.func_sta=FUNC_BREATHE,                     .res_addr=UI_BUF_I351001_4_LIST_13_BIN,                   .str_idx=STR_BREATHE_TRAIN},                 //减压/呼吸训练
// #endif //UTE_MODULE_SCREENS_BREATHE_SUPPORT
// #if UTE_MODULE_SCREENS_VOICE_SUPPORT
//     {.func_sta=FUNC_VOICE,                     .res_addr=UI_BUF_I351001_4_LIST_14_BIN,                   .str_idx=STR_VOICE},                 //语音
// #endif //UTE_MODULE_SCREENS_VOICE_SUPPORT
// #if UTE_MODULE_SCREENS_TIMER_SUPPORT
//     {.func_sta=FUNC_TIMER,                     .res_addr=UI_BUF_I351001_4_LIST_15_BIN,                   .str_idx=STR_TIMER},                 //计时器
// #endif //UTE_MODULE_SCREENS_TIMER_SUPPORT
// #if UTE_MODULE_SCREENS_ALARM_SUPPORT
//     {.func_sta=FUNC_ALARM_CLOCK,                     .res_addr=UI_BUF_I351001_4_LIST_16_BIN,                   .str_idx=STR_ALARM_CLOCK},                 //闹钟
// #endif //UTE_MODULE_SCREENS_ALARM_SUPPORT
// #if UTE_MODULE_SCREENS_STOPWATCH_SUPPORT
//     {.func_sta=FUNC_STOPWATCH,                     .res_addr=UI_BUF_I351001_4_LIST_17_BIN,                   .str_idx=STR_STOP_WATCH},                 //秒表
// #endif //UTE_MODULE_SCREENS_STOPWATCH_SUPPORT
// #if UTE_MODULE_SCREENS_WOMEN_HEALTH_SUPPORT
//     {.func_sta=FUNC_WOMEN_HEALTH,                     .res_addr=UI_BUF_I351001_4_LIST_18_BIN,                   .str_idx=STR_WOMEN_HEALTH},                 //女性
// #endif //UTE_MODULE_SCREENS_WOMEN_HEALTH_SUPPORT
// #if UTE_MODULE_SCREENS_FLASHLIGHT_SUPPORT
//     {.func_sta=FUNC_FLASHLIGHT,                     .res_addr=UI_BUF_I351001_4_LIST_19_BIN,                   .str_idx=STR_FLASHLIGHT},                 //手电筒
// #endif //UTE_MODULE_SCREENS_FLASHLIGHT_SUPPORT
// #if UTE_MODULE_SCREENS_FIND_PHNOE_SUPPORT
//     {.func_sta=FUNC_FINDPHONE,                     .res_addr=UI_BUF_I351001_4_LIST_20_BIN,                   .str_idx=STR_FIND_PHONE},                 //查找手机
// #endif //UTE_MODULE_SCREENS_FIND_PHNOE_SUPPORT
// #if UTE_MODULE_SCREENS_CALCULATOR_SUPPORT
//     {.func_sta=FUNC_CALCULATOR,                     .res_addr=UI_BUF_I351001_4_LIST_21_BIN,                   .str_idx=STR_CALCULATOR},                 //计算器
// #endif //UTE_MODULE_SCREENS_CALCULATOR_SUPPORT
// #if UTE_MODULE_SCREENS_GAME_SUPPORT
//     {.func_sta=FUNC_GAME,                     .res_addr=UI_BUF_I351001_4_LIST_22_BIN,                   .str_idx=STR_GAME},                 //游戏
// #endif //UTE_MODULE_SCREENS_GAME_SUPPORT
// #if UTE_MODULE_SCREENS_SETTING_SUPPORT
//     {.func_sta=FUNC_SETTING,                     .res_addr=UI_BUF_I351001_4_LIST_23_BIN,                   .str_idx=STR_SETTING},                 //设置
// #endif //UTE_MODULE_SCREENS_SETTING_SUPPORT
// };
// #else
// static const compo_gearlist_item_t tbl_menu_gear[] =
// {
//     {0},
// };
// #endif // GUI_SCREEN_SIZE_240X284RGB_I330001_SUPPORT
// //创建主菜单窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
// compo_form_t *func_menu_sub_gear1_form_create(void)
// {
//     //新建窗体
//     compo_form_t *frm = compo_form_create(false);       //菜单一般创建在底层

//     //新建菜单列表
//     compo_gearlist_t *gearlist = compo_gearlist_create(frm);

//     compo_gearlist_set_center_circle(gearlist,GUI_SCREEN_CENTER_X,GUI_SCREEN_CENTER_Y+40,1);//设置圆弧开口方向、圆心

//     compo_gearlist_set(gearlist, tbl_menu_gear, MENU_GEAR_CNT);

// //    compo_gearlist_set_time_idx(gearlist, 0);

//     if (func_cb.flag_animation)
//     {
//         compo_gearlist_set_iconsize(gearlist, ICON_START_SIZE);
//     }

//     compo_setid(gearlist, COMPO_ID_GEARLIST);

//     compo_gearlist_set_focus_byidx(gearlist, func_cb.menu_idx);

//     compo_gearlist_update_with_text_scroll_rst(gearlist);

//     //齿轮背景图
//     compo_picturebox_t *pic = compo_picturebox_create(frm, 0);
//     compo_setid(pic, COMPO_ID_GEAR);
//     compo_picturebox_set_size(pic, GUI_SCREEN_WIDTH/2, GUI_SCREEN_WIDTH/2);
//     compo_picturebox_set_pos(pic, 0, GUI_SCREEN_CENTER_Y);

//     return frm;
// }

// //点进图标进入应用
// static void func_menu_sub_gear1_icon_click(void)
// {
//     int icon_idx;
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     u8 func_sta;

//     icon_idx = compo_gearlist_select(gearlist, ctp_get_sxy().x, ctp_get_sxy().y);
//     // printf("%s,icon_idx:%d\n",__func__,icon_idx);
//     if (icon_idx < 0 || icon_idx >= MENU_GEAR_CNT)
//     {
//         return;
//     }

//     //根据图标索引获取应用ID
//     func_sta = tbl_menu_gear[icon_idx].func_sta;

//     //切入应用
//     if (func_sta > 0)
//     {
//         compo_form_t *frm = func_create_form(func_sta);
//         func_switching(FUNC_SWITCH_ZOOM_ENTER | FUNC_SWITCH_AUTO, gearlist->sel_icon);
//         compo_form_destroy(frm);
//         func_cb.sta = func_sta;
//         func_cb.menu_idx = icon_idx;                //记住当前编号
//     }
// }

// //切换到时钟
// static void func_menu_sub_gear1_switch_to_clock(void)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     widget_icon_t *icon = compo_gearlist_select_byidx(gearlist, 0);
//     u8 func_sta = FUNC_CLOCK;
//     compo_form_t *frm = func_create_form(func_sta);
//     func_switching(FUNC_SWITCH_ZOOM_FADE_ENTER | FUNC_SWITCH_AUTO, icon);
//     compo_form_destroy(frm);
//     func_cb.sta = func_sta;
//     func_cb.menu_idx = 0;
//     func_cb.flag_animation = true;
// }

// //自动移动标志更新，停止后同时更新焦点
// static void set_auto_flag(bool auto_sta)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     f_menu->flag_move_auto = auto_sta;
//     gearlist->focus_rem_en = !auto_sta;
//     if (gearlist->focus_rem_en)
//     {
//         compo_gearlist_set_focus(gearlist, f_menu->focus_deg);
//         compo_gearlist_update(gearlist);
//         f_menu->focus_deg = gearlist->ofs_deg;
//     }
// }

// //入场动画
// static void func_menu_sub_gear1_entering(void)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     if (gearlist->icon_size < gearlist->icon_org_size)
//     {
//         gearlist->icon_size++;
//     }
//     compo_gearlist_set_iconsize(gearlist, gearlist->icon_size);
//     compo_gearlist_update(gearlist);

// }

// //齿轮角度更新
// static void func_menu_sub_gear1_update(void)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;

//     s32 deg_cur = -gearlist->ofs_deg;
//     s32 deg_diff = deg_cur - f_menu->deg_last;
//     f_menu->deg_last = deg_cur;
//     if (deg_diff && abs(deg_diff) < 300)    //防止连续不停转动后突变
//     {
//         f_menu->deg_gear += deg_diff;
//     }
//     else if (deg_diff)
//     {
//         TRACE("[deg_diff:%d]\n", deg_diff);
//     }

//     f_menu->deg_gear %= 3600;
//     compo_picturebox_set_rotation(compo_getobj_byid(COMPO_ID_GEAR), f_menu->deg_gear);
// }

// //主菜单功能事件处理
// static void func_menu_sub_gear1_process(void)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     if (f_menu->animation_cnt > 0)
//     {
//         //入场动画
//         if (tick_check_expire(f_menu->tick, ANIMATION_TICK_EXPIRE))
//         {
//             f_menu->tick = tick_get();
//             f_menu->animation_cnt--;
//             func_menu_sub_gear1_entering();
//         }
//     }
//     else if (f_menu->flag_drag)
//     {
//         s32 dx;
//         s32 ddeg = f_menu->focus_x_ddeg;
//         f_menu->flag_drag = ctp_get_dxy(&f_menu->focus_x_ddeg, &f_menu->focus_ddeg);
//         if (f_menu->flag_drag)
//         {
//             //拖动菜单图标
//             f_menu->focus_x_ddeg *= DY_TO_DDEG;
//             f_menu->focus_degstep = f_menu->focus_x_ddeg - ddeg;
//             if (f_menu->focus_degstep)
//             {
//                 compo_gearlist_set_focus(gearlist, f_menu->focus_deg - f_menu->focus_x_ddeg);
//                 compo_gearlist_update(gearlist);
//             }
//         }
//         else
//         {
//             //抬手后开始自动移动
//             s32 last_dy = ctp_get_last_dxy().y;
//             s32 last_dx = ctp_get_last_dxy().x;
//             f_menu->focus_deg = gearlist->ofs_deg;
//             set_auto_flag(true);
//             // f_menu->moveto_idx = gearlist->focus_icon_idx - (last_dy * DRAG_AUTO_SPEED / GUI_SCREEN_HEIGHT);
//             f_menu->moveto_idx = gearlist->focus_icon_idx - (last_dx * DRAG_AUTO_SPEED / GUI_SCREEN_HEIGHT);
//             f_menu->moveto_deg = compo_gearlist_get_deg_byidx(gearlist, f_menu->moveto_idx);
//             TRACE("moveto_deg[%d]\n", f_menu->moveto_deg);
//             f_menu->tick = tick_get();
//         }
//     }
//     if (f_menu->flag_move_auto)
//     {
//         //自动移动
//         if (f_menu->focus_deg == f_menu->moveto_deg)
//         {
//             set_auto_flag(false);                 //移动完成
//         }
//         else if (tick_check_expire(f_menu->tick, FOCUS_AUTO_TICK_EXPIRE))
//         {
//             s32 ddeg;
//             f_menu->tick = tick_get();
//             ddeg = f_menu->moveto_deg - f_menu->focus_deg;
//             if (ddeg > 0)
//             {
//                 if (ddeg > FOCUS_AUTO_STEP * DY_TO_DDEG * FOCUS_AUTO_STEP_DIV)
//                 {
//                     ddeg = ddeg / FOCUS_AUTO_STEP_DIV;
//                 }
//                 else if (ddeg > FOCUS_AUTO_STEP * DY_TO_DDEG)
//                 {
//                     ddeg = FOCUS_AUTO_STEP * DY_TO_DDEG;
//                 }
//                 else if (ddeg > DY_TO_DDEG)
//                 {
//                     ddeg = DY_TO_DDEG;
//                 }
//             }
//             else
//             {
//                 if (ddeg < -FOCUS_AUTO_STEP * DY_TO_DDEG * FOCUS_AUTO_STEP_DIV)
//                 {
//                     ddeg = ddeg / FOCUS_AUTO_STEP_DIV;
//                 }
//                 else if (ddeg < -FOCUS_AUTO_STEP * DY_TO_DDEG)
//                 {
//                     ddeg = -FOCUS_AUTO_STEP * DY_TO_DDEG;
//                 }
//                 else if (ddeg < -DY_TO_DDEG)
//                 {
//                     ddeg = -DY_TO_DDEG;
//                 }
//             }
//             f_menu->focus_deg += ddeg;
//             compo_gearlist_set_focus(gearlist, f_menu->focus_deg);
//             compo_gearlist_update(gearlist);
//         }
//     }

//     func_menu_sub_gear1_update();
//     func_process();
// }

// static void func_menu_sub_gear1_entering_message(size_msg_t msg)
// {
//     switch (msg)
//     {
//         default:
//             evt_message(msg);
//             break;
//     }
// }

// //拖动过程中，只响应部分消息
// static void func_menu_sub_gear1_drag_message(size_msg_t msg)
// {
//     switch (msg)
//     {
//         default:
//             evt_message(msg);
//             break;
//     }
// }

// //自动移动中，只响应部分消息
// static void func_menu_sub_gear1_move_auto_message(size_msg_t msg)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     switch (msg)
//     {
//         case MSG_CTP_TOUCH:
//             f_menu->flag_drag = true;                       //移动过程中，触屏停止
//             set_auto_flag(false);
//             break;

//         case MSG_QDEC_FORWARD:                              //向前滚动菜单
//             f_menu->moveto_idx++;
//             f_menu->moveto_deg = compo_gearlist_get_deg_byidx(gearlist, f_menu->moveto_idx);
//             TRACE("++moveto_deg[%d]\n", f_menu->moveto_deg);
//             break;

//         case MSG_QDEC_BACKWARD:                              //向后滚动菜单
//             f_menu->moveto_idx--;
//             f_menu->moveto_deg = compo_gearlist_get_deg_byidx(gearlist, f_menu->moveto_idx);
//             TRACE("--moveto_deg[%d]\n", f_menu->moveto_deg);
//             break;

//         default:
//             evt_message(msg);
//             break;
//     }
// }

// //正常模式下
// static void func_menu_sub_gear1_normal_message(size_msg_t msg)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     switch (msg)
//     {
//         case MSG_CTP_CLICK:
//             func_menu_sub_gear1_icon_click();                //单击图标
//             break;

//         case MSG_CTP_SHORT_LEFT:
//         case MSG_CTP_SHORT_UP:
//         case MSG_CTP_SHORT_RIGHT:
//         case MSG_CTP_SHORT_DOWN:
//             f_menu->flag_drag = true;                       //任何方向短划，开启拖动
//             set_auto_flag(false);
//             break;

//         case MSG_QDEC_FORWARD:                              //向前滚动菜单
//             set_auto_flag(true);
//             f_menu->moveto_idx = gearlist->focus_icon_idx + 1;
//             f_menu->moveto_deg = compo_gearlist_get_deg_byidx(gearlist, f_menu->moveto_idx);
//             TRACE("++moveto_deg[%d]\n", f_menu->moveto_deg);
//             break;

//         case MSG_QDEC_BACKWARD:                              //向后滚动菜单
//             set_auto_flag(true);
//             f_menu->moveto_idx = gearlist->focus_icon_idx - 1;
//             f_menu->moveto_deg = compo_gearlist_get_deg_byidx(gearlist, f_menu->moveto_idx);
//             TRACE("--moveto_deg[%d]\n", f_menu->moveto_deg);
//             break;

//         case MSG_CTP_LONG:
//             break;

//         case KU_DELAY_BACK:
//             if (tick_check_expire(func_cb.enter_tick, TICK_IGNORE_KEY))
//             {
//                 func_menu_sub_gear1_switch_to_clock();       //返回时钟表盘界面
//             }
//             break;

//         default:
//             func_menu_sub_message(msg);
//             break;
//     }
// }

// //主菜单功能消息处理
// static void func_menu_sub_gear1_message(size_msg_t msg)
// {
//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     if (f_menu->animation_cnt > 0)
//     {
//         func_menu_sub_gear1_entering_message(msg);
//     }
//     else if (f_menu->flag_drag)
//     {
//         //拖动过程中，只响应部分消息
//         func_menu_sub_gear1_drag_message(msg);
//     }
//     else if (f_menu->flag_move_auto)
//     {
//         //自动移动中，只响应部分消息
//         func_menu_sub_gear1_move_auto_message(msg);
//     }
//     else
//     {
//         //正常模式下
//         func_menu_sub_gear1_normal_message(msg);
//     }
// }

// //进入主菜单功能
// static void func_menu_sub_gear1_enter(void)
// {
//     func_cb.f_cb = func_zalloc(sizeof(f_menu_gear1_t));
//     func_cb.frm_main = func_menu_sub_gear1_form_create();

//     f_menu_gear1_t *f_menu = (f_menu_gear1_t *)func_cb.f_cb;
//     f_menu->gearlist = compo_getobj_byid(COMPO_ID_GEARLIST);
//     compo_gearlist_t *gearlist = f_menu->gearlist;
//     if (gearlist->type != COMPO_TYPE_GEARLIST)
//     {
//         halt(HALT_GUI_COMPO_LISTBOX_TYPE);
//     }
//     f_menu->focus_deg = gearlist->ofs_deg;
//     func_cb.enter_tick = tick_get();

//     f_menu->animation_cnt = 0;
//     if (func_cb.flag_animation)
//     {
//         func_cb.flag_animation = false;
//         f_menu->animation_cnt = ENTERING_ANIMATION_CNT;
//         f_menu->tick = tick_get();
//     }
// }

// //主菜单功能
// void func_menu_sub_gear1(void)
// {
//     printf("%s\n", __func__);
//     func_menu_sub_gear1_enter();
//     while (func_cb.sta == FUNC_MENU && func_cb.menu_style == MENU_STYLE_GEAR1)
//     {
//         func_menu_sub_gear1_process();
//         func_menu_sub_gear1_message(msg_dequeue());
//     }
//     func_menu_sub_exit();
// }

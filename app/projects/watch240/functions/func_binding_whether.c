#include "include.h"
#include "func.h"
#include "ute_application_common.h"
#include "ute_module_protocol.h"
#include "ute_module_appbinding.h"

#if TRACE_EN
#define TRACE(...) printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if UTE_MODULE_SCREENS_APP_BINDING_SUPPORT

typedef struct f_binding_whether_t_
{
    uint32_t tick;
} f_binding_whether_t;

enum
{
    COMPO_ID_TXT_TITLE = 0x01,
    COMPO_ID_BTN_CONFIRM,
    COMPO_ID_BTN_CANCEL,
};

static void func_binding_whether_cancel(void)
{
    uteTaskGuiStartScreen(FUNC_BINDING_NOTIFY, 0, __func__);
    uint8_t response[3] = {CMD_USER_ID_FOR_BINDING, 0x04, 0x05};
    uteModuleAppBindingSetBindingStart(false);
    uteModuleAppBindingSetOurAppConnection(false);
    uteModuleProfileBleSendToPhone(&response[0], 3);
    uteDrvMotorStart(UTE_MOTOR_DURATION_TIME, UTE_MOTOR_INTERVAL_TIME, 1);
    ute_ble_connect_state_t connectStatus;
    uteApplicationCommonGetBleConnectionState(&connectStatus);
    delay_5ms(100);
    uteModulePlatformBleDisconnect(connectStatus.connId);
}

static void func_binding_whether_button_click(void)
{
    int id = compo_get_button_id();

    switch (id)
    {
        case COMPO_ID_BTN_CONFIRM:
        {
            func_back_to();
            uteModuleAppBindingStrat();
        }
        break;
        case COMPO_ID_BTN_CANCEL:
        {
            func_binding_whether_cancel();
        }
        break;
    }
}

// 创建是否绑定窗体
compo_form_t *func_binding_whether_form_create(void)
{
    // 新建窗体
    compo_form_t *frm = compo_form_create(true);

    compo_textbox_t *textbox;
    textbox = compo_textbox_create(frm, strlen(i18n[STR_WETH_BINDING]));
    compo_textbox_set_location(textbox, GUI_SCREEN_CENTER_X, GUI_SCREEN_CENTER_Y - 102 / 2, 300, 180);
    compo_textbox_set_multiline(textbox, true);
    compo_textbox_set_align_center(textbox, true);
    compo_textbox_set(textbox, i18n[STR_WETH_BINDING]);
    if (widget_text_get_area(textbox->txt).hei < widget_text_get_max_height())
    {
        compo_textbox_set_multiline(textbox, false);
    }

    compo_button_t *btn = compo_button_create_by_image(frm, UI_BUF_I341001_20_ALARM_CLOCK_CENCEL_BIN);
    compo_setid(btn, COMPO_ID_BTN_CANCEL);
    compo_button_set_pos(btn, 24 + 156 / 2, 347 + 80 / 2);

    btn = compo_button_create_by_image(frm, UI_BUF_I341001_28_SET_CONFIRM_2_BIN);
    compo_setid(btn, COMPO_ID_BTN_CONFIRM);
    compo_button_set_pos(btn, 188 + 156 / 2, 347 + 80 / 2);

    return frm;
}

// 是否绑定功能事件处理
static void func_binding_whether_process(void)
{
    if (sys_cb.gui_sleep_sta)
    {
        sys_cb.gui_need_wakeup = 1;
    }
    reset_sleep_delay_all();

    f_binding_whether_t *f_binding_whether = (f_binding_whether_t *)func_cb.f_cb;

    if (tick_check_expire(f_binding_whether->tick,  30 * 1000))
    {
        func_binding_whether_cancel();
    }

    func_process();
}

// 是否绑定功能消息处理
static void func_binding_whether_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_binding_whether_button_click();
            break;

        case MSG_CTP_SHORT_LEFT:
        case MSG_CTP_SHORT_UP:
        case MSG_CTP_SHORT_RIGHT:
        case MSG_CTP_SHORT_DOWN:
            break;

        case K_BACK:
        case KU_DELAY_BACK:
            break;

        default:
            func_message(msg);
            break;
    }
}

// 进入是否绑定功能
static void func_binding_whether_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_binding_whether_t));
    func_cb.frm_main = func_binding_whether_form_create();
    f_binding_whether_t *f_binding_whether = (f_binding_whether_t *)func_cb.f_cb;
    f_binding_whether->tick = tick_get();
    uteDrvMotorStart(UTE_MOTOR_DURATION_TIME, UTE_MOTOR_INTERVAL_TIME, 2);
}

// 退出是否绑定功能
static void func_binding_whether_exit(void)
{
    func_cb.last = FUNC_BINDING_WHETHER;
    uteTaskGuiStackRemoveScreenId(FUNC_BINDING_WHETHER);
}

// 是否绑定功能
void func_binding_whether(void)
{
    printf("%s\n", __func__);
    func_binding_whether_enter();
    while (func_cb.sta == FUNC_BINDING_WHETHER)
    {
        func_binding_whether_process();
        func_binding_whether_message(msg_dequeue());
    }
    func_binding_whether_exit();
}

#endif

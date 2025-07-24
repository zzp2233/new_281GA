#include "include.h"
#include "func.h"
#include "ute_module_settingremind.h"
#include "ute_module_liftwrist.h"
#include "ute_module_localRingtone.h"
#include "ute_module_gui_common.h"

#if UTE_MODULE_SCREENS_SETTING_REMIND_SUPPORT

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif
typedef struct f_setting_remind_t_
{
    bool click_state;
} f_setting_remind_t;

enum
{
    COMPO_ID_BTN_SURE = 1,
    COMPO_ID_BTN_CLICK,
    COMPO_ID_PIC_CLICK,
};

#if GUI_SCREEN_SIZE_368X448RGB_I341001_SUPPORT
compo_form_t *func_setting_remind_form_create(void)
{
    compo_form_t *frm = compo_form_create(true);

    compo_textbox_t *textbox = NULL;

    compo_button_t *btn = compo_button_create_by_image(frm, UI_BUF_I341001_28_SET_CONFIRM_BIN);///确定按钮
    compo_button_set_pos(btn, GUI_SCREEN_CENTER_X, GUI_SCREEN_HEIGHT-gui_image_get_size(UI_BUF_I341001_28_SET_CONFIRM_BIN).hei/2-20);
    compo_setid(btn, COMPO_ID_BTN_SURE);

    btn = compo_button_create(frm);
    compo_button_set_location(btn, 80, 300, 58, 58);
    compo_setid(btn, COMPO_ID_BTN_CLICK);
    compo_picturebox_t *pic = compo_picturebox_create(frm, UI_BUF_I341001_20_ALARM_CLOCK_SELECT_01_BIN);
    compo_picturebox_set_pos(pic, 94, 316);
    compo_setid(pic, COMPO_ID_PIC_CLICK);

    textbox = compo_textbox_create(frm, 20);
    compo_textbox_set_location(textbox, 119, 300, 200, 50);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set(textbox, (char *)"不在提示");

    if (uteModuleSettingRemindGetRemindId() == SETTING_REMIND_ID_WRIST)
    {
        textbox = compo_textbox_create(frm, 100);
        compo_textbox_set_location(textbox, GUI_SCREEN_CENTER_X, GUI_SCREEN_HEIGHT/5*2, 328, 240);
        if (uteModuleLiftWristIsOpenScheduled() || uteModuleLiftWristIsOpen())
        {
            if(uteModuleLiftWristGetOldScheduledOpenStatus())
            {
                compo_textbox_set_multiline(textbox, true);
                compo_textbox_set(textbox, (char *)"抬腕亮屏已开启\n生效时间：\n12:00-07:00");
            }
            else
            {
                compo_textbox_set(textbox, (char *)"抬腕亮屏已开启");
            }
        }
        else
        {
            compo_textbox_set(textbox, (char *)"抬腕亮屏已关闭");
        }
    }
    else if (uteModuleSettingRemindGetRemindId() == SETTING_REMIND_ID_MUTE)
    {
        textbox = compo_textbox_create(frm, 100);
        compo_textbox_set_location(textbox, GUI_SCREEN_CENTER_X, GUI_SCREEN_HEIGHT/5*2, 328, 240);
        if(uteModuleLocalRingtoneGetMuteStatus())
        {
            compo_textbox_set(textbox, (char *)"静音模式已开启");
        }
        else
        {
            compo_textbox_set(textbox, (char *)"静音模式已关闭");
        }
    }
    else if (uteModuleSettingRemindGetRemindId() == SETTING_REMIND_ID_SAVING)
    {
        compo_button_set_visible(btn, false);
        compo_picturebox_set_visible(pic, false);
        compo_textbox_set_visible(textbox, false);

        textbox = compo_textbox_create(frm, 100);
        compo_textbox_set_location(textbox, GUI_SCREEN_CENTER_X, GUI_SCREEN_HEIGHT/5*2, 328, 240);
        if(!uteModuleGuiCommonGetPowerSavingModeOpen())
        {
            compo_textbox_set_multiline(textbox, true);
            compo_textbox_set(textbox, (char *)"开启省电模式，手表将不再获取通知消息且手表亮度会为最低显示");
        }
        else
        {
            compo_textbox_set(textbox, (char *)"省电模式已关闭");
        }
    }

    return frm;
}

//单击按钮
static void func_setting_remind_click(void)
{
    f_setting_remind_t *f_setting_remind = (f_setting_remind_t *)func_cb.f_cb;
    compo_picturebox_t *picbox = compo_getobj_byid(COMPO_ID_PIC_CLICK);

    int id = compo_get_button_id();
    switch (id)
    {
        case COMPO_ID_BTN_SURE:
        {
            if (f_setting_remind->click_state)
            {
                uteModuleSettingRemindSetNotNeedShowId(uteModuleSettingRemindGetRemindId());
            }
            if (uteModuleSettingRemindGetRemindId() == SETTING_REMIND_ID_SAVING)
            {
                if(!uteModuleGuiCommonGetPowerSavingModeOpen())
                {
                    uteModuleGuiCommonSetPowerSavingModeOpen(true);
                    tft_bglight_set_level(uteModuleGuiCommonGetBackLightPercent(), true);
                    uteTaskGuiStartScreen(FUNC_SAVING_SUB_SHOW, 0, __func__);
                }
                else
                {
                    uteModuleGuiCommonSetPowerSavingModeOpen(false);
                    tft_bglight_set_level(uteModuleGuiCommonGetBackLightPercent(), true);
                    func_back_to();
                }
            }
            else
            {
                func_back_to();
            }
        }
        break;
        case COMPO_ID_BTN_CLICK:
        {
            f_setting_remind->click_state = !f_setting_remind->click_state;
            compo_picturebox_set(picbox, f_setting_remind->click_state ? UI_BUF_I341001_20_ALARM_CLOCK_SELECT_00_BIN : UI_BUF_I341001_20_ALARM_CLOCK_SELECT_01_BIN);
        }
        break;
        default:
            break;
    }

}

static void func_setting_remind_message(size_msg_t msg)
{
    //f_setting_remind_t *f_setting_remind = (f_setting_remind_t *)func_cb.f_cb;

    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_setting_remind_click();
            break;

//        case KU_BACK:
//        case MSG_CTP_SHORT_RIGHT:
//            func_switch_to(FUNC_POWER_ON_SCAN, FUNC_SWITCH_LR_RIGHT | FUNC_SWITCH_AUTO);
//            break;
        default:
            func_message(msg);
            break;
    }
}
//下滑事件流程处理
static void func_setting_remind_process(void)
{
    //f_setting_remind_t *f_setting_remind = (f_setting_remind_t *)func_cb.f_cb;

    func_process();
}
#endif

//创建界面
static void func_setting_remind_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_setting_remind_t));
    func_cb.frm_main = func_setting_remind_form_create();
    f_setting_remind_t *f_setting_remind = (f_setting_remind_t *)func_cb.f_cb;
    f_setting_remind->click_state = false;
}

//退出任务
static void func_setting_remind_exit(void)
{
    func_cb.last = FUNC_SETTING_REMIND;
    //task_stack_remove(FUNC_SETTING_REMIND);
}

//说明功能
void func_setting_remind(void)
{
    printf("%s\n", __func__);
    func_setting_remind_enter();
    while (func_cb.sta == FUNC_SETTING_REMIND)
    {
        func_setting_remind_process();
        func_setting_remind_message(msg_dequeue());
    }
    func_setting_remind_exit();
}

#endif


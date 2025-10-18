#include "include.h"
#include "func.h"
#include "ute_module_log.h"
#include "string.h"
#include "ute_application_common.h"
#include "ute_module_systemtime.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

typedef struct f_about_t_
{
    page_tp_move_t *ptm;
    u32 tick;
    u8 count;
} f_about_t;

#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
#define SHAPE_HEIGTH  GUI_SCREEN_HEIGHT/4.5
#define BT_ON_PIC_BIN                                                                              \
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BLUETOOTH1_34X16_X32_T2_BIN /// BT 连接状态图片
#define BT_OFF_PIC_BIN                                                                             \
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BLUETOOTH2_34X16_X32_T2_BIN /// BT 断开状态图片

/* liuzhenhao 2025-08-28 电量状态*/
static u32 bat_pic[]=
{
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BATT_30X15_X174_Y12_00_BIN,
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BATT_30X15_X174_Y12_01_BIN,
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BATT_30X15_X174_Y12_02_BIN,
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BATT_30X15_X174_Y12_03_BIN,
    UI_BUF_I351001_0_SLIDE_DOWN_ICON_BATT_30X15_X174_Y12_04_BIN,
};
//版本页面
compo_form_t *func_set_sub_about_version_form_create(void)
{
    compo_textbox_t * txt;

    char davName[40];
    memset(davName,'\0',sizeof(davName));
    uint8_t davNameLength = sizeof(davName);
    uteModulePlatformGetDevName((uint8_t*)davName,&davNameLength);//获取设备名称

    uint8_t Ble_Address[6];//获取蓝牙地址数组
    char Ble_Address_str_buf[20];//蓝牙地址文本数组
    memset(Ble_Address_str_buf,'\0',sizeof(Ble_Address_str_buf));//初始化数组
    uteModulePlatformGetBleMacAddress(Ble_Address);//获取蓝牙地址

    snprintf((char *)Ble_Address_str_buf, sizeof(Ble_Address_str_buf), "%02X:%02X:%02X:%02X:%02X:%02X",\
             Ble_Address[0],Ble_Address[1],Ble_Address[2],Ble_Address[3],Ble_Address[4],Ble_Address[5]); //信息

    //新建窗体
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SETTING_ABOUT]);

    //设备名称
    txt = compo_textbox_create(frm,strlen(i18n[STR_DEV_NEME]));
    compo_textbox_set(txt, i18n[STR_DEV_NEME]);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X, 32 + 26 / 2);

    txt = compo_textbox_create(frm,strlen(davName));
    compo_textbox_set(txt, davName);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X, 32 + 26 / 2 + 30);
    compo_textbox_set_forecolor(txt, make_color(0x80,0x80,0x80));

    //系统版本
    txt = compo_textbox_create(frm,strlen(i18n[STR_SYS_VERSION]));
    compo_textbox_set(txt, i18n[STR_SYS_VERSION]);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X, 98 + 26 / 2);

    txt = compo_textbox_create(frm,strlen(UTE_SW_VERSION));
    compo_textbox_set(txt, UTE_SW_VERSION);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,98 + 26 / 2 + 30);
    compo_textbox_set_forecolor(txt, make_color(0x80,0x80,0x80));

    //蓝牙地址
    txt = compo_textbox_create(frm,strlen(i18n[STR_BLE_MAC]));
    compo_textbox_set(txt, i18n[STR_BLE_MAC]);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,164 + 26 / 2 );

    txt = compo_textbox_create(frm,strlen(Ble_Address_str_buf));
    compo_textbox_set(txt, (char*)Ble_Address_str_buf);
    compo_textbox_set_align_center(txt,true);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,164 + 26 / 2 + 30);
    compo_textbox_set_forecolor(txt, make_color(0x80,0x80,0x80));

    //连接状态
    compo_picturebox_t *btooth_pic = compo_picturebox_create(frm,ble_is_connect()?BT_ON_PIC_BIN:BT_OFF_PIC_BIN);
    compo_picturebox_set(btooth_pic,ble_is_connect()?BT_ON_PIC_BIN:BT_OFF_PIC_BIN);
    compo_picturebox_set_location(btooth_pic,52+34/2,216 + 16 / 2 + 30,34,16);

    //电量显示
    compo_picturebox_t *battery_pic = compo_picturebox_create(frm,bat_pic[uteDrvBatteryCommonGetBatteryIndex(5)]);
    compo_picturebox_set(battery_pic, bat_pic[uteDrvBatteryCommonGetBatteryIndex(5)]);
    compo_picturebox_set_location(battery_pic,158+30/2,216 + 16 / 2 + 30,30,16);

    return frm;
}

#else
compo_form_t *func_set_sub_about_version_form_create(void)
{
}
#endif


//关于功能消息处理
static void func_set_sub_about_version_message(size_msg_t msg)
{
    // f_about_t *f_about = (f_about_t *)func_cb.f_cb;
    if(sys_cb.power_on_state==false)
    {
        switch (msg)
        {
            case MSG_CTP_SHORT_DOWN:
                uteTaskGuiStartScreen(FUNC_POWER_ON_SCAN, FUNC_SWITCH_UD_ZOOM_DOWN | FUNC_SWITCH_AUTO,__func__);
                break;
            default:
                func_message(msg);
                break;
        }
    }
    else
    {
        switch (msg)
        {
            case MSG_CTP_SHORT_DOWN:
                break;
            default:
                func_message(msg);
                break;
        }
    }

}
static void func_set_sub_about_version_process(void)
{
    f_about_t *f_about = (f_about_t *)func_cb.f_cb;
#if UTE_MODULE_SCREENS_SETTING_ABOUT_ENTER_FACTORY_TIME_3S
    s32 x, y;
    if (!uteApplicationCommonIsHasConnectOurApp())
    {
        if (ctp_get_dxy(&x, &y))
        {
            if (tick_check_expire(f_about->tick, 1000))
            {
                f_about->tick = tick_get();
                f_about->count++;
            }

            if (f_about->count == 3)
            {
                uteTaskGuiStartScreen(FUNC_TEST_MODE, 0, __func__);
                f_about->count = 0;
            }
        }
        else
        {
            f_about->count = 0;
        }

    }
#endif
    func_process();
}
static void func_set_sub_about_version_exit(void)
{
    func_cb.last = FUNC_SET_SUB_ABOUT_VERSION;
}
static void func_set_sub_about_version_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_about_t));
    func_cb.frm_main = func_set_sub_about_version_form_create();
}
void func_set_sub_about_version(void)
{
    printf("%s\n", __func__);
    func_set_sub_about_version_enter();
    while (func_cb.sta == FUNC_SET_SUB_ABOUT_VERSION)
    {
        func_set_sub_about_version_process();
        func_set_sub_about_version_message(msg_dequeue());
    }
    func_set_sub_about_version_exit();
}
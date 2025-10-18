#include "include.h"
#include "func.h"
#include "ute_module_sport.h"
#include "ute_application_common.h"
#include "ute_module_call.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif


#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
typedef struct f_call_info_t_
{
    bool value;
} f_call_info_t;

enum
{
    //card
    COMPO_CARD_START = 1,
    COMPO_CARD_CALL_SWITCH,
    COMPO_CARD_MEDIA_AUDIO,
    COMPO_CARD_CALL_RESET,
    COMPO_CARD_MAX,
};

#define BTN_SWITCH_OFF  UI_BUF_I351001_BUTTON_ICON_CLOSE_42X24_BIN
#define BTN_SWITCH_ON   UI_BUF_I351001_BUTTON_ICON_OPEN_42X24_BIN
static void func_set_sub_call_info_disp(void);

//通话音频开关相关页面
compo_form_t *func_set_sub_call_info_form_create(void)
{
    //新建窗体
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_PHONE]);

    //创建卡片
    compo_cardbox_t * card = compo_cardbox_create(frm, 0, 3, 1, 240, 64);
    compo_cardbox_set_pos(card, GUI_SCREEN_CENTER_X, 106-32);
    compo_setid(card, COMPO_CARD_CALL_SWITCH);
    //图标
    compo_cardbox_icon_set(card,0,UI_BUF_I351001_28_SET_3_CALL_ICON_CALL_40X40_X16_Y54_BIN);
    compo_cardbox_icon_set_pos(card,0,16-GUI_SCREEN_CENTER_X+40/2,0);
    //switch
    compo_cardbox_icon_set(card,1,uteModuleCallBtIsPowerOn()?BTN_SWITCH_ON:BTN_SWITCH_OFF);
    compo_cardbox_icon_set_pos(card,1,186-GUI_SCREEN_CENTER_X+42/2,0);
    //txt
    // compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,0-20/2,110,32);
    compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,-15,110,32);
    compo_cardbox_text_set_align_center(card,0,false);
    compo_cardbox_text_set(card,0,i18n[STR_CALL_ON]);
    compo_cardbox_text_scroll_process(card, true);
    compo_cardbox_text_set_forecolor(card,0,uteModuleCallBtIsPowerOn()?make_color(0xff,0xff,0xff):make_color(0x80,0x80,0x80));
    //line
    compo_cardbox_icon_set(card,2,UI_BUF_I351001_BUTTON_ICON_LINE_216X2_BIN);
    compo_cardbox_icon_set_pos(card,2,0,64/2-2);

    card = compo_cardbox_create(frm, 0, 3, 1, 240, 64);
    compo_cardbox_set_pos(card, GUI_SCREEN_CENTER_X, 106-32 + 64);
    compo_setid(card, COMPO_CARD_MEDIA_AUDIO);
    //图标
    compo_cardbox_icon_set(card,0,UI_BUF_I351001_28_SET_3_CALL_ICON_AUDIO1_40X40_X16_Y120_BIN);
    compo_cardbox_icon_set_pos(card,0,16-GUI_SCREEN_CENTER_X+40/2,0);
    //switch
    compo_cardbox_icon_set(card,1,uteModuleCallIsEntertranmentVoiceOn()?BTN_SWITCH_ON:BTN_SWITCH_OFF);
    compo_cardbox_icon_set_pos(card,1,186-GUI_SCREEN_CENTER_X+42/2,0);
    //txt
    // compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,0-20/2,110,32);
    compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,-15,110,32);
    compo_cardbox_text_set_align_center(card,0,false);
    compo_cardbox_text_set(card,0,i18n[STR_MEDIA_AUDIO]);
    compo_cardbox_text_scroll_process(card, true);
    compo_cardbox_text_set_forecolor(card,0,uteModuleCallIsEntertranmentVoiceOn()?make_color(0xff,0xff,0xff):make_color(0x80,0x80,0x80));
    //line
    compo_cardbox_icon_set(card,2,UI_BUF_I351001_BUTTON_ICON_LINE_216X2_BIN);
    compo_cardbox_icon_set_pos(card,2,0,64/2-2);

    card = compo_cardbox_create(frm, 0, 2, 1, 240, 64);
    compo_cardbox_set_pos(card, GUI_SCREEN_CENTER_X, 106-32 + 64*2);
    compo_setid(card, COMPO_CARD_CALL_RESET);
    //图标
    compo_cardbox_icon_set(card,0,UI_BUF_I351001_28_SET_3_CALL_ICON_RESET_40X40_X16_Y186_BIN);
    compo_cardbox_icon_set_pos(card,0,16-GUI_SCREEN_CENTER_X+40/2,0);
    //txt
    // compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,0-20/2,110,32);
    compo_cardbox_text_set_location(card,0,68-GUI_SCREEN_CENTER_X,-15,140,32);
    compo_cardbox_text_set_align_center(card,0,false);
    compo_cardbox_text_set(card,0,i18n[STR_CALL_RESET]);
    compo_cardbox_text_scroll_process(card, true);
    //line
    compo_cardbox_icon_set(card,1,UI_BUF_I351001_BUTTON_ICON_LINE_216X2_BIN);
    compo_cardbox_icon_set_pos(card,1,0,64/2-2);


    return frm;
}
//更新显示界面
static void func_set_sub_call_info_disp(void)
{
    compo_cardbox_t *cardbox_call_switch  = compo_getobj_byid(COMPO_CARD_CALL_SWITCH);
    compo_cardbox_t *cardbox_media_audio = compo_getobj_byid(COMPO_CARD_MEDIA_AUDIO);

    compo_cardbox_icon_set(cardbox_call_switch,1,uteModuleCallBtIsPowerOn()?BTN_SWITCH_ON:BTN_SWITCH_OFF);
    compo_cardbox_text_set_forecolor(cardbox_call_switch,0,uteModuleCallBtIsPowerOn()?make_color(0xff,0xff,0xff):make_color(0x80,0x80,0x80));
    compo_cardbox_icon_set(cardbox_media_audio,1,uteModuleCallIsEntertranmentVoiceOn()?BTN_SWITCH_ON:BTN_SWITCH_OFF);
    compo_cardbox_text_set_forecolor(cardbox_media_audio,0,uteModuleCallIsEntertranmentVoiceOn()?make_color(0xff,0xff,0xff):make_color(0x80,0x80,0x80));
}
#else
typedef struct f_call_info_t_
{
    bool value;
} f_call_info_t;

enum
{
    //card
    COMPO_CARD_START = 1,
    COMPO_CARD_1,
    COMPO_CARD_END,
};

static const u32 tbl_call_info_switch_res[] =
{
    0,         //ON
    0,         //OFF
};

static void switch_set_sub_call_info(void)
{
}


//通话音频开关相关页面
compo_form_t *func_set_sub_call_info_form_create(void)
{
    //新建窗体
    compo_form_t *frm = compo_form_create(true);

    return frm;
}
#endif // GUI_SCREEN_SIZE_240X284RGB_I330001_SUPPORT
//通话音频开关相关事件处理
static void func_set_sub_call_info_process(void)
{
    func_process();
}

//获取点击卡片的id
static u16 func_call_info_card_get_id(point_t pt)
{
    u16 i, id;
    u16 ret = 0;
    rect_t rect;
    compo_cardbox_t* cardbox = NULL;
    for(i = 0; i<COMPO_CARD_MAX-COMPO_CARD_START-1; i++)
    {
        id = COMPO_CARD_START + 1 + i;
        cardbox = compo_getobj_byid(id);
        rect = compo_cardbox_get_absolute(cardbox);
        if (compo_cardbox_get_visible(cardbox) && abs_s(pt.x - rect.x) * 2 <= rect.wid && abs_s(pt.y - rect.y) * 2 <= rect.hei)
        {
            ret = id;
            break;
        }
    }

    return ret;
}

//单击按钮
static void func_call_info_button_click(void)
{
    f_call_info_t *f_call_info = (f_call_info_t *)func_cb.f_cb;
    point_t pt = ctp_get_sxy();
    u16 compo_id = func_call_info_card_get_id(pt);
    switch(compo_id)
    {
        case COMPO_CARD_CALL_SWITCH:    //通话开关
            if(uteModuleCallBtIsPowerOn())
            {
                uteModuleCallBtPowerOff(UTE_BT_POWER_OFF_BUTTON);
            }
            else
            {
                uteModuleCallBtPowerOn(UTE_BT_POWER_ON_NORMAL);
            }
            func_set_sub_call_info_disp();
            break;
        case COMPO_CARD_MEDIA_AUDIO:    //媒体开关
            uteModuleCallChangeEntertranmentVoiceSwitchStatus();
            func_set_sub_call_info_disp();
            break;
        case COMPO_CARD_CALL_RESET:     //重置
            if(msgbox(i18n[STR_CONFIRM_RESET_OF_CALL_FUNCTION_DATA], NULL, NULL, MSGBOX_MODE_BTN_OKCANCEL, MSGBOX_MSG_TYPE_NONE) == MSGBOX_RES_OK)
            {
                uteModuleCallDeleteAllBookData();
                uteModuleCallDeleteCallRecords();
            }
            break;
        default:
            break;
    }
}

//通话音频开关相关功能消息处理
static void func_set_sub_call_info_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_call_info_button_click();
            break;
        default:
            func_message(msg);
            break;
    }
}

//进入通话音频开关相关功能
static void func_set_sub_call_info_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_call_info_t));
    func_cb.frm_main = func_set_sub_call_info_form_create();

    //初始化变量
    f_call_info_t *wrs = (f_call_info_t *)func_cb.f_cb;

    if(uteModuleSportGetIsOpenHandScreenOn())
    {
        wrs->value = true;
    }
    else
    {
        wrs->value = false;
    }
}

//退出通话音频开关相关功能
static void func_set_sub_call_info_exit(void)
{
    func_cb.last = FUNC_SET_SUB_CALL_INFO;
}

//通话音频开关相关功能
void func_set_sub_call_info(void)
{
    printf("%s\n", __func__);
    func_set_sub_call_info_enter();
    while (func_cb.sta == FUNC_SET_SUB_CALL_INFO)
    {
        func_set_sub_call_info_process();
        func_set_sub_call_info_message(msg_dequeue());
    }
    func_set_sub_call_info_exit();
}

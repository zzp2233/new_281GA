#include "include.h"
#include "func.h"
#include "ute_module_call.h"
#include "ute_module_localRingtone.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
#define SET_CARD_CNT ((int)(sizeof(tbl_set_sav_mode_card) / sizeof(tbl_set_sav_mode_card[0])))
#define BUTTON_ICON_OPEN UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_SELECTED_28X28_BIN
#define BUTTON_ICON_CLOSE UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_UNSELECTED_28X28_BIN

static void func_sav_mode_disp(void);
enum
{
    COMPO_ID_VIBRATE_ONLY = 1,
    COMPO_ID_VIBRATION_AND_RINGTONE,
    COMPO_ID_MUTE,
    COMPO_ID_NUM,
};

typedef struct f_sav_mode_t_
{
    page_tp_move_t *ptm;
} f_sav_mode_t;

typedef struct
{
    u32 str_idx;  // 文字
    u32 res_addr; // 图标
    u8 func_sta;  // 普通菜单模式
    u8 item_mode; // 是否带按键 1：带 0：不带
    u8 item_id;   // 菜单项ID
    u8 key_state; // 按键状态 1:开启 0:关闭
} f_setting_item_t;

f_setting_item_t tbl_set_sav_mode_card[] =
{
    {STR_VIBRATE_ONLY,UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_VIBRATION1_40X40_X16_Y60_BIN, FUNC_NULL, 1, COMPO_ID_VIBRATE_ONLY,0},     // 仅振动
    {STR_VIBRATION_AND_RINGTONE,UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_RING1_40X40_X16_Y126_BIN, FUNC_NULL, 1, COMPO_ID_VIBRATION_AND_RINGTONE,1},    // 响铃与振动
    {STR_MUTE,       UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_MUTE1_40X40_X16_Y192_BIN, FUNC_NULL, 1, COMPO_ID_MUTE,0},        // 静音
};

// 创建主菜单窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_set_sub_sav_mode_form_create(void)
{
    // 新建窗体
    compo_form_t *frm = compo_form_create(true);

    // 设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_VIBRATION_AND_RINGTONE]);
    // printf("func_set_sub_sav_mode_form_create\n");

    compo_cardbox_t *cardbox = compo_cardbox_create(frm, 0, 2, 1, GUI_SCREEN_WIDTH, 64);
    for(int i = 0; i < SET_CARD_CNT; i++)
    {
        cardbox = compo_cardbox_create(frm, 0, 3, 1, GUI_SCREEN_WIDTH, 64);
        compo_cardbox_set_location(cardbox,GUI_SCREEN_CENTER_X,80+64*i,GUI_SCREEN_WIDTH,64);
        compo_setid(cardbox, tbl_set_sav_mode_card[i].item_id);
        //图标
        compo_cardbox_icon_set(cardbox,0,tbl_set_sav_mode_card[i].res_addr);
        compo_cardbox_icon_set_location(cardbox,0, 20+16 - GUI_SCREEN_CENTER_X,0,40,40);

        //文本
        compo_cardbox_text_set_align_center(cardbox, 0, false);
        compo_cardbox_text_set_location(cardbox, 0, 68 - GUI_SCREEN_CENTER_X, -10, 100, 26);
        compo_cardbox_text_set_forecolor(cardbox,0,tbl_set_sav_mode_card[i].key_state==1 ?make_color(0x80,0x80,0x80):make_color(0xFF,0xFF,0xFF));
        compo_cardbox_text_set(cardbox,0,i18n[tbl_set_sav_mode_card[i].str_idx]);
        compo_cardbox_text_scroll_process(cardbox, true);

        //line
        compo_cardbox_icon_set(cardbox,1,UI_BUF_I351001_BUTTON_ICON_LINE_216X2_BIN);
        compo_cardbox_icon_set_location(cardbox,1, 108+12-GUI_SCREEN_CENTER_X,64/2,216,2);

        // 按键
        if(tbl_set_sav_mode_card[i].item_mode)
        {
            compo_cardbox_icon_set(cardbox,2,tbl_set_sav_mode_card[i].key_state ? BUTTON_ICON_OPEN : BUTTON_ICON_CLOSE);
            compo_cardbox_icon_set_pos(cardbox,2, 186+42/2-GUI_SCREEN_CENTER_X,0);
        }
    }
    func_sav_mode_disp();
    return frm;
}


#else
compo_form_t *func_set_sub_sav_mode_form_create(void)
{
    //新建窗体
    compo_form_t *frm = compo_form_create(true);

    return frm
}

#endif

//获取点击卡片的id
static u16 func_set_sav_mode_get_id(point_t pt)
{
    u16 i, id;
    u16 ret = 0;
    rect_t rect;
    compo_cardbox_t* cardbox = NULL;
    for(i = 0; i<COMPO_ID_NUM-1; i++)
    {
        id = COMPO_ID_VIBRATE_ONLY + i;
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
static void func_set_button_click(void)
{
    point_t pt = ctp_get_sxy();
    u16 compo_id = func_set_sav_mode_get_id(pt);
    if (compo_id <= 0 || compo_id > COMPO_ID_NUM)
    {
        return;
    }

    switch(compo_id)
    {
        case COMPO_ID_VIBRATE_ONLY:
            uteModuleGuiCommonSetPowerSavingModeOpen(false);
            if(!uteModuleGuiCommonGetPowerSavingModeOpen())
            {
                tft_bglight_set_level(uteModuleGuiCommonGetBackLightPercent(),true);
            }
            uteModuleLocalRingtoneSetMuteStatus(true,true);
            uteDrvMotorSetIsAllowMotorVibration(true);
            tbl_set_sav_mode_card[0].key_state = 1;
            tbl_set_sav_mode_card[1].key_state = 0;
            tbl_set_sav_mode_card[2].key_state = 0;
            break;
        case COMPO_ID_VIBRATION_AND_RINGTONE:
            uteModuleGuiCommonSetPowerSavingModeOpen(false);
            if(!uteModuleGuiCommonGetPowerSavingModeOpen())
            {
                tft_bglight_set_level(uteModuleGuiCommonGetBackLightPercent(),true);
            }
            uteModuleLocalRingtoneSetMuteStatus(false,true);
            uteDrvMotorSetIsAllowMotorVibration(true);
            tbl_set_sav_mode_card[0].key_state = 0;
            tbl_set_sav_mode_card[1].key_state = 1;
            tbl_set_sav_mode_card[2].key_state = 0;
            break;
        case COMPO_ID_MUTE:
            if(!uteModuleGuiCommonGetPowerSavingModeOpen())
            {
                tft_bglight_set_level(uteModuleGuiCommonGetBackLightPercent(),true);
            }
            uteModuleLocalRingtoneSetMuteStatus(true,true);
            uteDrvMotorSetIsAllowMotorVibration(false);
            tbl_set_sav_mode_card[0].key_state = 0;
            tbl_set_sav_mode_card[1].key_state = 0;
            tbl_set_sav_mode_card[2].key_state = 1;
            break;
        default:
            break;
    }
}

//更新显示界面
static void func_sav_mode_disp(void)
{
    compo_cardbox_t *vibrate_only  = compo_getobj_byid(COMPO_ID_VIBRATE_ONLY);
    compo_cardbox_t *vibrate_and_ring = compo_getobj_byid(COMPO_ID_VIBRATION_AND_RINGTONE);
    compo_cardbox_t *mute = compo_getobj_byid(COMPO_ID_MUTE);

    if(uteModuleGuiCommonGetPowerSavingModeOpen())//开启省电模式
    {
        uteModuleLocalRingtoneSetMuteStatus(true,true);
        uteDrvMotorSetIsAllowMotorVibration(false);

        tbl_set_sav_mode_card[0].key_state = 0;
        tbl_set_sav_mode_card[1].key_state = 0;
        tbl_set_sav_mode_card[2].key_state = 1;
    }
    compo_cardbox_icon_set(vibrate_only,0,tbl_set_sav_mode_card[0].key_state ? UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_VIBRATION1_40X40_X16_Y60_BIN : UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_VIBRATION2_40X40_X16_Y60_BIN);
    compo_cardbox_icon_set(vibrate_and_ring,0,tbl_set_sav_mode_card[1].key_state? UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_RING1_40X40_X16_Y126_BIN : UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_RING2_40X40_X16_Y126_BIN);
    compo_cardbox_icon_set(mute,0,tbl_set_sav_mode_card[2].key_state ? UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_MUTE1_40X40_X16_Y192_BIN : UI_BUF_I351001_28_SET_2_SOUNDS_HAPTICS_ICON_MUTE2_40X40_X16_Y192_BIN);

    compo_cardbox_icon_set(vibrate_only,2,tbl_set_sav_mode_card[0].key_state ? BUTTON_ICON_OPEN : BUTTON_ICON_CLOSE);
    compo_cardbox_icon_set(vibrate_and_ring,2,tbl_set_sav_mode_card[1].key_state? BUTTON_ICON_OPEN : BUTTON_ICON_CLOSE);
    compo_cardbox_icon_set(mute,2,tbl_set_sav_mode_card[2].key_state ? BUTTON_ICON_OPEN : BUTTON_ICON_CLOSE);

    compo_cardbox_text_set_forecolor(vibrate_only,0,tbl_set_sav_mode_card[0].key_state ? make_color(0xff,0xff,0xff) : make_color(0xa3,0xa3,0xa3));
    compo_cardbox_text_set_forecolor(vibrate_and_ring,0,tbl_set_sav_mode_card[1].key_state ? make_color(0xff,0xff,0xff) : make_color(0xa3,0xa3,0xa3));
    compo_cardbox_text_set_forecolor(mute,0,tbl_set_sav_mode_card[2].key_state ? make_color(0xff,0xff,0xff) : make_color(0xa3,0xa3,0xa3));
}

//设置事件处理
static void func_sav_mode_process(void)
{
    f_sav_mode_t *f_set = (f_sav_mode_t *)func_cb.f_cb;
    if(f_set->ptm)
    {
        compo_page_move_process(f_set->ptm);
    }
    func_sav_mode_disp();
    func_process();
}


//设置消息处理
static void func_sav_mode_message(size_msg_t msg)
{
    f_sav_mode_t *f_set = (f_sav_mode_t *)func_cb.f_cb;

    switch (msg)
    {
        case MSG_CTP_TOUCH:
            if(f_set->ptm)
            {
                compo_page_move_touch_handler(f_set->ptm);
            }
            break;
        case MSG_CTP_CLICK:
            func_set_button_click();
            break;

        default:
            func_message(msg);
            break;
    }

}

//退出设置功能
static void func_sav_mode_exit(void)
{
    f_sav_mode_t *f_set = (f_sav_mode_t *)func_cb.f_cb;
    if (f_set->ptm)
    {
        func_free(f_set->ptm);
    }
    func_cb.last = FUNC_SET_SUB_SAV_MODE;
}

//进入设置功能
static void func_sav_mode_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_sav_mode_t));
    func_cb.frm_main = func_set_sub_sav_mode_form_create();
    f_sav_mode_t *f_set = (f_sav_mode_t *)func_cb.f_cb;
    f_set->ptm = (page_tp_move_t *)func_zalloc(sizeof(page_tp_move_t));
    page_move_info_t info =
    {
        .title_used = true,
        .page_size =  200,
        .page_count = 1,
        .quick_jump_perc =10,
    };
    compo_page_move_init(f_set->ptm, func_cb.frm_main->page_body, &info);
}
void func_set_sub_sav_mode(void)
{
    printf("%s\n", __func__);

    func_sav_mode_enter();
    while (func_cb.sta == FUNC_SET_SUB_SAV_MODE)
    {
        func_sav_mode_process();
        func_sav_mode_message(msg_dequeue());
    }
    func_sav_mode_exit();
}


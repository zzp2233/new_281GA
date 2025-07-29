#include "include.h"
#include "func.h"
#include "ute_all_sports_int_algorithms.h"
#include "ute_module_sport.h"
#include "ute_drv_battery_common.h"
#include "func_cover.h"
#include "ute_drv_motor.h"
#include "ute_module_heart.h"
#include "ute_module_sportTarget.h"
#include "ute_application_common.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if UTE_MODULE_SCREENS_SPORT_SET_SUPPORT
enum
{
    COMPO_ID_BTN_TAG = 1,
    COMPO_ID_BTN_STAR,
    COMPO_ID_TXT_VAL,
    COMPO_ID_TXT_UNT,

    COMPO_ID_BTN_TIME,
    COMPO_ID_BTN_KCAL,
    COMPO_ID_BTN_DANS,
    COMPO_ID_BTN_NOGOL,

};

enum
{
    MAIN_PAGE,
    SET_PAGE,
    LIST_PAGE,
};

typedef enum SET_MODE_T
{
    SET_TIME_MODE = 1,
    SET_KCAL_MODE,
    SET_DANS_MODE,
} SET_MODE;

static SET_MODE list_mode;
static void sport_set_mode(SET_MODE mode)
{
    list_mode = mode;
}

SET_MODE sport_get_mode(void)
{
    return list_mode;
}

typedef struct f_sport_sub_set_list_t_
{
    bool no_wear_flag;
    bool click_is_enable;
    u32 tick;
} f_sport_sub_set_list_t;

bool sport_is_mult(int type)
{
    switch(type)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
        case SPORT_TYPE_INDOOR_WALK:
        case SPORT_TYPE_TRAIL_RUNNING:
        case SPORT_TYPE_OUTDOOR_WALK:
        case SPORT_TYPE_HIKING:
        case SPORT_TYPE_MARATHON:
#endif
            return true;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return true;
        default:
            return false;
    }
}

static compo_form_t* __this = NULL;
static u8 page_type = 0;
extern u32 func_sport_get_str(u8 sport_idx);
compo_form_t *func_sport_sub_set_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    int heart_value = uteModuleHeartGetHeartValue();
    uint8_t sportType = uteModuleSportGetAPPSendGPSType();

    char txt_buf[20];

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[func_sport_get_str(uteModuleSportTargetGetShowIndex())]);

    compo_picturebox_t *pic;
    pic = compo_picturebox_create(frm, UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_HEART_MAX_BIN);
    compo_picturebox_set_pos(pic, 88 + 50 / 2, 126 + 44 / 2);
    if(func_cb.sta == FUNC_SPORT_SUB_SET)
    {
        f_sport_sub_set_list_t* f_sport_sub_set = (f_sport_sub_set_list_t *)func_cb.f_cb;
        f_sport_sub_set->click_is_enable = (sportType == 0 && uteModuleSportGetMemoryFullType() == 0) ? true :false;

    }
    u32 index = (sportType == 0 && uteModuleSportGetMemoryFullType() == 0) ? UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_GO01_BIN:UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_GO00_BIN;
    compo_button_t *button = compo_button_create_by_image(frm,index);
    compo_button_set_pos(button,GUI_SCREEN_CENTER_X,252 + 158 / 2);
    compo_setid(button,COMPO_ID_BTN_STAR);

    compo_textbox_t *textbox = compo_textbox_create(frm, 3);/// 数据
    compo_textbox_set_font(textbox,UI_BUF_0FONT_FONT_NUM_64_BIN);
    compo_textbox_set_pos(textbox,146,98);
    compo_textbox_set_align_center(textbox, false);
    if(heart_value)
    {
        snprintf(txt_buf,sizeof(txt_buf),"%d",heart_value);
    }
    else
    {
        snprintf(txt_buf,sizeof(txt_buf),"--");
    }
    compo_textbox_set(textbox,txt_buf);
    compo_setid(textbox,COMPO_ID_TXT_VAL);
    area_t txt_leng = widget_text_get_area(textbox->txt);

    textbox = compo_textbox_create(frm, 6);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_location(textbox,156+txt_leng.wid,136,100, widget_text_get_max_height());
    compo_textbox_set(textbox,i18n[STR_PER_MINUTE]);
    compo_setid(textbox,COMPO_ID_TXT_UNT);

    textbox = compo_textbox_create(frm, 20);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_location(textbox,120,190,150, widget_text_get_max_height());
    compo_textbox_set(textbox,uteModuleSportTargetGetIsNoTarget() ? i18n[STR_SET_GOAL]:i18n[STR_NO_GOAL]);
    txt_leng = widget_text_get_area(textbox->txt);

    pic = compo_picturebox_create(frm, UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_NEXT_BIN);
    compo_picturebox_set_pos(pic, 134 + txt_leng.wid, 204);


    button = compo_button_create(frm);
    compo_button_set_location(button,GUI_SCREEN_CENTER_X,190 + 34 / 2,150,80);
    compo_setid(button,COMPO_ID_BTN_TAG);
    __this = frm;
    page_type = MAIN_PAGE;
    return frm;
}
compo_form_t *func_sport_sub_target_form_create(void)
{
    compo_form_t *frm = compo_form_create(true);
    ute_module_more_sports_data_t sportsData;
    uteModuleSportGetMoreSportsDatas(&sportsData);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SET_GOAL]);
    compo_button_t *button = compo_button_create_by_image(frm,UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_SETING_TIMES_BIN);
    compo_button_set_pos(button,19 + 150 / 2,98 + 90 / 2);
    compo_setid(button,COMPO_ID_BTN_TIME);

    compo_textbox_t *textbox = compo_textbox_create(frm, strlen(i18n[STR_CUSTOM_TIME]));/// 数据
    compo_textbox_set_pos(textbox,19 + 150 / 2,194 + 36 / 2);
    compo_textbox_set(textbox,i18n[STR_CUSTOM_TIME]);

    button = compo_button_create_by_image(frm,UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_SETING_KCAL_BIN);
    compo_button_set_pos(button,198 + 150 / 2,98 + 90 / 2);
    compo_setid(button,COMPO_ID_BTN_KCAL);

    textbox = compo_textbox_create(frm, strlen(i18n[STR_CALORIE]));/// 数据
    compo_textbox_set_pos(textbox,198 + 150 / 2,194 + 36 / 2);
    compo_textbox_set(textbox,i18n[STR_CALORIE]);

    printf("czh line %d,type %d\n",__LINE__,sportsData.saveData.sportsType);
    if(sport_is_mult(sportsData.saveData.sportsType))
    {
        button = compo_button_create_by_image(frm,UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_SETING_DIS_BIN);
        compo_button_set_pos(button,19 + 150 / 2,264 + 90 / 2);
        compo_setid(button,COMPO_ID_BTN_DANS);

        textbox = compo_textbox_create(frm, strlen(i18n[STR_DISTANCE]));/// 数据
        compo_textbox_set_pos(textbox,19 + 150 / 2,360 + 36 / 2);
        compo_textbox_set(textbox,i18n[STR_DISTANCE]);

        button = compo_button_create_by_image(frm,UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_NO_GOAL01_BIN);
        compo_button_set_pos(button,198 + 150 / 2,264 + 90 / 2);
        compo_setid(button,COMPO_ID_BTN_NOGOL);

        textbox = compo_textbox_create(frm, 10);/// 数据
        compo_textbox_set_pos(textbox,198 + 150 / 2,360 + 36 / 2);
        compo_textbox_set(textbox,i18n[STR_NO_GOAL]);
    }
    else
    {
        button = compo_button_create_by_image(frm,UI_BUF_I341001_3_EXERCISE_2_MOTION_TARGET_NO_GOAL01_BIN);
        compo_button_set_pos(button,19 + 150 / 2,264 + 90 / 2);
        compo_setid(button,COMPO_ID_BTN_NOGOL);

        textbox = compo_textbox_create(frm, 10);/// 数据
        compo_textbox_set_pos(textbox,19 + 150 / 2,360 + 36 / 2);
        compo_textbox_set(textbox,i18n[STR_NO_GOAL]);
    }

    __this = frm;
    page_type = SET_PAGE;
    return frm;
}


static void func_sport_sub_set_process(void)
{
    char txt_buf[20];
    int heart_value = uteModuleHeartGetHeartValue();
    f_sport_sub_set_list_t* f_sport_sub_set = (f_sport_sub_set_list_t *)func_cb.f_cb;
    compo_textbox_t *textbox = compo_getobj_byid(COMPO_ID_TXT_VAL);
    compo_textbox_t *textbox_unt = compo_getobj_byid(COMPO_ID_TXT_UNT);
    compo_button_t *button = compo_getobj_byid(COMPO_ID_BTN_STAR);
    switch(page_type)
    {
        case MAIN_PAGE:
            if(tick_check_expire(f_sport_sub_set->tick, 500))
            {
                f_sport_sub_set->tick = tick_get();
                if(ble_is_connect() && f_sport_sub_set->click_is_enable == false)
                {
                    uteModuleSportSetGPSStatus(GPS_LACATION_IDLE);
                    uteModuleSportSendMoreSportsGetGPSStatus(0x02);//ask APP no need send GPS
                    printf("czh line %d\n",__LINE__);
                }
                if (uteModuleSportGetGPSStatus() == GPS_LACATION_OK)
                {
                    printf("czh line %d\n",__LINE__);
                    f_sport_sub_set->click_is_enable = true;
                }
                u32 index = f_sport_sub_set->click_is_enable ? UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_GO01_BIN:UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_GO00_BIN;
                compo_button_set_bgimg(button,index);
                if(!uteModuleHeartIsWear())
                {
                    msgbox(i18n[STR_WEAR_CHECK], NULL, NULL, MSGBOX_MODE_BTN_OK, MSGBOX_MSG_TYPE_NONE);
                }
                if(heart_value)
                {
                    snprintf(txt_buf,sizeof(txt_buf),"%d",heart_value);
                }
                else
                {
                    snprintf(txt_buf,sizeof(txt_buf),"--");
                }
                compo_textbox_set(textbox,txt_buf);

                area_t txt_leng = widget_text_get_area(textbox->txt);
                compo_textbox_set_location(textbox_unt,156+txt_leng.wid,136,100, widget_text_get_max_height());
            }
            break;
        case SET_PAGE:
            break;
    }
    func_process();
}

static void func_sport_main_page_click()
{
    f_sport_sub_set_list_t* f_sport_sub_set = (f_sport_sub_set_list_t *)func_cb.f_cb;
    uint8_t sportType = 0;
    int id = compo_get_button_id();
    switch(id)
    {
        case COMPO_ID_BTN_TAG:
            compo_form_destroy(__this);
            func_cb.frm_main = func_sport_sub_target_form_create();

            break;
        case COMPO_ID_BTN_STAR:
#if APP_MODULE_SPORT_GPS_TRANSLATE_SUPPORT
            if (uteModuleSportGetMemoryFullType() == FULL_TYPE_IDLE)
            {
                if (f_sport_sub_set->click_is_enable)
                {
                    uteModuleSportTargetSetEditStatus(SPORT_TARGET_START);
                    uteModuleSportStartMoreSports(uteModuleSportMoreSportGetType(), 0x01, false);
                }
                else
                {
                    uteModuleSportSetGPSStatus(GPS_LACATION_ING);
                    uteModuleSportSendMoreSportsGetGPSStatus(0x01);
                }
            }
            else
            {
                //not enough memory
                ;//空间不足
            }

#endif
            break;
    }
}

static void func_sport_set_page_click()
{
    int id = compo_get_button_id();
    switch(id)
    {
        case COMPO_ID_BTN_TIME:
            sport_set_mode(SET_TIME_MODE);
            func_cb.sta = FUNC_SPORT_SUB_SET_LIST;
            break;
        case COMPO_ID_BTN_KCAL:
            sport_set_mode(SET_KCAL_MODE);
            func_cb.sta = FUNC_SPORT_SUB_SET_LIST;
            break;
        case COMPO_ID_BTN_DANS:
            sport_set_mode(SET_DANS_MODE);
            func_cb.sta = FUNC_SPORT_SUB_SET_LIST;
            break;
        case COMPO_ID_BTN_NOGOL:
            uteModuleSportTargetSetIsNoTarget(false);
            compo_form_destroy(func_cb.frm_main);
            func_cb.frm_main = func_sport_sub_set_form_create();
            break;
    }
}

static void func_sport_set_icon_click()
{
    switch(page_type)
    {
        case MAIN_PAGE:
            func_sport_main_page_click();
            break;
        case SET_PAGE:
            func_sport_set_page_click();
            break;
    }
}


static void func_sport_sub_set_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_sport_set_icon_click();                //单击图标
            break;
        case MSG_CTP_SHORT_RIGHT:
            if(page_type == SET_PAGE)
            {
                compo_form_destroy(__this);
                func_cb.frm_main = func_sport_sub_set_form_create();
            }
            else
            {
                func_cb.sta = FUNC_SPORT;                        //右滑缓慢退出任务
            }
            break;
        default:
            func_message(msg);
            break;
    }
}

static void func_sport_sub_set_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_sport_sub_set_list_t));
    func_cb.frm_main = func_sport_sub_set_form_create();

    uteModuleHeartStartSingleTesting(TYPE_HEART);
    uteModuleGuiCommonDisplayOffAllowGoBack(false);

}

//退出运动功能
static void func_sport_sub_set_exit(void)
{
    f_sport_sub_set_list_t *f_sport = (f_sport_sub_set_list_t *)func_cb.f_cb;
    func_cb.last = FUNC_SPORT_SUB_SET;
    uteModuleHeartStopSingleTesting(TYPE_HEART);
    uteModuleGuiCommonDisplayOffAllowGoBack(true);
}

//运动功能
void func_sport_sub_set(void)
{
    printf("%s\n", __func__);
    func_sport_sub_set_enter();
    while (func_cb.sta == FUNC_SPORT_SUB_SET)
    {
        func_sport_sub_set_process();
        func_sport_sub_set_message(msg_dequeue());
    }
    func_sport_sub_set_exit();
}

#endif //UTE_MODULE_SCREENS_SPORT_SET_SUPPORT
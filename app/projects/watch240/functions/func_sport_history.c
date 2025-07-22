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
#include "ute_module_systemtime.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if UTE_MODULE_SPORTS_HSTORY_RECORD_SUPPORT
static ute_module_sports_record_data_t sportsHistoryRecordData;

typedef struct sport_history_t_
{

} sport_history_t;

#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
static u8 page_type = 0;
enum
{
    PAGE_NO_DATA,
    PAGE_DATA,
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

static u8 sport_data_type(int type)
{
    switch(sys_cb.sport_idx)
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
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}
typedef struct sport_history_item_t_
{
    u32 res_addr;
    char*  txt;
    char*  time;
} sport_history_item_t;

static sport_history_item_t sport_history_list[UTE_MODULE_SPORT_DISPLAY_MAX_SPORT_NUM];
extern u32 func_sport_get_ui(u8 sport_idx);
static void sport_history_upadata(sport_history_item_t *sport_history_list)
{
    ute_module_systemtime_time_t time;
    uteModuleSystemtimeGetTime(&time);
    printf("czh line %d\n",__LINE__);
    char txt_buf[50];
    for(u8 i = 0; i < uteModuleSportsHistoryGetRecordTotalCnt(); i++)
    {
        printf("czh line %d\n",__LINE__);
        u8 mode = sportsHistoryRecordData.oneHistoryRecordData[i].sportsType;
        printf("czh line %d , mode = %d\n",__LINE__,mode);
        sport_history_list[i].res_addr = func_sport_get_ui(mode);
        printf("czh line %d , sport_history_list[i].res_addr = %d\n",__LINE__,sport_history_list[i].res_addr);
        if(sport_data_type(mode)!= LESS_DATA)
        {
            memset(txt_buf,0,sizeof(txt_buf));
            snprintf(txt_buf,sizeof(txt_buf),"%d.%02d",sportsHistoryRecordData.oneHistoryRecordData[i].sportDistanceInteger,\
                     sportsHistoryRecordData.oneHistoryRecordData[i].sportDistanceDecimals);
            sport_history_list[i].txt = txt_buf;
            printf("czh line %d\n",__LINE__);
        }
        else
        {
            memset(txt_buf,0,sizeof(txt_buf));
            snprintf(txt_buf,sizeof(txt_buf),"%d",sportsHistoryRecordData.oneHistoryRecordData[i].sportCaloire);
            sport_history_list[i].txt = txt_buf;
            printf("czh line %d\n",__LINE__);
        }

        memset(txt_buf,0,sizeof(txt_buf));
        if(sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.day == time.day)
        {
            u8 sportsDateHour = sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.hour;
            if (time.is12HourTime)
            {
                if (sportsDateHour >= 12)
                {
                    sportsDateHour = sportsDateHour - 12;
                }
                if (sportsDateHour == 0)
                {
                    sportsDateHour = 12;
                }
            }
            sprintf(txt_buf, "%02d:%02d", sportsDateHour, sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.min);
            sport_history_list[i].time = txt_buf;
            printf("czh line %d\n",__LINE__);
        }
        else
        {
            sprintf(txt_buf, "%02d/%02d", sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.month, sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.day);
            sport_history_list[i].time = txt_buf;
            printf("czh line %d\n",__LINE__);

        }
    }
}
compo_form_t *func_sport_history_nodata_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, "运动记录");

    compo_picturebox_t * pic;
    compo_textbox_t *textbox;

    pic = compo_picturebox_create(frm,UI_BUF_I341001_4_SPORTS_RECORD_NODATE_BIN);
    compo_picturebox_set_pos(pic,GUI_SCREEN_CENTER_X,142 + 118 / 2);

    textbox = compo_textbox_create(frm, strlen(i18n[STR_NO_DATA]));///公里文本
    compo_textbox_set_location(textbox,GUI_SCREEN_CENTER_X, 297 + 48 / 2, 300,45);
    compo_textbox_set(textbox, i18n[STR_NO_DATA]);
    page_type = PAGE_NO_DATA;
    return frm;
}
#define CARD_W (342)
#define CARD_H (104)
#define CARD_X (26)
#define CARD_Y (147)
#define CARD_SPACE (118)
#define PRO_X(a)    ((a) - CARD_X - CARD_W / 2)
#define PRO_Y(a)    ((a) - CARD_Y - CARD_H / 2)
compo_form_t *func_sport_history_data_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, "运动记录");
    printf("czh line %d\n",__LINE__);
    uteModuleSportsHistoryRecordSetIsHistoryRecordData(true);
    uteModuleSportsHistoryRecordGetData(&sportsHistoryRecordData);
    printf("czh line %d\n",__LINE__);
    //新建菜单列表
    sport_history_upadata(sport_history_list);
    for(u8 i=0; i<uteModuleSportsHistoryGetRecordTotalCnt(); i++)
    {
        printf("czh line %d\n",__LINE__);
        compo_cardbox_t *cardbox = compo_cardbox_create(frm,0,2,4,CARD_W,CARD_H);
        compo_cardbox_set_pos(cardbox,GUI_SCREEN_CENTER_X,CARD_Y + CARD_H / 2 + (i * CARD_SPACE));

        compo_cardbox_icon_set_pos(cardbox,0,PRO_X(23) + 66 / 2,PRO_Y(166) + 66 / 2);
        compo_cardbox_icon_set(cardbox, 0, sport_history_list[i].res_addr);
        printf("czh line %d\n",__LINE__);
        printf("czh line %d , sport_history_list[i].res_addr = %d\n",__LINE__,sport_history_list[i].res_addr);
        compo_cardbox_icon_set_pos(cardbox,1,PRO_X(322) + 14 / 2,PRO_Y(166) + 66 / 2);
        compo_cardbox_icon_set(cardbox, 1, UI_BUF_I341001_4_SPORTS_RECORD_NEXT_BIN);
        printf("czh line %d\n",__LINE__);

        compo_cardbox_text_set_location(cardbox,0,PRO_X(109),PRO_Y(170),180,55);
        compo_cardbox_text_set_font(cardbox,0, UI_BUF_0FONT_FONT_NUM_48_BIN);
        compo_cardbox_text_set_align_center(cardbox,0, false);
        compo_cardbox_text_set(cardbox,0,sport_history_list[i].txt);
        printf("czh line %d\n",__LINE__);

        compo_cardbox_text_set_location(cardbox,1,PRO_X(109),PRO_Y(204),180,55);
        compo_cardbox_text_set_font(cardbox,1, UI_BUF_0FONT_FONT_NUM_48_BIN);
        compo_cardbox_text_set_align_center(cardbox,0, false);
        compo_cardbox_text_set(cardbox,1,sport_history_list[i].time);
        printf("czh line %d\n",__LINE__);

    }
    page_type = PAGE_DATA;
    return frm;
}


compo_form_t *func_sport_history_form_create(void)
{
    compo_form_t *frm = NULL;
    printf("czh line %d, number = %d\n",__LINE__,uteModuleSportsHistoryGetRecordTotalCnt());
    if (uteModuleSportsHistoryGetRecordTotalCnt() == 0)
    {
        frm = func_sport_history_nodata_form_create();
    }
    else
    {
        frm = func_sport_history_data_form_create();
    }



    return frm;
}

static void func_sport_history_process(void)
{
    func_process();
}


static void func_sport_history_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            break;
        default:
            func_message(msg);
            break;
    }
}

static void func_sport_history_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(sport_history_t));
    func_cb.frm_main = func_sport_history_form_create();

}

//退出运动功能
static void func_sport_history_exit(void)
{
    uteModuleSportsHistoryRecordSetIsHistoryRecordData(false);
}
#else

static void func_sport_history_process(void)
{
    func_process();
}


static void func_sport_history_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            break;
        default:
            func_message(msg);
            break;
    }
}

static void func_sport_history_enter(void)
{


}

//退出运动功能
static void func_sport_history_exit(void)
{
}
#endif
//运动功能
void func_sport_history(void)
{
    printf("%s\n", __func__);
    func_sport_history_enter();
    while (func_cb.sta == FUNC_SPORT_HISTORY)
    {
        func_sport_history_process();
        func_sport_history_message(msg_dequeue());
    }
    func_sport_history_exit();
}
#endif //UTE_MODULE_SPORTS_HSTORY_RECORD_SUPPORT
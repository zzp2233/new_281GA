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
bool sport_history_page = false;
typedef struct sport_history_t_
{
    page_tp_move_t *ptm;
} sport_history_t;

#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
static u8 page_type = 0;
enum
{
    PAGE_NO_DATA,
    PAGE_DATA,
    PAGE_SUMMARY,
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

//组件ID
enum
{
    //卡片
    COMPO_ID_CARD_0 = 1,
    COMPO_ID_CARD_19 = 19,
    COMPO_ID_BTN_SHAPE,

};

static u8 sport_data_type(int type)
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
    char  txt[20];
    char  time[20];
} sport_history_item_t;
#define HISTORY_MAX 7
static sport_history_item_t sport_history_list[HISTORY_MAX];
extern u32 func_sport_get_ui(u8 sport_idx);
extern compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_DISPLAY_MAX_SPORT_NUM];
extern void func_sport_list_reorder(compo_listbox_item_t *sportList);
static void sport_history_upadata(sport_history_item_t *sport_history_list)
{
    ute_module_systemtime_time_t time;
    uteModuleSystemtimeGetTime(&time);
    char txt_buf[20];
    for(u8 i = 0; i < uteModuleSportsHistoryGetRecordTotalCnt(); i++)
    {
        u8 mode = sportsHistoryRecordData.oneHistoryRecordData[i].sportsType;
        u8 index = uteModuleSportFindHundredSportIndexByMode(mode);
        func_sport_list_reorder(tbl_sport_list_sort);
        sport_history_list[i].res_addr = func_sport_get_ui(index);
        if(sport_data_type(mode)!= LESS_DATA)
        {
            memset(txt_buf,0,sizeof(txt_buf));
            snprintf(txt_buf,sizeof(txt_buf),"%d.%02d",sportsHistoryRecordData.oneHistoryRecordData[i].sportDistanceInteger,\
                     sportsHistoryRecordData.oneHistoryRecordData[i].sportDistanceDecimals);
            memcpy(sport_history_list[i].txt,txt_buf,sizeof(txt_buf));
        }
        else
        {
            memset(txt_buf,0,sizeof(txt_buf));
            snprintf(txt_buf,sizeof(txt_buf),"%d",sportsHistoryRecordData.oneHistoryRecordData[i].sportCaloire);
            memcpy(sport_history_list[i].txt,txt_buf,sizeof(txt_buf));

        }
        if(sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.day == time.day)
        {
            u8 sportsDateHour = sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.hour;
            if (time.is12HourTime)
            {
                if (sportsDateHour > 12)
                {
                    sportsDateHour = sportsDateHour - 12;
                }
                if (sportsDateHour == 0)
                {
                    sportsDateHour = 12;
                }
            }
            memset(txt_buf,0,sizeof(txt_buf));
            sprintf(txt_buf, "%02d:%02d", sportsDateHour, sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.min);
            memcpy(sport_history_list[i].time,txt_buf,sizeof(txt_buf));
        }
        else
        {
            memset(txt_buf,0,sizeof(txt_buf));
            sprintf(txt_buf, "%02d/%02d", sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.month, sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.day);
            memcpy(sport_history_list[i].time,txt_buf,sizeof(txt_buf));
        }
    }
}
compo_form_t *func_sport_history_nodata_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_EXERCISE_RECODE]);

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
    char txt_buf[20];
    ute_module_systemtime_time_t time;
    uteModuleSystemtimeGetTime(&time);
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_EXERCISE_RECODE]);
    uteModuleSportsHistoryRecordSetIsHistoryRecordData(true);
    uteModuleSportsHistoryRecordGetData(&sportsHistoryRecordData);

    compo_shape_t * shape = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
    ute_compo_shape_set(shape,GUI_SCREEN_CENTER_X,71 + 62 / 2,342,62,12,0XFF,make_color(0x33,0x33,0x33));
    ute_compo_setid_for_btn(shape,COMPO_ID_BTN_SHAPE);

    compo_textbox_t *textbox = compo_textbox_create(frm, strlen(i18n[STR_LAST_SUMMARY]));
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_location(textbox,26,84,290,46);
    compo_textbox_set(textbox, i18n[STR_LAST_SUMMARY]);

    compo_picturebox_t * pic = compo_picturebox_create(frm, UI_BUF_I341001_4_SPORTS_RECORD_NEXT_BIN);
    compo_picturebox_set_pos(pic, 330, 71 + 62 / 2);

    //新建菜单列表
    sport_history_upadata(sport_history_list);
    printf("uteModuleSportsHistoryGetRecordTotalCnt() = %d\n",uteModuleSportsHistoryGetRecordTotalCnt());
    uint8_t count = uteModuleSportsHistoryGetRecordTotalCnt() > HISTORY_MAX ? HISTORY_MAX :uteModuleSportsHistoryGetRecordTotalCnt(); //最大七条，否则ram不够
    for(u8 i=0; i<count; i++)
    {
        u8 mode = sportsHistoryRecordData.oneHistoryRecordData[i].sportsType;
        compo_cardbox_t *cardbox = compo_cardbox_create(frm,0,2,3,CARD_W,CARD_H);
        compo_cardbox_set_pos(cardbox,GUI_SCREEN_CENTER_X,CARD_Y + CARD_H / 2 + (i * CARD_SPACE));
        compo_setid(cardbox, COMPO_ID_CARD_0 + i);

        compo_cardbox_icon_set_pos(cardbox,0,PRO_X(23) + 66 / 2,PRO_Y(166) + 66 / 2);
        compo_cardbox_icon_set(cardbox, 0, sport_history_list[i].res_addr);
        compo_cardbox_icon_set_pos(cardbox,1,PRO_X(335) + 14 / 2,PRO_Y(166) + 66 / 2);
        compo_cardbox_icon_set(cardbox, 1, UI_BUF_I341001_4_SPORTS_RECORD_NEXT_BIN);

        compo_cardbox_text_set_location(cardbox,0,PRO_X(109),PRO_Y(160),180,55);
        compo_cardbox_text_set_font(cardbox,0, UI_BUF_0FONT_FONT_NUM_48_BIN);
        compo_cardbox_text_set_align_center(cardbox,0, false);
        compo_cardbox_text_set(cardbox,0,sport_history_list[i].txt);

        area_t txt_wid = widget_text_get_area(cardbox->text[0]);

        compo_cardbox_text_set_location(cardbox,1,PRO_X(129 + txt_wid.wid),PRO_Y(164),180,55);
        compo_cardbox_text_set_align_center(cardbox,1, false);
        int index = 0;
        if(sport_data_type(mode)!= LESS_DATA)
        {
            index = uteModuleSystemtimeGetDistanceMiType() ? STR_MILE : STR_KILOMETRE;
        }
        else
        {
            index = STR_KCAL;
        }
        compo_cardbox_text_set(cardbox,1,i18n[index]);


        compo_cardbox_text_set_location(cardbox,2,PRO_X(109),PRO_Y(210),180,55);
        compo_cardbox_text_set_font(cardbox,2, UI_BUF_0FONT_FONT_NUM_28_BIN);
        compo_cardbox_text_set_align_center(cardbox,2, false);
        compo_cardbox_text_set(cardbox,2,sport_history_list[i].time);
        txt_wid = widget_text_get_area(cardbox->text[0]);

        if(sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.day == time.day && time.is12HourTime)
        {
            u8 sportsDateHour = sportsHistoryRecordData.oneHistoryRecordData[i].startSportTime.hour;
            index = STR_AM;
            if (sportsDateHour >= 12)
            {
                sportsDateHour = sportsDateHour - 12;
                index = STR_PM;
            }
            if (sportsDateHour == 0)
            {
                sportsDateHour = 12;
            }

            widget_page_t *widget_page = widget_page_create(frm->page_body);
            widget_set_location(widget_page, GUI_SCREEN_CENTER_X,210 + (i * CARD_SPACE),GUI_SCREEN_WIDTH,70);
            widget_page_scale_to(widget_page,GUI_SCREEN_WIDTH * 0.8,70 * 0.8);

            compo_textbox_t* textbox = compo_textbox_create_for_page(frm,widget_page, 6);
            compo_textbox_set_align_center(textbox, false);
            compo_textbox_set_location(textbox,109 + txt_wid.wid,35,230,46);
            compo_textbox_set(textbox,i18n[index]);
        }

        shape = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
        ute_compo_shape_set(shape,GUI_SCREEN_CENTER_X,CARD_Y + CARD_H + 10 + (i * CARD_SPACE),320,1,0,0XFF,make_color(0x25,0x25,0x25));

    }
    page_type = PAGE_DATA;
    return frm;
}

compo_form_t *func_sport_history_summary_form_create(void)
{
    compo_form_t *frm = compo_form_create(true);
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE & 0xFD);
    compo_form_set_title(frm, i18n[STR_SUMMARY]);

    compo_picturebox_t *picbox = NULL;
    compo_textbox_t *textbox = NULL;
    char txt_buf[20];

    int total_time = 0;
    int total_kcal = 0;
    for(u8 i = 0; i < uteModuleSportsHistoryGetRecordTotalCnt(); i++)
    {
        total_time = total_time + sportsHistoryRecordData.oneHistoryRecordData[i].totalTime;
        total_kcal = total_kcal + sportsHistoryRecordData.oneHistoryRecordData[i].sportCaloire;
    }
#define SPACE_Y 118
    picbox = compo_picturebox_create(frm, UI_BUF_I341001_3_EXERCISE_4_COUNTDOWN_ICON_SPORTS_TIMES_BIN);
    compo_picturebox_set_pos(picbox, 20 + 66 / 2, 90 + 66 / 2);

    textbox = compo_textbox_create(frm, strlen(i18n[STR_TOAL_DURATION]));
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_location(textbox,113,86,240,40);
    compo_textbox_set(textbox, i18n[STR_TOAL_DURATION]);

    /*运动时长->数据*/
    memset(txt_buf,0,sizeof(txt_buf));
    snprintf(txt_buf,sizeof(txt_buf),"%02ld:%02ld:%02ld",total_time/60/60,total_time/60%60,total_time%60);
    textbox = compo_textbox_create(frm, strlen(txt_buf));
    compo_textbox_set_font(textbox, UI_BUF_0FONT_FONT_NUM_38_BIN);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_pos(textbox,113,125);
    compo_textbox_set(textbox, txt_buf);

    compo_shape_t * shape = compo_shape_create(frm, COMPO_SHAPE_TYPE_RECTANGLE);
    compo_shape_set_location(shape,GUI_SCREEN_CENTER_X,182,320,1);
    compo_shape_set_color(shape, make_color(0x33,0x33,0x33));

    picbox = compo_picturebox_create(frm, UI_BUF_I341001_3_EXERCISE_5_EXERCISING_ICON_KCAL_BIN);
    compo_picturebox_set_location(picbox, 20 + 66 / 2, 90 + 66 / 2 + SPACE_Y,66,66);

    textbox = compo_textbox_create(frm, 30);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_location(textbox,113,86 + SPACE_Y,240,40);
    memset(txt_buf,0,sizeof(txt_buf));
    snprintf(txt_buf,sizeof(txt_buf),"%s(%s)",i18n[STR_TOAL_CALORIES],i18n[STR_KCAL]);
    compo_textbox_set(textbox, txt_buf);

    /*运动时长->数据*/
    memset(txt_buf,0,sizeof(txt_buf));
    snprintf(txt_buf,sizeof(txt_buf),"%d",total_kcal);
    textbox = compo_textbox_create(frm, strlen(txt_buf));
    compo_textbox_set_font(textbox, UI_BUF_0FONT_FONT_NUM_38_BIN);
    compo_textbox_set_align_center(textbox, false);
    compo_textbox_set_pos(textbox,113,125 + SPACE_Y);
    compo_textbox_set(textbox, txt_buf);

    page_type = PAGE_SUMMARY;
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
    sport_history_t *sport_history = (sport_history_t *)func_cb.f_cb;
    switch(page_type)
    {
        case PAGE_DATA:
            if(sport_history->ptm)
            {
                compo_page_move_process(sport_history->ptm);
            }
            break;
        case PAGE_NO_DATA:
        case PAGE_SUMMARY:
            break;
    }
    func_process();
}
//单击按钮
static void func_sport_history_button_click(void)
{
    rect_t rect;
    point_t pt = ctp_get_sxy();
    //编辑/开关闹钟
    uint8_t count = uteModuleSportsHistoryGetRecordTotalCnt() > HISTORY_MAX ? HISTORY_MAX :uteModuleSportsHistoryGetRecordTotalCnt(); //最大七条，否则ram不够
    for(u8 i=0; i<count; i++)
    {
        compo_cardbox_t *cardbox = compo_getobj_byid(COMPO_ID_CARD_0 + i);
        if (compo_cardbox_btn_is(cardbox, pt))
        {
            rect_t rect = compo_cardbox_get_icon_absolute(cardbox, 0);
            if (abs_s(pt.x - rect.x) <= rect.wid && abs_s(pt.y - rect.y)  <= rect.hei * 2)
            {
                ;//func_cb.sta = FUNC_SPORT_FINISH;
            }
            else
            {
                uteModuleSportsSetHistoryRecordDisplayIndex(i & 0xff);
                sport_history_page = true;
                func_cb.sta = FUNC_SPORT_FINISH;
            }
        }
    }
    u32 id = compo_get_button_id();
    switch(id)
    {
        case COMPO_ID_BTN_SHAPE:
            compo_form_destroy(func_cb.frm_main);
            func_cb.frm_main = func_sport_history_summary_form_create();
            break;
    }
}

static void func_sport_history_message(size_msg_t msg)
{
    sport_history_t *sport_history = (sport_history_t *)func_cb.f_cb;

    switch (msg)
    {
        case MSG_CTP_TOUCH:
            if(sport_history->ptm)
            {
                compo_page_move_touch_handler(sport_history->ptm);
            }
            break;
        case MSG_CTP_CLICK:
            switch(page_type)
            {
                case PAGE_DATA:
                    func_sport_history_button_click();
                    break;
                case PAGE_NO_DATA:
                    break;
            }
            break;
        case MSG_CTP_SHORT_RIGHT:
            switch(page_type)
            {
                case PAGE_DATA:
                case PAGE_NO_DATA:
                    func_message(msg);
                    break;
                case PAGE_SUMMARY:
                    compo_form_destroy(func_cb.frm_main);
                    func_cb.frm_main = func_sport_history_data_form_create();

                    break;
            }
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
    sport_history_t *sport_history = (sport_history_t *)func_cb.f_cb;
    u8 count = uteModuleSportsHistoryGetRecordTotalCnt();
    sport_history->ptm = (page_tp_move_t *)func_zalloc(sizeof(page_tp_move_t));
    page_move_info_t info =
    {
        .title_used = true,
        .page_size = ((count + 1) * 118)+ 100,
        .page_count = 1,
        .quick_jump_perc = 40,
        .up_over_perc = count ? 1 : 0,
        .down_over_perc = count ? 1 : 0,
    };
    compo_page_move_init(sport_history->ptm, func_cb.frm_main->page_body, &info);
    sport_history_page = false;
}

//退出运动功能
static void func_sport_history_exit(void)
{
    sport_history_t *sport_history = (sport_history_t *)func_cb.f_cb;
    func_cb.last = FUNC_SPORT_HISTORY;
    uteModuleSportsHistoryRecordSetIsHistoryRecordData(false);
    if (sport_history->ptm)
    {
        func_free(sport_history->ptm);
    }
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
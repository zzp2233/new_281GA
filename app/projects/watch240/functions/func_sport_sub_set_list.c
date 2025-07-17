#include "include.h"
#include "func.h"
#include "ute_all_sports_int_algorithms.h"
#include "ute_module_sport.h"
#include "ute_drv_battery_common.h"
#include "func_cover.h"
#include "ute_drv_motor.h"
#include "ute_module_heart.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if UTE_MODULE_SCREENS_SPORT_SET_SUPPORT

#define TXT_SPACING    (92)
#define CENTER_TXT_Y   (170 - TXT_SPACING + 66/2)
static const uint8_t txt_num[7] = {0, 10, 20, 30, 40,50,60}; // 固定数组
static const uint16_t SPORT_TIME_TXT_Y[5]= {CENTER_TXT_Y-TXT_SPACING*2,CENTER_TXT_Y-TXT_SPACING,CENTER_TXT_Y,CENTER_TXT_Y+TXT_SPACING,CENTER_TXT_Y+TXT_SPACING*2}; ///文本Y轴

enum
{
    COMPO_ID_BTN_SURE=1,
    COMPO_ID_TXT_1,
    COMPO_ID_TXT_2,
    COMPO_ID_TXT_3,
    COMPO_ID_TXT_4,
    COMPO_ID_TXT_5,
    COMPO_ID_BTN_MIN_BG,
};
typedef struct f_sport_sub_set_list_t_
{
    char str[30];
    compo_listbox_t *listbox;
    bool touch_flag;
    u8 breathe_min[5];
    s32 move_dy;
    s32 move_dy_data;
    u8 min;
    s8 num_offset;
} f_sport_sub_set_list_t;

typedef enum SET_MODE_T
{
    SET_TIME_MODE = 1,
    SET_KCAL_MODE,
    SET_DANS_MODE,
} SET_MODE;

enum
{
    TIME_PAGE,
    KCAL_PAGE,
    DANS_PAGE,
};

// 函数功能：根据timer和num偏移量更新timer，并生成环形排列的timer_data数组
static void func_sport_taget_get_timer(uint8_t *timer, uint8_t *timer_data, s8 num)
{
    // 1. 计算偏移后的索引
    int new_index = (*timer + num) % 7;
    if (new_index < 0)
    {
        new_index += 7;
    }
    // 2. 更新timer指向的值
    *timer = new_index;
    // 3. 生成环形排列的timer_data数组
    for (int i = 0; i < 5; i++)
    {
        int idx = (new_index - 2 + i) % 7;
        if (idx < 0)
        {
            idx += 7;
        }
        timer_data[i] = txt_num[idx];
    }
}

static u8 page_type = 0;
static compo_form_t* set_time_list_creat(void)
{
    compo_form_t *frm = compo_form_create(true);
    char txt_buf[20];
    u8 txt_data[5];
    u8 set_time = uteModuleSportTargetGetTimeGoal() / 60 / 10;

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_CUSTOM_TIME]);

    func_sport_taget_get_timer(&set_time,txt_data,0);///获取时间
    //创建一个页面用于限制滚动的时间文本
    widget_page_t* page = widget_page_create(frm->page_body);
    widget_set_location(page, GUI_SCREEN_CENTER_X, 75+252/2, GUI_SCREEN_WIDTH,252);
    for(int idx=COMPO_ID_TXT_1; idx<=COMPO_ID_TXT_5; idx++) ///创建滑动文本
    {
        memset(txt_buf,0,sizeof(txt_buf));
        compo_textbox_t *txt = compo_textbox_create_for_page(frm,page,2);
        compo_textbox_set_font(txt,UI_BUF_0FONT_FONT_NUM_54_BIN);
        compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,SPORT_TIME_TXT_Y[idx-COMPO_ID_TXT_1]);
        snprintf(txt_buf,sizeof(txt_buf),"%02d",txt_data[idx-COMPO_ID_TXT_1]);
        compo_setid(txt,idx);
        compo_textbox_set(txt,txt_buf);
        compo_textbox_set_forecolor(txt,idx==COMPO_ID_TXT_3 ? COLOR_WHITE : COLOR_GRAY);
    }

    compo_textbox_t *txt = compo_textbox_create_for_page(frm,page,strlen(i18n[STR_MIN]));
    compo_textbox_set_align_center(txt,false);
    compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X+42,SPORT_TIME_TXT_Y[2]);
    compo_textbox_set(txt,i18n[STR_MIN]);

    compo_button_t * btn_min = compo_button_create(frm);///分钟滑动按钮
    compo_button_set_location(btn_min,GUI_SCREEN_CENTER_X,75+252/2,200,252);
    compo_setid(btn_min,COMPO_ID_BTN_MIN_BG);

    compo_button_t * btn_ok = compo_button_create_by_image(frm,UI_BUF_I341001_28_SET_CONFIRM_BIN);///确定按钮
    compo_button_set_pos(btn_ok,GUI_SCREEN_CENTER_X,GUI_SCREEN_HEIGHT-gui_image_get_size(UI_BUF_I341001_28_SET_CONFIRM_BIN).hei/2-20);
    compo_setid(btn_ok,COMPO_ID_BTN_SURE);


    if(func_cb.sta == FUNC_SPORT_SUB_SET_LIST)
    {
        f_sport_sub_set_list_t*f_sport_sub_set_list = (f_sport_sub_set_list_t*)func_cb.f_cb;
        for(int i=0; i<5; i++)
        {
            f_sport_sub_set_list->breathe_min[i]  = txt_data[i];
        }
        f_sport_sub_set_list->min  = txt_data[2];
    }
    page_type = TIME_PAGE;
    return frm;
}

static compo_form_t* set_kcal_list_creat(void)
{
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_CALORIE]);
    page_type = KCAL_PAGE;
    return frm;
}

static compo_form_t* set_dans_list_creat(void)
{
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_DISTANCE]);
    page_type = DANS_PAGE;
    return frm;
}

compo_form_t *func_sport_sub_set_list_form_create(void)
{
    compo_form_t *frm;
    switch(sport_get_mode())
    {
        case SET_TIME_MODE:
            frm = set_time_list_creat();
            break;
        case SET_KCAL_MODE:
            frm = set_kcal_list_creat();
            break;
        case SET_DANS_MODE:
            frm = set_dans_list_creat();
            break;
    }
    return frm;
}

/*函数功能：滑动处理*/
static void func_sport_set_time_move(void)
{
    f_sport_sub_set_list_t*f_sport_sub_set_list = (f_sport_sub_set_list_t*)func_cb.f_cb;

    if(f_sport_sub_set_list->touch_flag == true)
    {
        s8 txt_buf[20];
        s32 dx, dy;
        f_sport_sub_set_list->touch_flag = ctp_get_dxy(&dx, &dy);
        if(f_sport_sub_set_list->touch_flag == true)//触摸状态
        {
            f_sport_sub_set_list->move_dy = (dy%TXT_SPACING);

            if( dy != 0 && f_sport_sub_set_list->num_offset != dy/TXT_SPACING)
            {
                s8 set_offset = -(dy/TXT_SPACING)+f_sport_sub_set_list->num_offset;//获取偏移
                func_sport_taget_get_timer(&f_sport_sub_set_list->min,f_sport_sub_set_list->breathe_min,set_offset);///获取时间
                f_sport_sub_set_list->num_offset = dy/TXT_SPACING;
                f_sport_sub_set_list->min = f_sport_sub_set_list->breathe_min[2];
            }
            for(int idx=COMPO_ID_TXT_1; idx<=COMPO_ID_TXT_5; idx++) ///创建滑动文本
            {
                compo_textbox_t *txt = compo_getobj_byid(idx);
                memset(txt_buf,0,sizeof(txt_buf));
                compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,SPORT_TIME_TXT_Y[idx-COMPO_ID_TXT_1]+f_sport_sub_set_list->move_dy);
                snprintf(txt_buf,sizeof(txt_buf),"%02d",f_sport_sub_set_list->breathe_min[idx-COMPO_ID_TXT_1]);
                compo_textbox_set(txt,txt_buf);
                compo_textbox_set_forecolor(txt,idx==COMPO_ID_TXT_3 ? COLOR_WHITE : COLOR_GRAY);
            }
        }
        else   //松手状态
        {
            f_sport_sub_set_list->num_offset = 0;
            for(int idx=COMPO_ID_TXT_1; idx<=COMPO_ID_TXT_5; idx++) ///创建滑动文本
            {
                compo_textbox_t *txt = compo_getobj_byid(idx);
                compo_textbox_set_pos(txt,GUI_SCREEN_CENTER_X,SPORT_TIME_TXT_Y[idx-COMPO_ID_TXT_1]);
            }
        }
    }
}
static void func_sport_sub_set_list_process(void)
{
    switch(page_type)
    {
        case TIME_PAGE:
            func_sport_set_time_move();
            break;
        case KCAL_PAGE:
            break;
        case DANS_PAGE:
            break;

    }
    func_process();
}
static void func_sport_set_time_touch_handle(void)
{
    f_sport_sub_set_list_t*f_sport_sub_set_list = (f_sport_sub_set_list_t*)func_cb.f_cb;
    if(f_sport_sub_set_list->touch_flag == false)
    {
        switch(compo_get_button_id())
        {
            case COMPO_ID_BTN_MIN_BG:
                f_sport_sub_set_list->touch_flag = true;
                break;
        }
    }

}

static void func_sport_set_icon_click()
{
    f_sport_sub_set_list_t*f_sport_sub_set_list = (f_sport_sub_set_list_t*)func_cb.f_cb;
    switch(page_type)
    {
        case TIME_PAGE:
            uteModuleSportTargetSetTimeGoal(f_sport_sub_set_list->min*60);
            func_cb.sta = FUNC_SPORT_SUB_SET;
            break;
        case KCAL_PAGE:
            break;
        case DANS_PAGE:
            break;

    }
}
static void func_sport_sub_set_list_message(size_msg_t msg)
{
    int id = compo_get_button_id();
    switch (msg)
    {
        case MSG_CTP_TOUCH:
            func_sport_set_time_touch_handle();
            break;
        case MSG_CTP_CLICK:
            if(id == COMPO_ID_BTN_SURE)
            {
                func_sport_set_icon_click();                //单击图标
            }
            break;
        default:
            func_message(msg);
            break;
    }
}


static void func_sport_sub_set_list_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_sport_sub_set_list_t));
    func_cb.frm_main = func_sport_sub_set_list_form_create();

}

//退出运动功能
static void func_sport_sub_set_list_exit(void)
{
    f_sport_sub_set_list_t *f_sport = (f_sport_sub_set_list_t *)func_cb.f_cb;
    func_cb.last = FUNC_SPORT_SUB_SET_LIST;
}
//运动功能
void func_sport_sub_set_list(void)
{
    printf("%s\n", __func__);
    func_sport_sub_set_list_enter();
    while (func_cb.sta == FUNC_SPORT_SUB_SET_LIST)
    {
        func_sport_sub_set_list_process();
        func_sport_sub_set_list_message(msg_dequeue());
    }
    func_sport_sub_set_list_exit();
}
#endif //UTE_MODULE_SCREENS_SPORT_SET_SUPPORT
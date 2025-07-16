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
typedef struct f_sport_sub_set_list_t_
{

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
static u8 page_type = 0;
static compo_form_t* set_time_list_creat(void)
{
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_CUSTOM_TIME]);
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
static void func_sport_sub_set_list_process(void)
{
    func_process();
}

static void func_sport_sub_set_list_message(size_msg_t msg)
{
    switch (msg)
    {
        case MSG_CTP_CLICK:
            //func_sport_set_icon_click();                //单击图标
            break;
        case MSG_CTP_SHORT_RIGHT:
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
#include "include.h"
#include "func.h"
#include "func_clock.h"
#include "ute_module_systemtime.h"
#include "ute_module_weather.h"
#include "ute_module_call.h"
#include "func_cover.h"
typedef struct f_alarm_clock_sub_label_t_
{

} f_alarm_clock_sub_label_t;
#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
compo_form_t *func_alarm_clock_sub_label_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, "标签");

    return frm;
}

static void func_alarm_clock_sub_label_process(void)
{
    func_process();
}
static void func_alarm_clock_sub_label_message(size_msg_t msg)
{

    switch (msg)
    {
        case MSG_CTP_TOUCH:
            break;
        case MSG_CTP_CLICK:
            //func_alarm_clock_sub_edit_card_click();
            break;

        case MSG_CTP_SHORT_UP:
        case MSG_CTP_SHORT_DOWN:
        case MSG_CTP_SHORT_LEFT:
        case MSG_CTP_LONG:

            break;

            break;

        default:
            func_message(msg);
            break;
    }
}

#else
compo_form_t *func_alarm_clock_sub_label_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    return frm;
}

static void func_alarm_clock_sub_label_process(void)
{
    func_process();
}
static void func_alarm_clock_sub_label_message(size_msg_t msg)
{
    func_message(msg);
}
#endif

static void func_alarm_clock_label_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_alarm_clock_sub_label_t));
    func_cb.frm_main = func_alarm_clock_sub_label_form_create();

    f_alarm_clock_sub_label_t *f_alarm_clock_sub_label = (f_alarm_clock_sub_label_t*)func_cb.f_cb;

}

static func_alarm_clock_sub_label_exit(void)
{
    func_cb.last = FUNC_ALARM_CLOCK_SUB_LABEL;
}

void func_alarm_clock_sub_label(void)
{
    printf("%s\n", __func__);
    func_alarm_clock_label_enter();
    while (func_cb.sta == FUNC_ALARM_CLOCK_SUB_LABEL)
    {
        func_alarm_clock_sub_label_process();
        func_alarm_clock_sub_label_message(msg_dequeue());
    }
    func_alarm_clock_sub_label_exit();
}
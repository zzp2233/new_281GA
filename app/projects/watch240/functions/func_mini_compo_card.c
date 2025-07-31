#include "include.h"

#if 1

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#define CARD_START_POS_Y        (96+CARD_HEIGHT/2)
#define CARD_WIDTH      348
#define CARD_HEIGHT     158
#define CARD_GAP        14

#define CARD_SCALE_START_POS            (CARD_START_POS_Y+CARD_HEIGHT)//350                                                                     //卡片开始缩小位置
#define CARD_SCALE_STOP_POS             (CARD_SCALE_START_POS+70)//400                                                                     //卡片停止缩小位置
#define CARD_SCALE_STOP_Y               (CARD_SCALE_STOP_POS + 156 * 2)                                         //卡片停止缩小实际位置（越大缩小越慢，可见叠加越多）
#define CARD_WIDTH_MIN                  200                                                                     //卡片缩小的最小宽度
#define CARD_UNVISIBLE_POS_TOP          (-160)                                                                  //卡片超出屏幕顶部某位置后设为不可见
#define CARD_UNVISIBLE_POS_BOTTOM       (CARD_SCALE_STOP_Y + 156)                                               //卡片缩到最小后实际位置大于某值设为不可见
#define CARD_BG_GRAY_START              70                                                                      //卡片开始缩小位置处背景的灰度
#define CARD_BG_GRAY_STOP               20                                                                      //卡片停止缩小位置处背景的灰度
#define GRAY_LV(x)                      make_color(x, x, x)                                                     //生成灰度颜色值（0:黑 255:白）

#define CARD_EDIT_HEI                   90

#define SPRING_Y_MAX                    0                                                                       //回弹到顶部时的ofs_y
#define SPRING_Y_MIN                    (GUI_SCREEN_CENTER_Y - ((func_cb.mini_sort_cnt+1) * CARD_HEIGHT + CARD_GAP))                    //回弹到底部时的ofs_y
#define DRAG_Y_MAX                      (SPRING_Y_MAX + 30)                                                     //拖动到顶部时的ofs_y
#define DRAG_Y_MIN                      (SPRING_Y_MIN - 78)                                                     //拖动到底部时的ofs_y

#define DRAG_AUTO_SPEED     12

#define VOICE_POS_Y        8+76/2
#define VOICE_PIC_WID      76
#define VOICE_PIC_HEI      76


enum
{
    COMPO_ID_BTN_VOICE = 1,
    COMPO_ID_PIC_VOICE,
    COMPO_ID_BTN_EDIT,

    COMPO_ID_CARD_START,
    //不可再CARD START 后面添加任何COMPO_ID, 要添加就再前面添加！！！
};

typedef struct f_mini_compo_card_t_
{
    s32 ofs_y;
    s32 ofs_y_drag;
    s8 focus_card;                  //靠近屏幕中央的卡片序号
    bool flag_drag;                 //开始拖动
    bool flag_move_auto;            //自动移到坐标
    s32 moveto_y;                   //设定自动移到的坐标
    s16 moveto_card;                //设定自动移到的卡片序号
    u32 tick;
} f_mini_compo_card_t;

compo_cardbox_t* func_mini_compo_card_create_by_sta(compo_form_t* frm, u16 sta)
{
    printf("%s create sta = %d\n", __func__, sta);
    compo_cardbox_t* card = NULL;
    switch (sta)
    {
        case FUNC_ACTIVITY:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_EVREY_DAY_ACTIVITY]);
            break;

        case FUNC_BT:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_MUSIC]);
            break;

        case FUNC_HEARTRATE:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_HEART_RATE]);
            break;

        case FUNC_BLOOD_OXYGEN:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_BLOOD_OXYGEN_UINT]);
            break;

        case FUNC_PRESSURE:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_STRESS]);
            break;

        case FUNC_ALARM_CLOCK:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_ALARM_CLOCK]);
            break;

        case FUNC_WEATHER:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_WEATHER]);
            break;

        case FUNC_SLEEP:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_SLEEP]);
            break;

        case FUNC_SPORT_HISTORY:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_EXERCISE_RECODE]);
            break;

        case FUNC_WOMEN_HEALTH:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_WOMEN_HEALTH]);
            break;

        case FUNC_STOPWATCH:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, CARD_WIDTH/2, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_STOP_WATCH]);
            break;

        case FUNC_TIMER:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, 100, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_TIMER]);
            break;

        case FUNC_WORLD_CLOCK:
            card = compo_cardbox_create(frm, 1, 0, 1, CARD_WIDTH, CARD_HEIGHT);
            compo_cardbox_rect_set_color(card, 0, COLOR_GRAY);
            compo_cardbox_rect_set_location(card, 0, 0, 0, CARD_WIDTH, CARD_HEIGHT, 38);
            compo_cardbox_text_set_align_center(card, 0, false);
            compo_cardbox_text_set_location(card, 0, 18-CARD_WIDTH/2, 18-CARD_HEIGHT/2, 100, widget_text_get_height());
            compo_cardbox_text_set(card, 0, i18n[STR_WORLD_CLOCK]);
            break;
    }
    return card;
}

static void func_mini_compo_card_update(s32 ofs_y, bool creating)
{
    s16 x, y, w, h, card_y, card_w;
    u8 card_id = 0;
    u16 dc;  //当前卡片中心距屏幕中心距离
    u16 dc_min = GUI_SCREEN_CENTER_Y;
    component_t *compo = (component_t *)compo_pool_get_top();
    while (compo != NULL )
    {

        switch (compo->id)
        {
            case COMPO_ID_BTN_VOICE:
                x = GUI_SCREEN_CENTER_X;
                y = VOICE_POS_Y;
                w = VOICE_PIC_WID;
                h = VOICE_PIC_HEI;
                card_y = VOICE_POS_Y;
                card_id = 0;
                break;
            case COMPO_ID_PIC_VOICE:
                x = GUI_SCREEN_CENTER_X;
                y = VOICE_POS_Y;
                w = VOICE_PIC_WID;
                h = VOICE_PIC_HEI;
                card_y = VOICE_POS_Y;
                card_id = 1;
                break;
            case COMPO_ID_BTN_EDIT:
                x = GUI_SCREEN_CENTER_X;
                card_y = y = CARD_START_POS_Y + (CARD_HEIGHT + CARD_GAP) * (func_cb.mini_sort_cnt-1) + CARD_HEIGHT/2 + gui_image_get_size(UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_ICON_BTN_CUSTOM_BIN).hei/2 + CARD_GAP;
                w = gui_image_get_size(UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_ICON_BTN_CUSTOM_BIN).wid;
                h = gui_image_get_size(UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_ICON_BTN_CUSTOM_BIN).hei;
                card_id = func_cb.mini_sort_cnt+1;
                break;
            default:
                if (compo->id >= COMPO_ID_CARD_START && compo->id < COMPO_ID_CARD_START+func_cb.mini_sort_cnt)   //卡片组件
                {
                    card_id = compo->id - COMPO_ID_CARD_START;
                    x = GUI_SCREEN_CENTER_X;
                    card_y = y = CARD_START_POS_Y + (CARD_HEIGHT + CARD_GAP) * (func_cb.mini_sort_cnt-1-card_id);
                    printf("[update] id[%d], xy[%d,%d]\n", card_id, x, y);
                    w = CARD_WIDTH;
                    h = CARD_HEIGHT;
                    card_id += 2;
                }
                break;
        }

        //计算偏移、缩放
        card_w = CARD_WIDTH;
        card_y += ofs_y;
        y += ofs_y;
        dc = abs_s(card_y - GUI_SCREEN_CENTER_Y);
        if (creating == false && dc < dc_min)    //焦点，创建时不使用f_cb
        {
            f_mini_compo_card_t *f_mini_compo_card = (f_mini_compo_card_t*)func_cb.f_cb;
            f_mini_compo_card->focus_card = card_id;
            dc_min = dc;
//            TRACE("focus[%d]\n", card_id);
        }
        if (card_y > CARD_SCALE_START_POS && card_y < CARD_UNVISIBLE_POS_BOTTOM)
        {
            if (card_y > CARD_SCALE_STOP_Y)    //缩到最小后保持一段时间
            {
                y -= card_y - CARD_SCALE_STOP_Y;
                card_y = CARD_SCALE_STOP_Y;
            }
            if (card_w > CARD_WIDTH_MIN)
            {
                //缩放
                s16 card_w_org = card_w;
                card_w -= (card_w - CARD_WIDTH_MIN) * (card_y - CARD_SCALE_START_POS) / (CARD_SCALE_STOP_Y - CARD_SCALE_START_POS);
                w = w * card_w / card_w_org;
                h = h * card_w / card_w_org;
                x += (GUI_SCREEN_CENTER_X - x) * (card_w_org - card_w) / card_w_org;
                y += (card_y - y) * (card_w_org - card_w) / card_w_org;
                //偏移
                s16 card_y_org = card_y;
                card_y = CARD_SCALE_START_POS + (CARD_SCALE_STOP_POS - CARD_SCALE_START_POS) * (card_y - CARD_SCALE_START_POS) / (CARD_SCALE_STOP_Y - CARD_SCALE_START_POS);
                y += card_y - card_y_org;
            }
        }

        //设置位置和大小
        bool unvisible = card_y < CARD_UNVISIBLE_POS_TOP || card_y >= CARD_UNVISIBLE_POS_BOTTOM;
        if (compo->type == COMPO_TYPE_CARDBOX)
        {
            compo_cardbox_t *cardbox = (compo_cardbox_t *)compo;
            compo_cardbox_set_location(cardbox, x, y, w, h);
            u8 level = y > CARD_SCALE_START_POS ? \
                       (y < CARD_SCALE_STOP_POS ? \
                        (CARD_BG_GRAY_START - (CARD_BG_GRAY_START - CARD_BG_GRAY_STOP) * (y - CARD_SCALE_START_POS) / (CARD_SCALE_STOP_POS - CARD_SCALE_START_POS)) : \
                        CARD_BG_GRAY_STOP
                       ) : \
                       CARD_BG_GRAY_START;
//            TRACE("gray[%d]\n", level);
            compo_cardbox_rect_set_color(cardbox, 0, GRAY_LV(level));   //背景颜色
            compo_cardbox_rect_set_color(cardbox, 1, GRAY_LV(level));
            if (unvisible)
            {
                compo_cardbox_set_visible(cardbox, false);
            }
            else
            {
                compo_cardbox_set_visible(cardbox, true);
            }
        }
        else if (compo->type == COMPO_TYPE_PICTUREBOX)
        {
            compo_picturebox_t *pic = (compo_picturebox_t *)compo;
            compo_picturebox_set_location(pic, x, y, w, h);
//            compo_picturebox_set_size(pic, w, h);
            if (unvisible)
            {
                compo_picturebox_set_visible(pic, false);
            }
            else
            {
                compo_picturebox_set_visible(pic, true);
            }
        }
        else if (compo->type == COMPO_TYPE_BUTTON)
        {
            compo_button_t *btn = (compo_button_t *)compo;
            compo_button_set_location(btn, x, y, w, h);
//            compo_picturebox_set_size(pic, w, h);
            if (unvisible)
            {
                compo_button_set_visible(btn, false);
            }
            else
            {
                compo_button_set_visible(btn, true);
            }
        }


        compo = compo_get_next(compo);          //遍历组件
    }

}

compo_form_t* func_mini_compo_card_form_create(void)
{
    compo_form_t* frm = compo_form_create(true);

    compo_button_t* edit_btn = compo_button_create_by_image(frm, UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_ICON_BTN_CUSTOM_BIN);
//    compo_button_set_pos(edit_btn, GUI_SCREEN_CENTER_X, CARD_START_POS_Y + (CARD_HEIGHT + CARD_GAP) * (func_cb.mini_sort_cnt-1) + CARD_HEIGHT/2);
    compo_setid(edit_btn, COMPO_ID_BTN_EDIT);

    for (int i=0; i<func_cb.mini_sort_cnt; i++)
    {
        compo_cardbox_t* card = func_mini_compo_card_create_by_sta(frm, func_cb.mini_tbl_sort[func_cb.mini_sort_cnt-1-i]);
        compo_setid(card, COMPO_ID_CARD_START+i);
    }

    compo_picturebox_t* pic = compo_picturebox_create(frm, UI_BUF_I341001_2_HONEYCOMB_CIRCLE_ICON_VOICE_ASSISTANT_BIN);
//    compo_picturebox_set_location(pic, GUI_SCREEN_CENTER_X, VOICE_POS_Y, VOICE_PIC_WID, VOICE_PIC_HEI);
    compo_setid(pic, COMPO_ID_PIC_VOICE);
    compo_button_t* voice_btn = compo_button_create(frm);
//    compo_button_set_location(voice_btn, GUI_SCREEN_CENTER_X, VOICE_POS_Y, VOICE_PIC_WID, VOICE_PIC_HEI);
    compo_setid(voice_btn, COMPO_ID_BTN_VOICE);

    func_mini_compo_card_update(0, true);

    return frm;
}


static s16 func_mini_compo_card_limit_y(s16 ofs_y)
{
    ofs_y = MIN(DRAG_Y_MAX, MAX(DRAG_Y_MIN, ofs_y));
    return ofs_y;
}

static void func_mini_compo_card_process(void)
{
    f_mini_compo_card_t *f_mini_compo_card = (f_mini_compo_card_t*)func_cb.f_cb;

    for (int i=0; i<func_cb.mini_sort_cnt; i++)
    {
        compo_cardbox_t *card = compo_getobj_byid(COMPO_ID_CARD_START + i);
        compo_cardbox_text_scroll_process(card, true);
    }

    if (f_mini_compo_card->flag_drag)
    {
        s32 dx, dy;
        f_mini_compo_card->flag_drag = ctp_get_dxy(&dx, &dy);
        if (f_mini_compo_card->flag_drag)
        {
            //拖动页面
            f_mini_compo_card->ofs_y_drag = func_mini_compo_card_limit_y(f_mini_compo_card->ofs_y + dy);
            func_mini_compo_card_update(f_mini_compo_card->ofs_y_drag, false);
        }
        else
        {
            //抬手
            f_mini_compo_card->ofs_y = f_mini_compo_card->ofs_y_drag;
            s16 last_dy = ctp_get_last_dxy().y;
            s16 to_y = f_mini_compo_card->ofs_y + (last_dy * DRAG_AUTO_SPEED);
//            f_mini_compo_card->moveto_y =
            f_mini_compo_card->flag_move_auto = true;
            f_mini_compo_card->tick = tick_get();
        }
    }
    else if (f_mini_compo_card->flag_move_auto)
    {
        //自动移动
    }


    func_process();
}

static void func_mini_compo_card_message(size_msg_t msg)
{
    f_mini_compo_card_t *f_mini_compo_card = (f_mini_compo_card_t*)func_cb.f_cb;

    if (f_mini_compo_card->flag_drag)
    {
        evt_message(msg);       //拖动中，只处理部分消息
        return;
    }
    else if (f_mini_compo_card->flag_move_auto)
    {
        switch (msg)
        {
            case MSG_CTP_TOUCH:   //自动移动过程中，触屏停止
                f_mini_compo_card->flag_drag = true;
                f_mini_compo_card->flag_move_auto = false;
                break;

            case MSG_QDEC_FORWARD:  //向前滚动菜单
                if (++f_mini_compo_card->moveto_card > f_mini_compo_card->focus_card)
                {
//                f_mini_compo_card->moveto_y = func_clock_sub_card_align_by_idx(f_mini_compo_card->moveto_card);
                }
                break;

            case MSG_QDEC_BACKWARD:
                if (--f_mini_compo_card->moveto_card < f_mini_compo_card->focus_card)
                {
//                f_mini_compo_card->moveto_y = func_clock_sub_card_align_by_idx(f_mini_compo_card->moveto_card);
                }
                break;

            default:
                evt_message(msg);
                break;
        }
        return;
    }

    switch (msg)
    {
        case MSG_CTP_CLICK:
//            func_clock_sub_card_click_handler();
            break;

        case MSG_CTP_SHORT_UP:
        case MSG_CTP_SHORT_DOWN:
//            if (msg == MSG_CTP_SHORT_DOWN && ctp_get_sxy().y < EXIT_Y_MAX) {   //下滑返回到时钟主界面
//                func_clock_sub_card_switch_to_clock(false);
//            } else {
            f_mini_compo_card->flag_drag = true;
            f_mini_compo_card->flag_move_auto = false;
//            }
            break;

        case MSG_CTP_SHORT_LEFT:
        case MSG_CTP_SHORT_RIGHT:
        case MSG_CTP_LONG:
            break;

        case MSG_QDEC_FORWARD:
            f_mini_compo_card->flag_move_auto = true;
            if (++f_mini_compo_card->moveto_card > f_mini_compo_card->focus_card)
            {
//                f_mini_compo_card->moveto_y = func_clock_sub_card_align_by_idx(f_mini_compo_card->moveto_card);
            }
            TRACE("focus_card[%d] to_y[%d]\n", f_mini_compo_card->focus_card, f_mini_compo_card->moveto_y);
            break;

        case MSG_QDEC_BACKWARD:
            f_mini_compo_card->flag_move_auto = true;
            if (--f_mini_compo_card->moveto_card < f_mini_compo_card->focus_card)
            {
//                f_mini_compo_card->moveto_y = func_clock_sub_card_align_by_idx(f_mini_compo_card->moveto_card);
            }
            TRACE("focus_card[%d] to_y[%d]\n", f_mini_compo_card->focus_card, f_mini_compo_card->moveto_y);
            break;

        case KU_BACK:
//            func_clock_sub_card_switch_to_clock(true);  //单击BACK键返回到时钟主界面
            break;

        default:
            func_message(msg);
            break;
    }

}

static void func_mini_compo_card_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_mini_compo_card_t));

    func_cb.frm_main = func_mini_compo_card_form_create();

    f_mini_compo_card_t *f_mini_compo_card = (f_mini_compo_card_t*)func_cb.f_cb;

}

static void func_mini_compo_card_exit(void)
{
    func_cb.last = FUNC_MINI_COMPO_CARD;
}

void func_mini_compo_card(void)
{
    printf("%s\n", __func__);
    func_mini_compo_card_enter();
    while (func_cb.sta == FUNC_MINI_COMPO_CARD)
    {
        func_mini_compo_card_process();
        func_mini_compo_card_message(msg_dequeue());
    }
    func_mini_compo_card_exit();
}

#endif // 1

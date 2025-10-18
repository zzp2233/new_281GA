#include "include.h"
#include "func.h"
#include "ute_module_log.h"

#define TRACE_EN 1

#if TRACE_EN
#define TRACE(...) printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif


#if UTE_MODULE_SCREENS_COMPO_SELECT_LIST_SUPPORT

#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT

enum
{
    COMPO_ID_BTN_1=1,
    COMPO_ID_BTN_2,
    COMPO_ID_BTN_3,
    COMPO_ID_BTN_4,
    COMPO_ID_BTN_5,
    COMPO_ID_BTN_6,
    COMPO_ID_BTN_7,
};

typedef struct f_compo_select_item_t_
{
    u32 res_addr;
    u16 btn_id;
    u16 vidx;       //系统控制位
} f_compo_select_item_t;

#define ITEM_CNT sizeof(f_compo_select_item) / sizeof(f_compo_select_item[0])

static f_compo_select_item_t f_compo_select_item[] =
{
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_ACTIVITY_114X141_X4_Y46_X63_Y80_BIN, COMPO_ID_BTN_1,  SYS_CTL_FUNC_ACTIVITY_ON},
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_SLEEP_114X141_X122_Y46_BIN, COMPO_ID_BTN_2,           SYS_CTL_FUNC_SLEEP_ON   },
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_JEART_RATE_114X141_X4_Y191_BIN, COMPO_ID_BTN_3,       SYS_CTL_FUNC_HEART_ON   },
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_SPO2_114X141_X4_Y336_BIN, COMPO_ID_BTN_4,             SYS_CTL_FUNC_SPO2_ON    },
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_STRESS_114X141_X122_Y336_BIN, COMPO_ID_BTN_5,         SYS_CTL_FUNC_PRESSURE_ON},
    {UI_BUF_I351001_3_CUSTOMIZE_ICON_WEATHER_114X141_X4_Y481_BIN, COMPO_ID_BTN_6,          SYS_CTL_FUNC_WEATHER_ON },
};


static const compo_listbox_item_t tbl_list_data[] =
{
    {STR_EVREY_DAY_ACTIVITY,               .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_ACTIVITY_ON},  //活动记录
    {STR_SLEEP,                            .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_SLEEP_ON},     //睡眠
    {STR_HEART_RATE,                       .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_HEART_ON},     //心率
    {STR_BLOOD_OXYGEN,                     .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_SPO2_ON},      //血氧
    {STR_STRESS,                           .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_PRESSURE_ON},  //压力
    {STR_WEATHER,                          .item_mode = COMPO_LISTBOX_ITEM_MODE_SWITCH, .vidx = SYS_CTL_FUNC_WEATHER_ON},   //天气
};

// static u8 list_data_sort[] =
// {
//     SYS_CTL_FUNC_ACTIVITY_ON,
//     SYS_CTL_FUNC_SLEEP_ON,
//     SYS_CTL_FUNC_HEART_ON,
//     SYS_CTL_FUNC_SPO2_ON,
//     SYS_CTL_FUNC_PRESSURE_ON,
//     SYS_CTL_FUNC_WEATHER_ON,
// };

// const u8 SYS_CTL_ON_TO_FUNC_STA_TABLE[] =
// {
// #if UTE_MODULE_SCREENS_ACTIVITY_SUPPORT
//     SYS_CTL_FUNC_ACTIVITY_ON,       FUNC_ACTIVITY,
// #endif // UTE_MODULE_SCREENS_ACTIVITY_SUPPORT
// #if UTE_MODULE_SCREENS_SLEEP_SUPPORT
//     SYS_CTL_FUNC_SLEEP_ON,          FUNC_SLEEP,
// #endif // UTE_MODULE_SCREENS_SLEEP_SUPPORT
// #if UTE_MODULE_SCREENS_HEARTRATE_SUPPORT
//     SYS_CTL_FUNC_HEART_ON,          FUNC_HEARTRATE,
// #endif // UTE_MODULE_SCREENS_HEARTRATE_SUPPORT
// #if UTE_MODULE_SCREENS_BLOOD_OXYGEN_SUPPORT
//     SYS_CTL_FUNC_SPO2_ON,           FUNC_BLOOD_OXYGEN,
// #endif // UTE_MODULE_SCREENS_BLOOD_OXYGEN_SUPPORT
// #if UTE_MODULE_SCREENS_PRESSURE_SUPPORT
//     SYS_CTL_FUNC_PRESSURE_ON,       FUNC_PRESSURE,
// #endif
// #if UTE_MODULE_SCREENS_WEATHER_SUPPORT
//     SYS_CTL_FUNC_WEATHER_ON,        FUNC_WEATHER,
// #endif

// };

/* 共用func_compo_select_sub.c 中的部分数据和函数 */
extern u8 list_data_sort[];
extern const u8 SYS_CTL_ON_TO_FUNC_STA_TABLE[ITEM_CNT*2];
extern void reorder_list_data_sort(void);
extern void list_data_sort_add(u8 vidx);


typedef struct f_select_list_t_
{
    page_tp_move_t *ptm;
    f_compo_select_item_t *item;
} f_select_list_t;


#define BTN_WIDTH 114
#define BTN_HIGHT 141

#define START_X 4+BTN_WIDTH/2
#define START_Y 46+BTN_HIGHT/2

#define D_X 4
#define D_Y 4

/*************************************** STATIC FUNCTION ****************************************/

// 根据顺序获取按钮的坐标
static s16 get_select_btn_x(u8 n)
{
    s16 start_x = START_X;
    TRACE("x=%d\n",start_x + (n%2) * (BTN_WIDTH+D_X));
    return start_x + (n%2) * (BTN_WIDTH+D_X);
}

static s16 get_select_btn_y(u8 n)
{
    s16 start_y = START_Y;
    TRACE("y=%d\n",start_y + (n/2) * (BTN_HIGHT+D_Y));
    return start_y + (n/2) * (BTN_HIGHT+D_Y);
}


/*************************************** STATIC FUNCTION ****************************************/

compo_form_t * func_compo_select_list_create(void)
{
    //新建窗体
    compo_form_t *frm = compo_form_create(true);
    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE);
    compo_form_set_title(frm, i18n[STR_COMPO_SELECT]);

    compo_button_t * btn;

    u8 cnt = 0;//显示的个数:也是关闭标志位的组件个数

    for(int i=0; i<ITEM_CNT; i++)//i 对应sort 数组中的顺序
    {
        if(!bsp_sys_get_ctlbit(list_data_sort[i]))
        {
            for(int j=0; j<ITEM_CNT; j++)//j 对应sort 元素在 f_compo_select_item 中的位置
            {
                if(f_compo_select_item[j].vidx == list_data_sort[i])
                {
                    TRACE("compo[%d]:%s,j=%d\n",i,i18n[tbl_list_data[j].str_idx],j);
                    btn = compo_button_create_by_image(frm,f_compo_select_item[j].res_addr);
                    compo_button_set_pos(btn,get_select_btn_x(cnt),get_select_btn_y(cnt));
                    compo_setid(btn,f_compo_select_item[j].btn_id);
                    cnt++;
                }

            }

        }
    }

    return frm;
}

static void func_compo_select_list_process(void)
{
    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;
    if(f_select_list->ptm)
    {
        compo_page_move_process(f_select_list->ptm);
    }
    func_process();
}

static void func_compo_select_list_click(void)
{
    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;

    int id = compo_get_button_id();
    TRACE("BTN ID: %d\n",id);
    if(id >= COMPO_ID_BTN_1 && id <= COMPO_ID_BTN_7)
    {
        list_data_sort_add(f_compo_select_item[id-1].vidx);
        bsp_sys_set_ctlbit(f_compo_select_item[id-1].vidx,1);

        func_cb.last = FUNC_CLOCK;//退出后回表盘
        func_switch_to(SYS_CTL_ON_TO_FUNC_STA_TABLE[(id*2)-1], FUNC_SWITCH_ZOOM_FADE);
    }
}

#else
compo_form_t * func_compo_select_list_create(void)
{
    //新建窗体
    compo_form_t *frm = compo_form_create(true);
    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE);
    compo_form_set_title(frm, i18n[STR_COMPO_SELECT]);
    return frm;
}
static void func_compo_select_list_process(void)
{
    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;
    if(f_select_list->ptm)
    {
        compo_page_move_process(f_select_list->ptm);
    }
    func_process();
}
#endif

static void func_compo_select_list_message(size_msg_t msg)
{
    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;
    switch (msg)
    {
        case MSG_CTP_TOUCH:
            if(f_select_list->ptm)
            {
                compo_page_move_touch_handler(f_select_list->ptm);
            }
            break;
        case MSG_CTP_CLICK:
            func_compo_select_list_click();
            break;
        default:
            func_message(msg);
            break;
    }
}

static void func_compo_select_list_enter(void)
{
#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
    reorder_list_data_sort();//根据实际界面重新排序
#endif

    func_cb.f_cb = func_zalloc(sizeof(f_select_list_t));
    func_cb.frm_main = func_compo_select_list_create();

    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;
    f_select_list->ptm = (page_tp_move_t *)func_zalloc(sizeof(page_tp_move_t));

#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
    TRACE("func_cb.sort_cnt=%d\n",func_cb.sort_cnt);
    TRACE("UTE_CUI_SCREEN_TBL_SORT_CNT_DEFAULT+1-func_cb.sort_cnt)/2 = %d\n",(UTE_CUI_SCREEN_TBL_SORT_CNT_DEFAULT+1-func_cb.sort_cnt)/2);
    page_move_info_t info =
    {
        .title_used = true,
        .page_size = (BTN_HIGHT+D_Y) * ((UTE_CUI_SCREEN_TBL_SORT_CNT_DEFAULT+2-func_cb.sort_cnt)/2),
        .page_count = 1,
        // .jump_perc = 20,
        // .quick_jump_perc = GUI_SCREEN_HEIGHT,
        .up_over_perc = 10,
        .down_over_perc = 10,
    };
    compo_page_move_init(f_select_list->ptm, func_cb.frm_main->page_body, &info);
    f_select_list->ptm->move_offset = 0;

#endif
}

static void func_compo_select_list_exit(void)
{
    func_cb.last = FUNC_COMPO_SELECT_LIST;

#if GUI_SCREEN_SIZE_240X296RGB_I351001_SUPPORT
    f_select_list_t * f_select_list =(f_select_list_t*) func_cb.f_cb;
    if(f_select_list->ptm)
    {
        func_free(f_select_list->ptm);
    }

    u8 index = 1;
    memset(&func_cb.tbl_sort[index], 0, sizeof(func_cb.tbl_sort)/sizeof(func_cb.tbl_sort[0]) - index);
    printf("exit add tbl_sort = [");
    for (u8 i = 0; i < ITEM_CNT; i++)
    {
        if (bsp_sys_get_ctlbit(list_data_sort[i]))
        {
            for (u8 j = 0; j < sizeof(SYS_CTL_ON_TO_FUNC_STA_TABLE) / 2; j++)
            {
                if (SYS_CTL_ON_TO_FUNC_STA_TABLE[2 * j] == list_data_sort[i])
                {
                    func_cb.tbl_sort[index ++] = SYS_CTL_ON_TO_FUNC_STA_TABLE[2 * j + 1];
                    printf("%d ", func_cb.tbl_sort[index-1]);
                    break;
                }
            }
        }
    }
    printf("]\n");

    printf("index = %d\n",index);
    if(index < UTE_CUI_SCREEN_TBL_SORT_CNT_DEFAULT)
    {
        func_cb.tbl_sort[index ++] = FUNC_COMPO_SELECT;
    }
    func_cb.sort_cnt = index;

    // func_cb.sort_cnt = index;
    if (sys_cb.refresh_language_flag == false && func_cb.sta != FUNC_CLOCK)
    {
        func_cb.flag_sort = true;
    }
    printf("%s->index[%d], sort[%d]\n", __func__, index, func_cb.flag_sort);

    // 保存排序
    uteModuleGuiCommonSavescreenTblSort(func_cb.tbl_sort, func_cb.sort_cnt);


    if (sys_cb.refresh_language_flag == false && func_cb.sta != FUNC_CLOCK)
    {
        func_cb.flag_sort = true;
    }

#endif

}

//组件选择功能
void func_compo_select_list(void)
{
    printf("%s\n", __func__);
    func_compo_select_list_enter();
    while (func_cb.sta == FUNC_COMPO_SELECT_LIST)
    {
        func_compo_select_list_process();
        func_compo_select_list_message(msg_dequeue());
    }
    func_compo_select_list_exit();
}

#endif

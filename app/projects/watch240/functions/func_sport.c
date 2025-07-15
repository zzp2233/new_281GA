#include "include.h"
#include "func.h"
#include "ute_all_sports_int_algorithms.h"
#include "ute_module_sport.h"
#include "ute_drv_battery_common.h"
#include "func_cover.h"
#include "ute_drv_motor.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#if UTE_MODULE_SCREENS_SPORT_SUPPORT

enum
{
    COMPO_ID_LISTBOX = 1,
    COMPO_ID_SHAPE_MORE,
    COMPO_ID_PIC_MORE,
    COMPO_ID_LISTBOX_MORE,
};

typedef struct f_sport_list_t_
{
    compo_listbox_t *listbox;
    u8 page;

} f_sport_list_t;

#if GUI_SCREEN_SIZE_240X284RGB_I330001_SUPPORT

#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I330001_SPORT_ICON_00_PAOBU_BIN,          },
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I330001_SPORT_ICON_01_QIXING_BIN,         },
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I330001_SPORT_ICON_03_TIAOSHEN_BIN,       },
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_SWIMMING,      UI_BUF_I330001_SPORT_ICON_04_YOUYONG_BIN,        },
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I330001_SPORT_ICON_05_YUMAOQIU_BIN,       },
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I330001_SPORT_ICON_06_PINGPANGQIU_BIN,    },
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I330001_SPORT_ICON_07_WANGQIU_BIN,        },
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I330001_SPORT_ICON_08_DENGSHAN_BIN,       },
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I330001_SPORT_ICON_02_JIANZOU_BIN,        },
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I330001_SPORT_ICON_09_LANQIU_BIN,         },
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I330001_SPORT_ICON_10_ZUQIU_BIN,          },
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I330001_SPORT_ICON_11_BANGQIU_BIN,        },
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I330001_SPORT_ICON_12_PAIQIU_BIN,         },
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I330001_SPORT_ICON_13_BANQIU_BIN,         },
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I330001_SPORT_ICON_14_GANLANQIU_BIN,      },
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I330001_SPORT_ICON_15_QUGUNQIU_BIN,       },
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I330001_SPORT_ICON_16_TIAOWU_BIN,         },
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I330001_SPORT_ICON_17_DONGGANDANCHE_BIN,  },
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I330001_SPORT_ICON_18_YUJIA_BIN,          },
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I330001_SPORT_ICON_19_YANGWOQIZUO_BIN,    },
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I330001_SPORT_ICON_20_SHINEIPAO_BIN,      },
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I330001_SPORT_ICON_21_TICAO_BIN,          },
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I330001_SPORT_ICON_22_HUACHUAN_BIN,       },
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I330001_SPORT_ICON_23_KAIHETIAO_BIN,      },
    [SPORT_TYPE_FREE_TRAINING]= {STR_SPORT_FREE_TRAINING, UI_BUF_I330001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,   },
    [SPORT_TYPE_MAX]          = {STR_MORE,                UI_BUF_I330001_SPORT_ICON_25_CAIDAN_BIN,         },
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {STR_SPORT_RUN,           UI_BUF_I330001_SPORT_ICON_00_PAOBU_BIN,             .vidx = SPORT_TYPE_RUNNING       },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_RIDE_BIKE,     UI_BUF_I330001_SPORT_ICON_01_QIXING_BIN,            .vidx = SPORT_TYPE_RIDE_BIKE     },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_JUMP_ROPE,     UI_BUF_I330001_SPORT_ICON_03_TIAOSHEN_BIN,          .vidx = SPORT_TYPE_JUMP_ROPE     },
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {STR_SPORT_SWIMMING,      UI_BUF_I330001_SPORT_ICON_04_YOUYONG_BIN,           .vidx = SPORT_TYPE_SWIMMING      },
#endif
    {STR_SPORT_BADMINTON,     UI_BUF_I330001_SPORT_ICON_05_YUMAOQIU_BIN,          .vidx = SPORT_TYPE_BADMINTON     },
    {STR_SPORT_TABLE_TENNIS,  UI_BUF_I330001_SPORT_ICON_06_PINGPANGQIU_BIN,       .vidx = SPORT_TYPE_TABLE_TENNIS  },
    {STR_SPORT_TENNIS,        UI_BUF_I330001_SPORT_ICON_07_WANGQIU_BIN,           .vidx = SPORT_TYPE_TENNIS        },
    {STR_SPORT_CLIMBING,      UI_BUF_I330001_SPORT_ICON_08_DENGSHAN_BIN,          .vidx = SPORT_TYPE_CLIMBING      },
    {STR_SPORT_WALKING,       UI_BUF_I330001_SPORT_ICON_02_JIANZOU_BIN,           .vidx = SPORT_TYPE_WALKING       },
    {STR_SPORT_BASKETBALL,    UI_BUF_I330001_SPORT_ICON_09_LANQIU_BIN,            .vidx = SPORT_TYPE_BASKETBALL    },
    {STR_SPORT_FOOTBALL,      UI_BUF_I330001_SPORT_ICON_10_ZUQIU_BIN,             .vidx = SPORT_TYPE_FOOTBALL      },
    {STR_SPORT_BASEBALL,      UI_BUF_I330001_SPORT_ICON_11_BANGQIU_BIN,           .vidx = SPORT_TYPE_BASEBALL      },
    {STR_SPORT_VOLLEYBALL,    UI_BUF_I330001_SPORT_ICON_12_PAIQIU_BIN,            .vidx = SPORT_TYPE_VOLLEYBALL    },
    {STR_SPORT_CRICKET,       UI_BUF_I330001_SPORT_ICON_13_BANQIU_BIN,            .vidx = SPORT_TYPE_CRICKET       },
    {STR_SPORT_RUGBY,         UI_BUF_I330001_SPORT_ICON_14_GANLANQIU_BIN,         .vidx = SPORT_TYPE_RUGBY         },
    {STR_SPORT_HOCKEY,        UI_BUF_I330001_SPORT_ICON_15_QUGUNQIU_BIN,          .vidx = SPORT_TYPE_HOCKEY        },
    {STR_SPORT_DANCE,         UI_BUF_I330001_SPORT_ICON_16_TIAOWU_BIN,            .vidx = SPORT_TYPE_DANCE         },
    {STR_SPORT_SPINNING,      UI_BUF_I330001_SPORT_ICON_17_DONGGANDANCHE_BIN,     .vidx = SPORT_TYPE_SPINNING      },
    {STR_SPORT_YOGA,          UI_BUF_I330001_SPORT_ICON_18_YUJIA_BIN,             .vidx = SPORT_TYPE_YOGA          },
    {STR_SPORT_SIT_UP,        UI_BUF_I330001_SPORT_ICON_19_YANGWOQIZUO_BIN,       .vidx = SPORT_TYPE_SIT_UP        },
    {STR_SPORT_TREADMILL,     UI_BUF_I330001_SPORT_ICON_20_SHINEIPAO_BIN,         .vidx = SPORT_TYPE_TREADMILL     },
    {STR_SPORT_GYMNASTICS,    UI_BUF_I330001_SPORT_ICON_21_TICAO_BIN,             .vidx = SPORT_TYPE_GYMNASTICS    },
    {STR_SPORT_BOATING,       UI_BUF_I330001_SPORT_ICON_22_HUACHUAN_BIN,          .vidx = SPORT_TYPE_BOATING       },
    {STR_SPORT_JUMPING_JACK,  UI_BUF_I330001_SPORT_ICON_23_KAIHETIAO_BIN,         .vidx = SPORT_TYPE_JUMPING_JACK  },
    {STR_SPORT_FREE_TRAINING, UI_BUF_I330001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,      .vidx = SPORT_TYPE_FREE_TRAINING },
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    compo_form_set_title_txt_color(frm, make_color(169,255,0));

    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_CUM_SPORT_LIST);

#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif

    compo_listbox_set_bgimg(listbox, UI_BUF_I330001_SPORT_CARD_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 0);
    compo_listbox_update(listbox);

    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}

#elif GUI_SCREEN_SIZE_360X360RGB_I332001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I332001_SPORT_ICON_00_PAOBU_BIN,          },
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I332001_SPORT_ICON_01_QIXING_BIN,         },
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I332001_SPORT_ICON_03_TIAOSHEN_BIN,       },
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_SWIMMING,      UI_BUF_I332001_SPORT_ICON_04_YOUYONG_BIN,        },
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I332001_SPORT_ICON_05_YUMAOQIU_BIN,       },
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I332001_SPORT_ICON_06_PINGPANGQIU_BIN,    },
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I332001_SPORT_ICON_07_WANGQIU_BIN,        },
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I332001_SPORT_ICON_08_DENGSHAN_BIN,       },
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I332001_SPORT_ICON_02_JIANZOU_BIN,        },
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I332001_SPORT_ICON_09_LANQIU_BIN,         },
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I332001_SPORT_ICON_10_ZUQIU_BIN,          },
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I332001_SPORT_ICON_11_BANGQIU_BIN,        },
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I332001_SPORT_ICON_12_PAIQIU_BIN,         },
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I332001_SPORT_ICON_13_BANQIU_BIN,         },
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I332001_SPORT_ICON_14_GANLANQIU_BIN,      },
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I332001_SPORT_ICON_15_QUGUNQIU_BIN,       },
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I332001_SPORT_ICON_16_TIAOWU_BIN,         },
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I332001_SPORT_ICON_17_DONGGANDANCHE_BIN,  },
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I332001_SPORT_ICON_18_YUJIA_BIN,          },
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I332001_SPORT_ICON_19_YANGWOQIZUO_BIN,    },
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I332001_SPORT_ICON_20_SHINEIPAO_BIN,      },
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I332001_SPORT_ICON_21_TICAO_BIN,          },
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I332001_SPORT_ICON_22_HUACHUAN_BIN,       },
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I332001_SPORT_ICON_23_KAIHETIAO_BIN,      },
    [SPORT_TYPE_FREE_TRAINING]= {STR_SPORT_FREE_TRAINING, UI_BUF_I332001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,   },
    [SPORT_TYPE_MAX]          = {STR_MORE,                UI_BUF_I332001_SPORT_ICON_25_CAIDAN_BIN,         },
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {STR_SPORT_RUN,           UI_BUF_I332001_SPORT_ICON_00_PAOBU_BIN,             .vidx = SPORT_TYPE_RUNNING       },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_RIDE_BIKE,     UI_BUF_I332001_SPORT_ICON_01_QIXING_BIN,            .vidx = SPORT_TYPE_RIDE_BIKE     },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_JUMP_ROPE,     UI_BUF_I332001_SPORT_ICON_03_TIAOSHEN_BIN,          .vidx = SPORT_TYPE_JUMP_ROPE     },
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {STR_SPORT_SWIMMING,      UI_BUF_I332001_SPORT_ICON_04_YOUYONG_BIN,           .vidx = SPORT_TYPE_SWIMMING      },
#endif
    {STR_SPORT_BADMINTON,     UI_BUF_I332001_SPORT_ICON_05_YUMAOQIU_BIN,          .vidx = SPORT_TYPE_BADMINTON     },
    {STR_SPORT_TABLE_TENNIS,  UI_BUF_I332001_SPORT_ICON_06_PINGPANGQIU_BIN,       .vidx = SPORT_TYPE_TABLE_TENNIS  },
    {STR_SPORT_TENNIS,        UI_BUF_I332001_SPORT_ICON_07_WANGQIU_BIN,           .vidx = SPORT_TYPE_TENNIS        },
    {STR_SPORT_CLIMBING,      UI_BUF_I332001_SPORT_ICON_08_DENGSHAN_BIN,          .vidx = SPORT_TYPE_CLIMBING      },
    {STR_SPORT_WALKING,       UI_BUF_I332001_SPORT_ICON_02_JIANZOU_BIN,           .vidx = SPORT_TYPE_WALKING       },
    {STR_SPORT_BASKETBALL,    UI_BUF_I332001_SPORT_ICON_09_LANQIU_BIN,            .vidx = SPORT_TYPE_BASKETBALL    },
    {STR_SPORT_FOOTBALL,      UI_BUF_I332001_SPORT_ICON_10_ZUQIU_BIN,             .vidx = SPORT_TYPE_FOOTBALL      },
    {STR_SPORT_BASEBALL,      UI_BUF_I332001_SPORT_ICON_11_BANGQIU_BIN,           .vidx = SPORT_TYPE_BASEBALL      },
    {STR_SPORT_VOLLEYBALL,    UI_BUF_I332001_SPORT_ICON_12_PAIQIU_BIN,            .vidx = SPORT_TYPE_VOLLEYBALL    },
    {STR_SPORT_CRICKET,       UI_BUF_I332001_SPORT_ICON_13_BANQIU_BIN,            .vidx = SPORT_TYPE_CRICKET       },
    {STR_SPORT_RUGBY,         UI_BUF_I332001_SPORT_ICON_14_GANLANQIU_BIN,         .vidx = SPORT_TYPE_RUGBY         },
    {STR_SPORT_HOCKEY,        UI_BUF_I332001_SPORT_ICON_15_QUGUNQIU_BIN,          .vidx = SPORT_TYPE_HOCKEY        },
    {STR_SPORT_DANCE,         UI_BUF_I332001_SPORT_ICON_16_TIAOWU_BIN,            .vidx = SPORT_TYPE_DANCE         },
    {STR_SPORT_SPINNING,      UI_BUF_I332001_SPORT_ICON_17_DONGGANDANCHE_BIN,     .vidx = SPORT_TYPE_SPINNING      },
    {STR_SPORT_YOGA,          UI_BUF_I332001_SPORT_ICON_18_YUJIA_BIN,             .vidx = SPORT_TYPE_YOGA          },
    {STR_SPORT_SIT_UP,        UI_BUF_I332001_SPORT_ICON_19_YANGWOQIZUO_BIN,       .vidx = SPORT_TYPE_SIT_UP        },
    {STR_SPORT_TREADMILL,     UI_BUF_I332001_SPORT_ICON_20_SHINEIPAO_BIN,         .vidx = SPORT_TYPE_TREADMILL     },
    {STR_SPORT_GYMNASTICS,    UI_BUF_I332001_SPORT_ICON_21_TICAO_BIN,             .vidx = SPORT_TYPE_GYMNASTICS    },
    {STR_SPORT_BOATING,       UI_BUF_I332001_SPORT_ICON_22_HUACHUAN_BIN,          .vidx = SPORT_TYPE_BOATING       },
    {STR_SPORT_JUMPING_JACK,  UI_BUF_I332001_SPORT_ICON_23_KAIHETIAO_BIN,         .vidx = SPORT_TYPE_JUMPING_JACK  },
    {STR_SPORT_FREE_TRAINING, UI_BUF_I332001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,      .vidx = SPORT_TYPE_FREE_TRAINING },
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    compo_form_set_title_txt_color(frm, make_color(169,255,0));

    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_CUM_SPORT_LIST);

#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif

    compo_listbox_set_bgimg(listbox, UI_BUF_I332001_SPORT_CARD_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 0);
    compo_listbox_update(listbox);

    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}
#elif GUI_SCREEN_SIZE_240X284RGB_I335001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_001_OUTDOOR_RUNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_002_OUTDOOR_CYCLE_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_003_JUMP_ROPE_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_004_SWIM_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_005_BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_006_TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_007_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_008_CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_009_OUTDOORRUN_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_010_BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_011_FOOTBALL_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_012_BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_013_VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_014_CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_015_RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_016_HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_017_DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_018_INDOOR_CYCLE_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_019_YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_020_SITUP_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_021_TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_022_GYMNASTIC_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_023_BOATING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_024_JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,            .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_001_OUTDOOR_RUNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_002_OUTDOOR_CYCLE_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,       .str_idx = STR_SPORT_JUMP_ROPE,     .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_003_JUMP_ROPE_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,        .str_idx = STR_SPORT_SWIMMING,     .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_004_SWIM_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON,       .str_idx = STR_SPORT_BADMINTON,     .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_005_BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,    .str_idx = STR_SPORT_TABLE_TENNIS,  .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_006_TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS,          .str_idx = STR_SPORT_TENNIS,        .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_007_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_008_CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_009_OUTDOORRUN_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,      .str_idx = STR_SPORT_BASKETBALL,    .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_010_BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL,        .str_idx = STR_SPORT_FOOTBALL,      .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_011_FOOTBALL_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL,        .str_idx = STR_SPORT_BASEBALL,      .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_012_BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL,      .str_idx = STR_SPORT_VOLLEYBALL,    .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_013_VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET,         .str_idx = STR_SPORT_CRICKET,       .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_014_CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY,           .str_idx = STR_SPORT_RUGBY,         .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_015_RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY,          .str_idx = STR_SPORT_HOCKEY,        .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_016_HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE,           .str_idx = STR_SPORT_DANCE,         .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_017_DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING,        .str_idx = STR_SPORT_SPINNING,      .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_018_INDOOR_CYCLE_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,            .str_idx = STR_SPORT_YOGA,          .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_019_YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP,          .str_idx = STR_SPORT_SIT_UP,        .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_020_SITUP_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_021_TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS,      .str_idx = STR_SPORT_GYMNASTICS,    .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_022_GYMNASTIC_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING,         .str_idx = STR_SPORT_BOATING,       .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_023_BOATING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,    .str_idx = STR_SPORT_JUMPING_JACK,  .res_addr = UI_BUF_I335001_3_EXERCISE_1_LIST_ICON_SPORT_42X42_X24_Y63_X24_Y139_X24_Y215_024_JUMPING_JACK_BIN},
#endif
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_TITLE_NORMAL);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif

    compo_listbox_set_bgimg(listbox, UI_BUF_I335001_3_EXERCISE_1_LIST_BG_ICON_224X68_X8_Y50_Y126_Y202_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus(listbox, 102);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}

#elif GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
static void func_get_sport_list(compo_listbox_item_t *sportList,u8 index);
enum
{
    SPORT_MAIN_PAGE,
    SPORT_MORE_PAGE,
};
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

#define SPORT_LIST_CNT  ((int)(sizeof(tbl_sport_list) / sizeof(tbl_sport_list[0])))
static const compo_listbox_item_t tbl_sport_list[]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,            .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_OUTDOOR_WALK_SUPPORT
    {.vidx = SPORT_TYPE_OUTDOOR_WALK,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_026OUTDOOR_WALKING_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_TRAIL_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_TRAIL_RUNNING,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_036CROSS_COUNTRY_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_FREE_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_FREE_TRAINING,        .str_idx = STR_SPORT_FREE_TRAINING,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_025FREE_TRAINING_BIN},
#endif
};

#define SPORT_MORE_LIST_CNT  ((int)(sizeof(tbl_sport_more_list) / sizeof(tbl_sport_more_list[0])))
static const compo_listbox_item_t tbl_sport_more_list[]=
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING, .str_idx = STR_SPORT_RUN,},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE, .str_idx = STR_SPORT_RIDE_BIKE, },
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,  .str_idx = STR_SPORT_JUMP_ROPE,},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,.str_idx = STR_SPORT_SWIMMING,   },
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON, .str_idx = STR_SPORT_BADMINTON,},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,.str_idx = STR_SPORT_TABLE_TENNIS,},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS, .str_idx = STR_SPORT_TENNIS,},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING, },
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING, },
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL, },
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL, },
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL, },
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET, },
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY, },
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY, },
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE, },
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING, },
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP, },
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL, },
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS, },
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING, },
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,},
#endif
#if UTE_MODULE_SPORT_FREE_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_FREE_TRAINING,},
#endif
#if UTE_MODULE_SPORT_INDOOR_WALK_SUPPORT
    {.vidx = SPORT_TYPE_INDOOR_WALK,},
#endif
#if UTE_MODULE_SPORT_INDOOR_RUN_SUPPORT
    {.vidx = SPORT_TYPE_INDOOR_RUN,},
#endif
#if UTE_MODULE_SPORT_STRENGTH_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_STRENGTH_TRAINING,},
#endif
#if UTE_MODULE_SPORT_STEP_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_STEP_TRAINING,},
#endif
#if UTE_MODULE_SPORT_HORSE_RIDING_SUPPORT
    {.vidx = SPORT_TYPE_HORSE_RIDING,},
#endif
#if UTE_MODULE_SPORT_ELLIPTICAL_TRAINER_SUPPORT
    {.vidx = SPORT_TYPE_ELLIPTICAL_TRAINER,},
#endif
#if UTE_MODULE_SPORT_TAI_CHI_SUPPORT
    {.vidx = SPORT_TYPE_TAI_CHI,},
#endif
#if UTE_MODULE_SPORT_SHUTTLECOCK_SUPPORT
    {.vidx = SPORT_TYPE_SHUTTLECOCK,},
#endif
#if UTE_MODULE_SPORT_BOXING_SUPPORT
    {.vidx = SPORT_TYPE_BOXING,},
#endif
#if UTE_MODULE_SPORT_OUTDOOR_WALK_SUPPORT
    {.vidx = SPORT_TYPE_OUTDOOR_WALK,},
#endif
#if UTE_MODULE_SPORT_TRAIL_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_TRAIL_RUNNING,},
#endif
#if UTE_MODULE_SPORT_SKIING_SUPPORT
    {.vidx = SPORT_TYPE_SKIING,},
#endif
#if UTE_MODULE_SPORT_ICE_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_ICE_HOCKEY,},
#endif
#if UTE_MODULE_SPORT_TAEKWONDO_SUPPORT
    {.vidx = SPORT_TYPE_TAEKWONDO,},
#endif
#if UTE_MODULE_SPORT_VO2MAX_TEST_SUPPORT
    {.vidx = SPORT_TYPE_VO2MAX_TEST,},
#endif
#if UTE_MODULE_SPORT_ROWING_MACHING_SUPPORT
    {.vidx = SPORT_TYPE_ROWING_MACHING,},
#endif
#if UTE_MODULE_SPORT_AIR_WALKER_SUPPORT
    {.vidx = SPORT_TYPE_AIR_WALKER,},
#endif
#if UTE_MODULE_SPORT_HIKING_SUPPORT
    {.vidx = SPORT_TYPE_HIKING, },
#endif
#if UTE_MODULE_SPORT_ATHLETICS_SUPPORT
    {.vidx = SPORT_TYPE_ATHLETICS,},
#endif
#if UTE_MODULE_SPORT_WAIST_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_WAIST_TRAINING,},
#endif
#if UTE_MODULE_SPORT_KARATE_SUPPORT
    {.vidx = SPORT_TYPE_KARATE,},
#endif
#if UTE_MODULE_SPORT_COOLDOWN_SUPPORT
    {.vidx = SPORT_TYPE_COOLDOWN,},
#endif
#if UTE_MODULE_SPORT_CROSS_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_CROSS_TRAINING,},
#endif
#if UTE_MODULE_SPORT_PILATES_SUPPORT
    {.vidx = SPORT_TYPE_PILATES,},
#endif
#if UTE_MODULE_SPORT_CROSS_FIT_SUPPORT
    {.vidx = SPORT_TYPE_CROSS_FIT,},
#endif
#if UTE_MODULE_SPORT_FUNCTIONAL_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_FUNCTIONAL_TRAINING,},
#endif
#if UTE_MODULE_SPORT_PHYSICAL_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_PHYSICAL_TRAINING,},
#endif
#if UTE_MODULE_SPORT_ARCHERY_SUPPORT
    {.vidx = SPORT_TYPE_ARCHERY,},
#endif
#if UTE_MODULE_SPORT_FLEXIBILITY_SUPPORT
    {.vidx = SPORT_TYPE_FLEXIBILITY,},
#endif
#if UTE_MODULE_SPORT_MIXED_CARDIO_SUPPORT
    {.vidx = SPORT_TYPE_MIXED_CARDIO,},
#endif
#if UTE_MODULE_SPORT_LATIN_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_LATIN_DANCE,},
#endif
#if UTE_MODULE_SPORT_STREET_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_STREET_DANCE,},
#endif
#if UTE_MODULE_SPORT_KICKBOXING_SUPPORT
    {.vidx = SPORT_TYPE_KICKBOXING,},
#endif
#if UTE_MODULE_SPORT_BARRE_SUPPORT
    {.vidx = SPORT_TYPE_BARRE,},
#endif
#if UTE_MODULE_SPORT_AUSTRALIAN_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_AUSTRALIAN_FOOTBALL,                    },
#endif
#if UTE_MODULE_SPORT_MARTIAL_ARTS_SUPPORT
    {.vidx = SPORT_TYPE_MARTIAL_ARTS, },
#endif
#if UTE_MODULE_SPORT_STAIRS_SUPPORT
    {.vidx = SPORT_TYPE_STAIRS,  },
#endif
#if UTE_MODULE_SPORT_HANDBALL_SUPPORT
    {.vidx = SPORT_TYPE_HANDBALL,  },
#endif
#if UTE_MODULE_SPORT_BOWLING_SUPPORT
    {.vidx = SPORT_TYPE_BOWLING,  },
#endif
#if UTE_MODULE_SPORT_RACQUETBALL_SUPPORT
    {.vidx = SPORT_TYPE_RACQUETBALL,  },
#endif
#if UTE_MODULE_SPORT_CURLING_SUPPORT
    {.vidx = SPORT_TYPE_CURLING,  },
#endif
#if UTE_MODULE_SPORT_HUNTING_SUPPORT
    {.vidx = SPORT_TYPE_HUNTING,  },
#endif
#if UTE_MODULE_SPORT_SNOWBOARDING_SUPPORT
    {.vidx = SPORT_TYPE_SNOWBOARDING,  },
#endif
#if UTE_MODULE_SPORT_PLAY_SUPPORT
    {.vidx = SPORT_TYPE_PLAY, },
#endif
#if UTE_MODULE_SPORT_AMERICAN_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_AMERICAN_FOOTBALL,  },
#endif
#if UTE_MODULE_SPORT_HAND_CYCLING_SUPPORT
    {.vidx = SPORT_TYPE_HAND_CYCLING,  },
#endif
#if UTE_MODULE_SPORT_FISHING_SUPPORT
    {.vidx = SPORT_TYPE_FISHING,  },
#endif
#if UTE_MODULE_SPORT_DISC_SPORTS_SUPPORT
    {.vidx = SPORT_TYPE_DISC_SPORTS,  },
#endif
#if UTE_MODULE_SPORT_RUGGER_SUPPORT
    {.vidx = SPORT_TYPE_RUGGER,  },
#endif
#if UTE_MODULE_SPORT_GOLF_SUPPORT
    {.vidx = SPORT_TYPE_GOLF, },
#endif
#if UTE_MODULE_SPORT_FOLK_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_FOLK_DANCE, },
#endif
#if UTE_MODULE_SPORT_DOWNHILL_SKIING_SUPPORT
    {.vidx = SPORT_TYPE_DOWNHILL_SKIING, },
#endif
#if UTE_MODULE_SPORT_SNOW_SPORTS_SUPPORT
    {.vidx = SPORT_TYPE_SNOW_SPORTS,  },
#endif
#if UTE_MODULE_SPORT_MIND_BODY_SUPPORT
    {.vidx = SPORT_TYPE_MIND_BODY,  },
#endif
#if UTE_MODULE_SPORT_CORE_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_CORE_TRAINING, },
#endif
#if UTE_MODULE_SPORT_SKATING_SUPPORT
    {.vidx = SPORT_TYPE_SKATING,  },
#endif
#if UTE_MODULE_SPORT_FITNESS_GAMING_SUPPORT
    {.vidx = SPORT_TYPE_FITNESS_GAMING,  },
#endif
#if UTE_MODULE_SPORT_AEROBICS_SUPPORT
    {.vidx = SPORT_TYPE_AEROBICS,  },
#endif
#if UTE_MODULE_SPORT_GROUP_TRAINING_SUPPORT
    {.vidx = SPORT_TYPE_GROUP_TRAINING,  },
#endif
#if UTE_MODULE_SPORT_KENDO_SUPPORT
    {.vidx = SPORT_TYPE_KENDO,  },
#endif
#if UTE_MODULE_SPORT_LACROSSE_SUPPORT
    {.vidx = SPORT_TYPE_LACROSSE, },
#endif
#if UTE_MODULE_SPORT_ROLLING_SUPPORT
    {.vidx = SPORT_TYPE_ROLLING,  },
#endif
#if UTE_MODULE_SPORT_WRESTLING_SUPPORT
    {.vidx = SPORT_TYPE_WRESTLING,  },
#endif
#if UTE_MODULE_SPORT_FENCING_SUPPORT
    {.vidx = SPORT_TYPE_FENCING,  },
#endif
#if UTE_MODULE_SPORT_SOFTBALL_SUPPORT
    {.vidx = SPORT_TYPE_SOFTBALL,  },
#endif
#if UTE_MODULE_SPORT_SINGLE_BAR_SUPPORT
    {.vidx = SPORT_TYPE_SINGLE_BAR,  },
#endif
#if UTE_MODULE_SPORT_PARALLEL_BARS_SUPPORT
    {.vidx = SPORT_TYPE_PARALLEL_BARS, },
#endif
#if UTE_MODULE_SPORT_ROLLER_SKATING_SUPPORT
    {.vidx = SPORT_TYPE_ROLLER_SKATING,  },
#endif
#if UTE_MODULE_SPORT_HULA_HOOP_SUPPORT
    {.vidx = SPORT_TYPE_HULA_HOOP,  },
#endif
#if UTE_MODULE_SPORT_DARTS_SUPPORT
    {.vidx = SPORT_TYPE_DARTS,  },
#endif
#if UTE_MODULE_SPORT_PICKLEBALL_SUPPORT
    {.vidx = SPORT_TYPE_PICKLEBALL, },
#endif
#if UTE_MODULE_SPORT_HIIT_SUPPORT
    {.vidx = SPORT_TYPE_HIIT,  },
#endif
#if UTE_MODULE_SPORT_SHOOTING_SUPPORT
    {.vidx = SPORT_TYPE_SHOOTING,  },
#endif
#if UTE_MODULE_SPORT_JUDO_SUPPORT
    {.vidx = SPORT_TYPE_JUDO,  },
#endif
#if UTE_MODULE_SPORT_TRAMPOLINE_SUPPORT
    {.vidx = SPORT_TYPE_TRAMPOLINE,  },
#endif
#if UTE_MODULE_SPORT_SKATEBOARDING_SUPPORT
    {.vidx = SPORT_TYPE_SKATEBOARDING,  },
#endif
#if UTE_MODULE_SPORT_HOVERBOARD_SUPPORT
    {.vidx = SPORT_TYPE_HOVERBOARD,  },
#endif
#if UTE_MODULE_SPORT_BLADING_SUPPORT
    {.vidx = SPORT_TYPE_BLADING,  },
#endif
#if UTE_MODULE_SPORT_PARKOUR_SUPPORT
    {.vidx = SPORT_TYPE_PARKOUR,  },
#endif
#if UTE_MODULE_SPORT_DIVING_SUPPORT
    {.vidx = SPORT_TYPE_DIVING,  },
#endif
#if UTE_MODULE_SPORT_SURFING_SUPPORT
    {.vidx = SPORT_TYPE_SURFING,  },
#endif
#if UTE_MODULE_SPORT_SNORKELING_SUPPORT
    {.vidx = SPORT_TYPE_SNORKELING, },
#endif
#if UTE_MODULE_SPORT_PULL_UP_SUPPORT
    {.vidx = SPORT_TYPE_PULL_UP,  },
#endif
#if UTE_MODULE_SPORT_PUSH_UP_SUPPORT
    {.vidx = SPORT_TYPE_PUSH_UP,  },
#endif
#if UTE_MODULE_SPORT_PLANKING_SUPPORT
    {.vidx = SPORT_TYPE_PLANKING,  },
#endif
#if UTE_MODULE_SPORT_ROCK_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_ROCK_CLIMBING,  },
#endif
#if UTE_MODULE_SPORT_HIGHTJUMP_SUPPORT
    {.vidx = SPORT_TYPE_HIGHTJUMP,  },
#endif
#if UTE_MODULE_SPORT_BUNGEE_JUMPING_SUPPORT
    {.vidx = SPORT_TYPE_BUNGEE_JUMPING, },
#endif
#if UTE_MODULE_SPORT_LONGJUMP_SUPPORT
    {.vidx = SPORT_TYPE_LONGJUMP,   },
#endif
#if UTE_MODULE_SPORT_MARATHON_SUPPORT
    {.vidx = SPORT_TYPE_MARATHON,  },
#endif
};
#define SPORT_MORE_MAX 12
static u8 sport_more_num = 0;
static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];
static compo_listbox_item_t tbl_sport_main_sort[SPORT_LIST_CNT];
static compo_listbox_item_t tbl_sport_more_sort[SPORT_MORE_MAX];
static void get_sport_taget_text(compo_listbox_item_t *list)
{
    for(u8 i; i <SPORT_LIST_CNT; i++)
    {
        if(1)
        {
            list[i].str_idx1 = STR_GOAL_ACHIEVE;
        }
    }
}
static compo_form_t* __this = NULL;
//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_SPORT_LIST_BY_CHUANYIN);
    get_sport_taget_text(tbl_sport_main_sort);
    compo_listbox_set(listbox, tbl_sport_main_sort, SPORT_LIST_CNT);

    compo_listbox_set_bgimg_by_shape(listbox,GUI_SCREEN_CENTER_X,212 / 2, 344, 212,25,0XFF,\
                                     make_color(0x25,0x25,0x25));
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 0);

    compo_listbox_update(listbox);
    int move_y = compo_listbox_gety_byidx(listbox, 1);

    compo_shape_t * shape = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
    ute_compo_shape_set(shape,GUI_SCREEN_CENTER_X,move_y,310,84,25,0xff,make_color(0x25,0x25,0x25));
    ute_compo_setid_for_btn(shape,COMPO_ID_SHAPE_MORE);

    compo_picturebox_t * pic = compo_picturebox_create(frm,UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_ICON_MORE_BIN);
    compo_setid(pic,COMPO_ID_PIC_MORE);
    if(compo_listbox_gety_byidx(listbox,SPORT_LIST_CNT - 1) > GUI_SCREEN_HEIGHT)
    {
        compo_picturebox_set_visible(pic,false);
        compo_shape_set_visible(shape,false);

    }
    __this = frm;
    return frm;
}

extern ute_module_sport_data_t uteModuleSprotData;

compo_form_t *func_sport_more_form_create(void)
{
    compo_form_t *frm = compo_form_create(true);
    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);

    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_TITLE_NORMAL);
    compo_listbox_set(listbox, tbl_sport_more_sort,sport_more_num);
    compo_listbox_set_bgimg(listbox, UI_BUF_I341001_20_ALARM_CLOCK_LINE_BIN);
    compo_listbox_set_item_height(listbox,107);
    compo_listbox_set_focus_byidx(listbox, 1);
    compo_setid(listbox, COMPO_ID_LISTBOX_MORE);
    compo_listbox_update(listbox);
    __this = frm;
    return frm;

}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    int id = compo_get_button_id();
    switch (id)
    {
        case COMPO_ID_SHAPE_MORE:
            func_free(listbox->mcb);
            compo_form_destroy(func_cb.frm_main);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
            func_sport_list_reorder(tbl_sport_list_sort);
#endif
            func_get_sport_list(tbl_sport_list_sort,1);
            func_cb.frm_main = func_sport_more_form_create();
            f_sport->listbox = compo_getobj_byid(COMPO_ID_LISTBOX_MORE);
            f_sport->page = SPORT_MORE_PAGE;
            compo_listbox_move_init(listbox);
            compo_listbox_move_init_modify(listbox, 80, compo_listbox_gety_byidx(listbox, SPORT_LIST_CNT-1) + 100);
            break;

        default:
            break;
    }

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= SPORT_LIST_CNT)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;

}

#elif GUI_SCREEN_SIZE_368X448RGB_I341001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,            .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,       .str_idx = STR_SPORT_JUMP_ROPE,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,        .str_idx = STR_SPORT_SWIMMING,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON,       .str_idx = STR_SPORT_BADMINTON,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,    .str_idx = STR_SPORT_TABLE_TENNIS,  .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS,          .str_idx = STR_SPORT_TENNIS,        .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,      .str_idx = STR_SPORT_BASKETBALL,    .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL,        .str_idx = STR_SPORT_FOOTBALL,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL,        .str_idx = STR_SPORT_BASEBALL,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL,      .str_idx = STR_SPORT_VOLLEYBALL,    .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET,         .str_idx = STR_SPORT_CRICKET,       .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY,           .str_idx = STR_SPORT_RUGBY,         .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY,          .str_idx = STR_SPORT_HOCKEY,        .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE,           .str_idx = STR_SPORT_DANCE,         .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING,        .str_idx = STR_SPORT_SPINNING,      .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,            .str_idx = STR_SPORT_YOGA,          .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP,          .str_idx = STR_SPORT_SIT_UP,        .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS,      .str_idx = STR_SPORT_GYMNASTICS,    .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING,         .str_idx = STR_SPORT_BOATING,       .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,    .str_idx = STR_SPORT_JUMPING_JACK,  .res_addr = UI_BUF_I341001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_TITLE_NORMAL);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif
    compo_listbox_set_bgimg(listbox, UI_BUF_I341001_19_BREATHING_TRAINING_BG_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 1);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}

#elif GUI_SCREEN_SIZE_320X380RGB_I343001_SUPPORT

#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,            .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,       .str_idx = STR_SPORT_JUMP_ROPE,     .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,        .str_idx = STR_SPORT_SWIMMING,     .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON,       .str_idx = STR_SPORT_BADMINTON,     .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,    .str_idx = STR_SPORT_TABLE_TENNIS,  .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS,          .str_idx = STR_SPORT_TENNIS,        .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,      .str_idx = STR_SPORT_BASKETBALL,    .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL,        .str_idx = STR_SPORT_FOOTBALL,      .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL,        .str_idx = STR_SPORT_BASEBALL,      .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL,      .str_idx = STR_SPORT_VOLLEYBALL,    .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET,         .str_idx = STR_SPORT_CRICKET,       .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY,           .str_idx = STR_SPORT_RUGBY,         .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY,          .str_idx = STR_SPORT_HOCKEY,        .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE,           .str_idx = STR_SPORT_DANCE,         .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING,        .str_idx = STR_SPORT_SPINNING,      .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,            .str_idx = STR_SPORT_YOGA,          .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP,          .str_idx = STR_SPORT_SIT_UP,        .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS,      .str_idx = STR_SPORT_GYMNASTICS,    .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING,         .str_idx = STR_SPORT_BOATING,       .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,    .str_idx = STR_SPORT_JUMPING_JACK,  .res_addr = UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_TITLE_NORMAL);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif
    compo_listbox_set_bgimg(listbox, UI_BUF_I343001_3_EXERCISE_1_LIST_ICON_ICON_BG_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 1);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}


#elif GUI_SCREEN_SIZE_360X360RGB_I338001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,           .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,       .str_idx = STR_SPORT_JUMP_ROPE,     .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,        .str_idx = STR_SPORT_SWIMMING,      .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON,       .str_idx = STR_SPORT_BADMINTON,     .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,    .str_idx = STR_SPORT_TABLE_TENNIS,  .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS,          .str_idx = STR_SPORT_TENNIS,        .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,      .str_idx = STR_SPORT_BASKETBALL,    .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL,        .str_idx = STR_SPORT_FOOTBALL,      .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL,        .str_idx = STR_SPORT_BASEBALL,      .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL,      .str_idx = STR_SPORT_VOLLEYBALL,    .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET,         .str_idx = STR_SPORT_CRICKET,       .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY,           .str_idx = STR_SPORT_RUGBY,         .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY,          .str_idx = STR_SPORT_HOCKEY,        .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE,           .str_idx = STR_SPORT_DANCE,         .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING,        .str_idx = STR_SPORT_SPINNING,      .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,            .str_idx = STR_SPORT_YOGA,          .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP,          .str_idx = STR_SPORT_SIT_UP,        .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS,      .str_idx = STR_SPORT_GYMNASTICS,    .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING,         .str_idx = STR_SPORT_BOATING,       .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,    .str_idx = STR_SPORT_JUMPING_JACK,  .res_addr = UI_BUF_I338001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_MENU_CIRCLE);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif
    compo_listbox_set_bgimg(listbox, UI_BUF_I338001_11_CALL_BG_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 1);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}

#elif GUI_SCREEN_SIZE_360X360RGB_I340001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I340001_SPORT_ICON_00_PAOBU_BIN,          },
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I340001_SPORT_ICON_01_QIXING_BIN,         },
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I340001_SPORT_ICON_03_TIAOSHEN_BIN,       },
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_SWIMMING,      UI_BUF_I340001_SPORT_ICON_04_YOUYONG_BIN,        },
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I340001_SPORT_ICON_05_YUMAOQIU_BIN,       },
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I340001_SPORT_ICON_06_PINGPANGQIU_BIN,    },
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I340001_SPORT_ICON_07_WANGQIU_BIN,        },
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I340001_SPORT_ICON_08_DENGSHAN_BIN,       },
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I340001_SPORT_ICON_02_JIANZOU_BIN,        },
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I340001_SPORT_ICON_09_LANQIU_BIN,         },
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I340001_SPORT_ICON_10_ZUQIU_BIN,          },
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I340001_SPORT_ICON_11_BANGQIU_BIN,        },
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I340001_SPORT_ICON_12_PAIQIU_BIN,         },
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I340001_SPORT_ICON_13_BANQIU_BIN,         },
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I340001_SPORT_ICON_14_GANLANQIU_BIN,      },
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I340001_SPORT_ICON_15_QUGUNQIU_BIN,       },
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I340001_SPORT_ICON_16_TIAOWU_BIN,         },
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I340001_SPORT_ICON_17_DONGGANDANCHE_BIN,  },
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I340001_SPORT_ICON_18_YUJIA_BIN,          },
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I340001_SPORT_ICON_19_YANGWOQIZUO_BIN,    },
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I340001_SPORT_ICON_20_SHINEIPAO_BIN,      },
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I340001_SPORT_ICON_21_TICAO_BIN,          },
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I340001_SPORT_ICON_22_HUACHUAN_BIN,       },
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I340001_SPORT_ICON_23_KAIHETIAO_BIN,      },
    [SPORT_TYPE_FREE_TRAINING]= {STR_SPORT_FREE_TRAINING, UI_BUF_I340001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,   },
    [SPORT_TYPE_MAX]          = {STR_MORE,                UI_BUF_I340001_SPORT_ICON_25_CAIDAN_BIN,         },
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {STR_SPORT_RUN,           UI_BUF_I340001_SPORT_ICON_00_PAOBU_BIN,             .vidx = SPORT_TYPE_RUNNING       },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_RIDE_BIKE,     UI_BUF_I340001_SPORT_ICON_01_QIXING_BIN,            .vidx = SPORT_TYPE_RIDE_BIKE     },
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {STR_SPORT_JUMP_ROPE,     UI_BUF_I340001_SPORT_ICON_03_TIAOSHEN_BIN,          .vidx = SPORT_TYPE_JUMP_ROPE     },
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {STR_SPORT_SWIMMING,      UI_BUF_I340001_SPORT_ICON_04_YOUYONG_BIN,           .vidx = SPORT_TYPE_SWIMMING      },
#endif
    {STR_SPORT_BADMINTON,     UI_BUF_I340001_SPORT_ICON_05_YUMAOQIU_BIN,          .vidx = SPORT_TYPE_BADMINTON     },
    {STR_SPORT_TABLE_TENNIS,  UI_BUF_I340001_SPORT_ICON_06_PINGPANGQIU_BIN,       .vidx = SPORT_TYPE_TABLE_TENNIS  },
    {STR_SPORT_TENNIS,        UI_BUF_I340001_SPORT_ICON_07_WANGQIU_BIN,           .vidx = SPORT_TYPE_TENNIS        },
    {STR_SPORT_CLIMBING,      UI_BUF_I340001_SPORT_ICON_08_DENGSHAN_BIN,          .vidx = SPORT_TYPE_CLIMBING      },
    {STR_SPORT_WALKING,       UI_BUF_I340001_SPORT_ICON_02_JIANZOU_BIN,           .vidx = SPORT_TYPE_WALKING       },
    {STR_SPORT_BASKETBALL,    UI_BUF_I340001_SPORT_ICON_09_LANQIU_BIN,            .vidx = SPORT_TYPE_BASKETBALL    },
    {STR_SPORT_FOOTBALL,      UI_BUF_I340001_SPORT_ICON_10_ZUQIU_BIN,             .vidx = SPORT_TYPE_FOOTBALL      },
    {STR_SPORT_BASEBALL,      UI_BUF_I340001_SPORT_ICON_11_BANGQIU_BIN,           .vidx = SPORT_TYPE_BASEBALL      },
    {STR_SPORT_VOLLEYBALL,    UI_BUF_I340001_SPORT_ICON_12_PAIQIU_BIN,            .vidx = SPORT_TYPE_VOLLEYBALL    },
    {STR_SPORT_CRICKET,       UI_BUF_I340001_SPORT_ICON_13_BANQIU_BIN,            .vidx = SPORT_TYPE_CRICKET       },
    {STR_SPORT_RUGBY,         UI_BUF_I340001_SPORT_ICON_14_GANLANQIU_BIN,         .vidx = SPORT_TYPE_RUGBY         },
    {STR_SPORT_HOCKEY,        UI_BUF_I340001_SPORT_ICON_15_QUGUNQIU_BIN,          .vidx = SPORT_TYPE_HOCKEY        },
    {STR_SPORT_DANCE,         UI_BUF_I340001_SPORT_ICON_16_TIAOWU_BIN,            .vidx = SPORT_TYPE_DANCE         },
    {STR_SPORT_SPINNING,      UI_BUF_I340001_SPORT_ICON_17_DONGGANDANCHE_BIN,     .vidx = SPORT_TYPE_SPINNING      },
    {STR_SPORT_YOGA,          UI_BUF_I340001_SPORT_ICON_18_YUJIA_BIN,             .vidx = SPORT_TYPE_YOGA          },
    {STR_SPORT_SIT_UP,        UI_BUF_I340001_SPORT_ICON_19_YANGWOQIZUO_BIN,       .vidx = SPORT_TYPE_SIT_UP        },
    {STR_SPORT_TREADMILL,     UI_BUF_I340001_SPORT_ICON_20_SHINEIPAO_BIN,         .vidx = SPORT_TYPE_TREADMILL     },
    {STR_SPORT_GYMNASTICS,    UI_BUF_I340001_SPORT_ICON_21_TICAO_BIN,             .vidx = SPORT_TYPE_GYMNASTICS    },
    {STR_SPORT_BOATING,       UI_BUF_I340001_SPORT_ICON_22_HUACHUAN_BIN,          .vidx = SPORT_TYPE_BOATING       },
    {STR_SPORT_JUMPING_JACK,  UI_BUF_I340001_SPORT_ICON_23_KAIHETIAO_BIN,         .vidx = SPORT_TYPE_JUMPING_JACK  },
    {STR_SPORT_FREE_TRAINING, UI_BUF_I340001_SPORT_ICON_24_ZIYOUXUNLIAN_BIN,      .vidx = SPORT_TYPE_FREE_TRAINING },
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    //设置标题栏
    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
    compo_form_set_title(frm, i18n[STR_SPORTS]);
    compo_form_set_title_txt_color(frm, make_color(169,255,0));

    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_CUM_SPORT_LIST);

#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif

    compo_listbox_set_icon_area(listbox, gui_image_get_size(UI_BUF_I340001_SPORT_ICON_19_YANGWOQIZUO_BIN));
    compo_listbox_set_bgimg(listbox, UI_BUF_I340001_SPORT_CARD_BIN);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 0);
    //运动列表，当图标的高度大于背景的2/3时，在图标的顶部会有一部分显示不出来
    compo_listbox_set_item_icon_pos(listbox,120*2/3,120/2+2);
    compo_listbox_update(listbox);

    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}

#elif GUI_SCREEN_SIZE_240X240RGB_I342001_SUPPORT
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    [SPORT_TYPE_RUNNING]      = {STR_SPORT_RUN,           UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    [SPORT_TYPE_RIDE_BIKE]    = {STR_SPORT_RIDE_BIKE,     UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    [SPORT_TYPE_JUMP_ROPE]    = {STR_SPORT_JUMP_ROPE,     UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    [SPORT_TYPE_SWIMMING]     = {STR_SPORT_JUMP_ROPE,     UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    [SPORT_TYPE_BADMINTON]    = {STR_SPORT_BADMINTON,     UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    [SPORT_TYPE_TABLE_TENNIS] = {STR_SPORT_TABLE_TENNIS,  UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    [SPORT_TYPE_TENNIS]       = {STR_SPORT_TENNIS,        UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    [SPORT_TYPE_CLIMBING]     = {STR_SPORT_CLIMBING,      UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    [SPORT_TYPE_WALKING]      = {STR_SPORT_WALKING,       UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    [SPORT_TYPE_BASKETBALL]   = {STR_SPORT_BASKETBALL,    UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    [SPORT_TYPE_FOOTBALL]     = {STR_SPORT_FOOTBALL,      UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    [SPORT_TYPE_BASEBALL]     = {STR_SPORT_BASEBALL,      UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    [SPORT_TYPE_VOLLEYBALL]   = {STR_SPORT_VOLLEYBALL,    UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    [SPORT_TYPE_CRICKET]      = {STR_SPORT_CRICKET,       UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    [SPORT_TYPE_RUGBY]        = {STR_SPORT_RUGBY,         UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    [SPORT_TYPE_HOCKEY]       = {STR_SPORT_HOCKEY,        UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    [SPORT_TYPE_DANCE]        = {STR_SPORT_DANCE,         UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    [SPORT_TYPE_SPINNING]     = {STR_SPORT_SPINNING,      UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    [SPORT_TYPE_YOGA]         = {STR_SPORT_YOGA,          UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    [SPORT_TYPE_SIT_UP]       = {STR_SPORT_SIT_UP,        UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    [SPORT_TYPE_TREADMILL]    = {STR_SPORT_TREADMILL,     UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    [SPORT_TYPE_GYMNASTICS]   = {STR_SPORT_GYMNASTICS,    UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    [SPORT_TYPE_BOATING]      = {STR_SPORT_BOATING,       UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    [SPORT_TYPE_JUMPING_JACK] = {STR_SPORT_JUMPING_JACK,  UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};
enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM]  =
{
#if UTE_MODULE_SPORT_RUNNING_SUPPORT
    {.vidx = SPORT_TYPE_RUNNING,         .str_idx = STR_SPORT_RUN,            .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_001OUTDOOR_RUNNING_BIN},
#endif
#if UTE_MODULE_SPORT_BIKE_SUPPORT
    {.vidx = SPORT_TYPE_RIDE_BIKE,       .str_idx = STR_SPORT_RIDE_BIKE,     .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_002OUTDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMP_ROPE_SUPPORT
    {.vidx = SPORT_TYPE_JUMP_ROPE,       .str_idx = STR_SPORT_JUMP_ROPE,     .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_003SKIPPING_BIN},
#endif
#if UTE_MODULE_SPORT_SWIMMING_SUPPORT
    {.vidx = SPORT_TYPE_SWIMMING,        .str_idx = STR_SPORT_SWIMMING,     .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_004SWIMMING_BIN},
#endif
#if UTE_MODULE_SPORT_BADMINTION_SUPPORT
    {.vidx = SPORT_TYPE_BADMINTON,       .str_idx = STR_SPORT_BADMINTON,     .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_005BADMINTON_BIN},
#endif
#if UTE_MODULE_SPORT_TABLE_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TABLE_TENNIS,    .str_idx = STR_SPORT_TABLE_TENNIS,  .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_006TABLE_TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_TENNIS_SUPPORT
    {.vidx = SPORT_TYPE_TENNIS,          .str_idx = STR_SPORT_TENNIS,        .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_007TENNIS_BIN},
#endif
#if UTE_MODULE_SPORT_CLIMBING_SUPPORT
    {.vidx = SPORT_TYPE_CLIMBING,        .str_idx = STR_SPORT_CLIMBING,      .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_008CLIMBING_BIN},
#endif
#if UTE_MODULE_SPORT_WALKING_SUPPORT
    {.vidx = SPORT_TYPE_WALKING,         .str_idx = STR_SPORT_WALKING,       .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_009HIKING_BIN},
#endif
#if UTE_MODULE_SPORT_BASKETBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASKETBALL,      .str_idx = STR_SPORT_BASKETBALL,    .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_010BASKETBALL_BIN},
#endif
#if UTE_MODULE_SPORT_FOOTBALL_SUPPORT
    {.vidx = SPORT_TYPE_FOOTBALL,        .str_idx = STR_SPORT_FOOTBALL,      .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_011SOCCER_BIN},
#endif
#if UTE_MODULE_SPORT_BASEBALL_SUPPORT
    {.vidx = SPORT_TYPE_BASEBALL,        .str_idx = STR_SPORT_BASEBALL,      .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_012BASEBALL_BIN},
#endif
#if UTE_MODULE_SPORT_VOLLEYBALL_SUPPORT
    {.vidx = SPORT_TYPE_VOLLEYBALL,      .str_idx = STR_SPORT_VOLLEYBALL,    .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_013VOLLEYBALL_BIN},
#endif
#if UTE_MODULE_SPORT_CRICKET_SUPPORT
    {.vidx = SPORT_TYPE_CRICKET,         .str_idx = STR_SPORT_CRICKET,       .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_014CRICKET_BIN},
#endif
#if UTE_MODULE_SPORT_RUGBY_SUPPORT
    {.vidx = SPORT_TYPE_RUGBY,           .str_idx = STR_SPORT_RUGBY,         .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_015RUGBY_BIN},
#endif
#if UTE_MODULE_SPORT_HOCKEY_SUPPORT
    {.vidx = SPORT_TYPE_HOCKEY,          .str_idx = STR_SPORT_HOCKEY,        .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_016HOCKEY_BIN},
#endif
#if UTE_MODULE_SPORT_DANCE_SUPPORT
    {.vidx = SPORT_TYPE_DANCE,           .str_idx = STR_SPORT_DANCE,         .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_017DANCE_BIN},
#endif
#if UTE_MODULE_SPORT_SPINNING_SUPPORT
    {.vidx = SPORT_TYPE_SPINNING,        .str_idx = STR_SPORT_SPINNING,      .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_018INDOOR_CYCLING_BIN},
#endif
#if UTE_MODULE_SPORT_YOGA_SUPPORT
    {.vidx = SPORT_TYPE_YOGA,            .str_idx = STR_SPORT_YOGA,          .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_019YOGA_BIN},
#endif
#if UTE_MODULE_SPORT_SIT_UP_SUPPORT
    {.vidx = SPORT_TYPE_SIT_UP,          .str_idx = STR_SPORT_SIT_UP,        .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_020SIT_UPS_BIN},
#endif
#if UTE_MODULE_SPORT_TREADMILL_SUPPORT
    {.vidx = SPORT_TYPE_TREADMILL,       .str_idx = STR_SPORT_TREADMILL,     .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_021TREADMILL_BIN},
#endif
#if UTE_MODULE_SPORT_GYMNASTICS_SUPPORT
    {.vidx = SPORT_TYPE_GYMNASTICS,      .str_idx = STR_SPORT_GYMNASTICS,    .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_022GYMNASTICS_BIN},
#endif
#if UTE_MODULE_SPORT_BOATING_SUPPORT
    {.vidx = SPORT_TYPE_BOATING,         .str_idx = STR_SPORT_BOATING,       .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_023ROWING_BIN},
#endif
#if UTE_MODULE_SPORT_JUMPING_JACK_SUPPORT
    {.vidx = SPORT_TYPE_JUMPING_JACK,    .str_idx = STR_SPORT_JUMPING_JACK,  .res_addr = UI_BUF_I342001_3_EXERCISE_1_LIST_ICON_024JUMPING_JACK_BIN},
#endif
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

    ///设置标题栏
//    compo_form_set_mode(frm, COMPO_FORM_MODE_SHOW_TITLE | COMPO_FORM_MODE_SHOW_TIME);
//    compo_form_set_title(frm, i18n[STR_SPORTS]);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_MENU_CIRCLE);
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    compo_listbox_set(listbox, tbl_sport_list_sort, uteModuleSportGetHundredSportValidNumber());
#else
    compo_listbox_set(listbox, tbl_sport_list_sort, UTE_MODULE_SPORT_MAX_SPORT_NUM);
#endif
//    compo_listbox_set_bgimg(listbox, UI_BUF_I335001_3_EXERCISE_1_LIST_BG_ICON_224X68_X8_Y50_Y126_Y202_BIN);
    compo_listbox_set_item_height(listbox, 55);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 1);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
    int icon_idx;
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    icon_idx = compo_listbox_select(listbox, ctp_get_sxy());
    if (icon_idx < 0 || icon_idx >= UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return;
    }

    uint8_t batLvl = uteDrvBatteryCommonGetLvl();
    if(batLvl < UTE_DRV_BATTERY_LOW_POWER_PERECNT)
    {
        uteDrvMotorStart(UTE_MOTOR_DURATION_TIME,UTE_MOTOR_INTERVAL_TIME,1);
        sys_cb.cover_index = REMIND_COVER_LOW_BATTERY;
        sys_cb.remind_tag = true;
        return;
    }

    uteTaskGuiStartScreen(FUNC_SPORT_SWITCH, 0, __func__);
    uteModuleSportStartMoreSports(tbl_sport_list_sort[icon_idx].vidx, 1, 0);
    sys_cb.sport_idx = tbl_sport_list_sort[icon_idx].vidx;
}


#else
#define MENU_LIST_CNT                       ((int)(sizeof(tbl_sport_list_data) / sizeof(tbl_sport_list_data[0])))
static const compo_listbox_item_t tbl_sport_list_data[] =
{
    {0},
};

enum//对应运动中显示运动数据种类->不同项目可自行添加
{
    MULTIPLE_DATA=0,//多数据
    MID_DATA,       //中数据
    LESS_DATA,      //少数据
};

u32 func_sport_get_disp_mode(void)//对应运动中显示运动数据种类->不同项目可自行添加->用于运动中与运动结束
{
    switch(sys_cb.sport_idx)
    {
        case SPORT_TYPE_RUNNING:
        case SPORT_TYPE_CLIMBING:
        case SPORT_TYPE_WALKING:
        case SPORT_TYPE_TREADMILL:
            return MULTIPLE_DATA;
        case SPORT_TYPE_JUMP_ROPE://跳绳
        case SPORT_TYPE_SWIMMING://游泳
            return MID_DATA;
        default:
            return LESS_DATA;
    }
}

u32 func_sport_get_str(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].str_idx;
    }
    return 0;
}

u32 func_sport_get_ui(u8 sport_idx)
{
    if (sport_idx < MENU_LIST_CNT)
    {
        return tbl_sport_list_data[sport_idx].res_addr;
    }
    return 0;
}

static const compo_listbox_item_t tbl_sport_list[UTE_MODULE_SPORT_MAX_SPORT_NUM] =
{
    {0},
};

static compo_listbox_item_t tbl_sport_list_sort[UTE_MODULE_SPORT_MAX_SPORT_NUM];

//创建运动窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_sport_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);
    //新建菜单列表
    compo_listbox_t *listbox = compo_listbox_create(frm, COMPO_LISTBOX_STYLE_CUM_SPORT_LIST);
    compo_listbox_set(listbox, tbl_sport_list_sort, 2);
    compo_listbox_set_bgimg(listbox, 0);
    compo_setid(listbox, COMPO_ID_LISTBOX);

    compo_listbox_set_focus_byidx(listbox, 0);
    compo_listbox_update(listbox);
    return frm;
}

//点进图标进入应用
static void func_sport_list_icon_click(void)
{
}
#endif // GUI_SCREEN_SIZE_240X284RGB_I330001_SUPPORT

#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
static void func_get_sport_list(compo_listbox_item_t *sportList,u8 index)
{
    u8 p = 0;
    for(u8 i = 0; i < UTE_MODULE_SPORT_MAX_SPORT_NUM; i++)
    {
        if(index == 0)
        {
            for(u8 j = 0; j< SPORT_LIST_CNT; j++)
            {
                if(sportList[i].vidx == tbl_sport_list[j].vidx)
                {
                    printf("czh line %d, i = %d,p=%d\n",__LINE__,i,p);
                    tbl_sport_main_sort[p] = tbl_sport_list[j];
                    p++;
                    if(p>SPORT_LIST_CNT)
                    {
                        p = 0;
                        return;
                    }
                }
            }
        }
        else
        {
            if(sportList[i].vidx != tbl_sport_list[0].vidx && sportList[i].vidx != tbl_sport_list[1].vidx &&\
               sportList[i].vidx != tbl_sport_list[2].vidx && sportList[i].vidx != tbl_sport_list[3].vidx &&\
               sportList[i].vidx != tbl_sport_list[4].vidx && sportList[i].vidx != tbl_sport_list[5].vidx &&\
               sportList[i].vidx != tbl_sport_list[6].vidx && sportList[i].vidx != tbl_sport_list[7].vidx &&\
               uteModuleSprotData.sportSort.sportListData[i].sportOnOff)
                printf("czh line %d, i = %d,p=%d\n",__LINE__,i,p);
            tbl_sport_more_sort[p]= sportList[i];
            sport_more_num = p;
            p++;
            if(p > SPORT_MORE_MAX)
            {
                p = 0;
                return;
            }

        }
    }
}

static bool  func_sport_list_init_flag = false; // 列表是否初始化完成，true表示列表已经初始化完成，false表示列表未初始化完成
//重新排序列表
void func_sport_list_reorder(compo_listbox_item_t *sportList)
{
    if (sportList == NULL)
    {
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,ERROR, sportList is NULL!", __func__);
        return;
    }
    memset(sportList, 0, sizeof(compo_listbox_item_t) * UTE_MODULE_SPORT_MAX_SPORT_NUM);

    // 根据sportOrder重新排序
    for (uint8_t i = 0; i < UTE_MODULE_SPORT_MAX_SPORT_NUM; i++)
    {
        uint8_t sportOrder = uteModuleSportGetSportOrder(tbl_sport_more_list[i].vidx);
        if (sportOrder > 0 && sportOrder < UTE_MODULE_SPORT_MAX_SPORT_NUM)
        {
            sportList[sportOrder - 1] = tbl_sport_more_list[i];
        }
        else
        {
            UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,WARNING, sportOrder %d is invalid for sportMode %d!", __func__, sportOrder, tbl_sport_list[i].vidx);
        }
    }
    func_sport_list_init_flag = true;
    uteModuleSportSetAppUpdateTrainingListFlag(false);

    UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,success, array sorted by sportOrder!", __func__);
}
//根据运动模式获取对应的文本和图片
bool func_sport_get_sport_mode_info(uint8_t sport_mode, uint16_t *str_idx, uint32_t *icon_addr)
{
    if(str_idx == NULL || icon_addr == NULL || sport_mode > SPORT_LIST_CNT)
    {
        return false;
    }
    if(uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
    {
        func_sport_list_reorder(tbl_sport_list_sort);
    }
    uint8_t sport_order = uteModuleSportGetSportOrder(sport_mode);
    if(sport_order > 0)
    {
        *str_idx = tbl_sport_list_sort[sport_order - 1].str_idx;
        *icon_addr = tbl_sport_list_sort[sport_order - 1].res_addr;
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL,"sport_order = %d, sport_mode = %d, str_idx = %d, icon_addr = %d", sport_order, sport_mode, *str_idx, *icon_addr);
        return true;
    }
    return false;
}

//根据序号获取文本和图片
bool func_sport_get_by_order(uint8_t sport_order, uint16_t *str_idx, uint32_t *icon_addr)
{
    if (str_idx == NULL || icon_addr == NULL ||
        sport_order < 1 || sport_order > SPORT_LIST_CNT)
    {
        return false;
    }

    // 确保列表已排序
    if (uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
    {
        func_sport_list_reorder(tbl_sport_list_sort);
    }

    // 直接通过 sport_order 索引访问已排序的列表
    compo_listbox_item_t *item = &tbl_sport_list_sort[sport_order - 1];
    if (item == NULL)
    {
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,ERROR, invalid item for sport_order %d!", __func__, sport_order);
        return false;
    }

    *str_idx = item->str_idx;
    *icon_addr = item->res_addr;
    printf( "%s,success, sport_order %d: str_idx=%d, icon_addr=0x%x", __func__, sport_order, *str_idx, *icon_addr);
    UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,success, sport_order %d: str_idx=%d, icon_addr=0x%x", __func__, sport_order, *str_idx, *icon_addr);
    return true;
}

#else
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
static bool  func_sport_list_init_flag = false; // 列表是否初始化完成，true表示列表已经初始化完成，false表示列表未初始化完成

//重新排序列表
void func_sport_list_reorder(compo_listbox_item_t *sportList)
{
    if (sportList == NULL)
    {
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,ERROR, sportList is NULL!", __func__);
        return;
    }
    memset(sportList, 0, sizeof(compo_listbox_item_t) * UTE_MODULE_SPORT_MAX_SPORT_NUM);

    // 根据sportOrder重新排序
    for (uint8_t i = 0; i < UTE_MODULE_SPORT_MAX_SPORT_NUM; i++)
    {
        uint8_t sportOrder = uteModuleSportGetSportOrder(tbl_sport_list[i].vidx);
        if (sportOrder > 0 && sportOrder <= UTE_MODULE_SPORT_MAX_SPORT_NUM)
        {
            sportList[sportOrder - 1] = tbl_sport_list[i];
        }
        else
        {
            UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,WARNING, sportOrder %d is invalid for sportMode %d!", __func__, sportOrder, tbl_sport_list[i].vidx);
        }
    }
    func_sport_list_init_flag = true;
    uteModuleSportSetAppUpdateTrainingListFlag(false);

    UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,success, array sorted by sportOrder!", __func__);
}

//根据运动模式获取对应的文本和图片
bool func_sport_get_sport_mode_info(uint8_t sport_mode, uint16_t *str_idx, uint32_t *icon_addr)
{
    if(str_idx == NULL || icon_addr == NULL || sport_mode > UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return false;
    }
    if(uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
    {
        func_sport_list_reorder(tbl_sport_list_sort);
    }
    uint8_t sport_order = uteModuleSportGetSportOrder(sport_mode);
    if(sport_order > 0)
    {
        *str_idx = tbl_sport_list_sort[sport_order - 1].str_idx;
        *icon_addr = tbl_sport_list_sort[sport_order - 1].res_addr;
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL,"sport_order = %d, sport_mode = %d, str_idx = %d, icon_addr = %d", sport_order, sport_mode, *str_idx, *icon_addr);
        return true;
    }
    return false;
}

//根据序号获取文本和图片
bool func_sport_get_by_order(uint8_t sport_order, uint16_t *str_idx, uint32_t *icon_addr)
{
    if (str_idx == NULL || icon_addr == NULL ||
        sport_order < 1 || sport_order > UTE_MODULE_SPORT_MAX_SPORT_NUM)
    {
        return false;
    }

    // 确保列表已排序
    if (uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
    {
        func_sport_list_reorder(tbl_sport_list_sort);
    }

    // 直接通过 sport_order 索引访问已排序的列表
    compo_listbox_item_t *item = &tbl_sport_list_sort[sport_order - 1];
    if (item == NULL)
    {
        UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,ERROR, invalid item for sport_order %d!", __func__, sport_order);
        return false;
    }

    *str_idx = item->str_idx;
    *icon_addr = item->res_addr;
    printf( "%s,success, sport_order %d: str_idx=%d, icon_addr=0x%x", __func__, sport_order, *str_idx, *icon_addr);
    UTE_MODULE_LOG(UTE_LOG_SYSTEM_LVL, "%s,success, sport_order %d: str_idx=%d, icon_addr=0x%x", __func__, sport_order, *str_idx, *icon_addr);
    return true;
}

#endif
#endif
#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
//运动功能事件处理
static void func_sport_process(void)
{
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    if(f_sport->page == SPORT_MAIN_PAGE)
    {

#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
        if(uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
        {
            func_sport_list_reorder(tbl_sport_list_sort);
            func_get_sport_list(tbl_sport_list_sort,0);
            msg_enqueue(MSG_CHECK_LANGUAGE);
        }
#endif
        compo_listbox_move(f_sport->listbox);
        compo_shape_t* shape  = ute_compo_getobj_byid_for_btn(COMPO_ID_SHAPE_MORE);
        compo_picturebox_t* pic = compo_getobj_byid(COMPO_ID_PIC_MORE);

        if(compo_listbox_gety_byidx(f_sport->listbox,SPORT_LIST_CNT - 1) - 100  < f_sport->listbox->ofs_y)
        {
            int move_y = compo_listbox_gety_byidx(f_sport->listbox, SPORT_LIST_CNT - 1);
            move_y = move_y - f_sport->listbox->ofs_y - 50;
            compo_shape_set_pos(shape, GUI_SCREEN_CENTER_X,GUI_SCREEN_HEIGHT + move_y);
            compo_shape_set_visible(shape,true);
            compo_picturebox_set_pos(pic,GUI_SCREEN_CENTER_X,GUI_SCREEN_HEIGHT + move_y);
            compo_picturebox_set_visible(pic,true);
        }
        else
        {
            compo_shape_set_visible(shape,false);
            compo_picturebox_set_visible(pic,false);
        }
    }
    else
    {
        compo_listbox_move(f_sport->listbox);
        if(uteModuleSportGetAppUpdateTrainingListFlag())
        {
            func_sport_list_reorder(tbl_sport_list_sort);
            func_get_sport_list(tbl_sport_list_sort,1);
        }

    }
    func_process();
}

//运动功能消息处理
static void func_sport_message(size_msg_t msg)
{
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    if (compo_listbox_message(listbox, msg))
    {
        return;                                         //处理列表框信息
    }
    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_sport_list_icon_click();                //单击图标
            break;

        case MSG_CTP_LONG:
            break;
        case MSG_CTP_SHORT_LEFT:
            break;
        case MSG_CTP_SHORT_RIGHT:
            if(f_sport->page == SPORT_MORE_PAGE)
            {
                func_free(listbox->mcb);
                func_sport_list_reorder(tbl_sport_list_sort);
                compo_form_destroy(func_cb.frm_main);
                func_cb.frm_main = func_sport_form_create();
                f_sport->page = SPORT_MAIN_PAGE;
                f_sport->listbox = compo_getobj_byid(COMPO_ID_LISTBOX);
                listbox->mcb = func_zalloc(sizeof(compo_listbox_move_cb_t));        //建立移动控制块，退出时需要释放
                compo_listbox_move_init(listbox);
                compo_listbox_move_init_modify(listbox, 80, compo_listbox_gety_byidx(listbox, SPORT_LIST_CNT-1) + 100);
                break;
            }
            if (func_cb.flag_sort)
            {
                func_backing_to();
            }
            else
            {
                func_message(msg);
            }
            sys_cb.sport_idx = 0;
            break;

        case KU_DELAY_BACK:
//        if (tick_check_expire(func_cb.enter_tick, TICK_IGNORE_KEY)) {
//            func_menu_sub_list_switch_to_clock();       //返回时钟表盘界面
//        }
            break;

        default:
            func_message(msg);
            break;
    }
}
#else
//运动功能事件处理
static void func_sport_process(void)
{
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    if(uteModuleSportGetAppUpdateTrainingListFlag() || !func_sport_list_init_flag)
    {
        func_sport_list_reorder(tbl_sport_list_sort);
        msg_enqueue(MSG_CHECK_LANGUAGE);
    }
#endif
    compo_listbox_move(f_sport->listbox);
    func_process();
}

//运动功能消息处理
static void func_sport_message(size_msg_t msg)
{
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;

    if (compo_listbox_message(listbox, msg))
    {
        return;                                         //处理列表框信息
    }
    switch (msg)
    {
        case MSG_CTP_CLICK:
            func_sport_list_icon_click();                //单击图标
            break;

        case MSG_CTP_LONG:
            break;
        case MSG_CTP_SHORT_LEFT:
            break;
        case MSG_CTP_SHORT_RIGHT:
            if (func_cb.flag_sort)
            {
                func_backing_to();
            }
            else
            {
                func_message(msg);
            }
            sys_cb.sport_idx = 0;
            break;

        case KU_DELAY_BACK:
//        if (tick_check_expire(func_cb.enter_tick, TICK_IGNORE_KEY)) {
//            func_menu_sub_list_switch_to_clock();       //返回时钟表盘界面
//        }
            break;

        default:
            func_message(msg);
            break;
    }
}
#endif
//进入运动功能
static void func_sport_enter(void)
{
#if UTE_MODULE_SPORT_HUNDRED_SUPPORT
    func_sport_list_reorder(tbl_sport_list_sort);
#endif
    func_get_sport_list(tbl_sport_list_sort,0);
    func_cb.f_cb = func_zalloc(sizeof(f_sport_list_t));
    func_cb.frm_main = func_sport_form_create();

    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    f_sport->listbox = compo_getobj_byid(COMPO_ID_LISTBOX);
    compo_listbox_t *listbox = f_sport->listbox;
    if (listbox->type != COMPO_TYPE_LISTBOX)
    {
        halt(HALT_GUI_COMPO_LISTBOX_TYPE);
    }
    listbox->mcb = func_zalloc(sizeof(compo_listbox_move_cb_t));        //建立移动控制块，退出时需要释放
    compo_listbox_move_init(listbox);
#if GUI_SCREEN_SIZE_368X448RGB_I345001_SUPPORT
    f_sport->page = SPORT_MAIN_PAGE;
    compo_listbox_move_init_modify(listbox, 80, compo_listbox_gety_byidx(listbox, SPORT_LIST_CNT-1) + 100);
#elif GUI_SCREEN_SIZE_240X284RGB_I335001_SUPPORT || GUI_SCREEN_SIZE_368X448RGB_I341001_SUPPORT
    compo_listbox_move_init_modify(listbox, 100, compo_listbox_gety_byidx(listbox, uteModuleSportGetHundredSportValidNumber()-2));
#elif GUI_SCREEN_SIZE_320X380RGB_I343001_SUPPORT
    compo_listbox_move_init_modify(listbox, 120, compo_listbox_gety_byidx(listbox, uteModuleSportGetHundredSportValidNumber()-2));
#endif
    // compo_listbox_move_init_modify(listbox, 100, compo_listbox_gety_byidx(listbox, MENU_LIST_CNT - 1));
    func_cb.enter_tick = tick_get();
}

//退出运动功能
static void func_sport_exit(void)
{
    f_sport_list_t *f_sport = (f_sport_list_t *)func_cb.f_cb;
    compo_listbox_t *listbox = f_sport->listbox;
    func_free(listbox->mcb);
    func_cb.last = FUNC_SPORT;
}

//运动功能
void func_sport(void)
{
    printf("%s\n", __func__);
    func_sport_enter();
    while (func_cb.sta == FUNC_SPORT)
    {
        func_sport_process();
        func_sport_message(msg_dequeue());
    }
    func_sport_exit();
}

#endif // UTE_MODULE_SCREENS_SPORT_SUPPORT

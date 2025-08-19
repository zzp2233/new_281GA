/**
*@file
*@brief        �˶�Ŀ�����ô���ģ��
*@details
*@author       dengli.lu
*@date       2022-03-08
*@version      v1.0
*/
#ifndef _UTE_MODULE_SPORTTARGET_H_
#define _UTE_MODULE_SPORTTARGET_H_

#include "ute_project_config.h"
#include "ute_module_platform.h"

/*�˶�Ŀ�����ñ���*/
#define UTE_MODULE_FILESYSTEM_MORE_SPORTS_TARGET_DATA "systemparam/moreSportTarget"
#if APP_MODULE_SCREENS_TARGET_MORE_SUPPORT
#define UTE_MODULE_FILESYSTEM_MORE_SPORTS_TARGET_SET_DATA "systemparam/SportTargetSet"
#endif

typedef struct
{
    uint32_t sportDistanceTargeCnt;//��
    bool isSportDistanceTargetNotify;//Ŀ���������
    bool isSportDistanceTargetHasNotify;//Ŀ��ʱ�����Ѿ����ѹ�
    uint32_t sportTimeTargetSec;
    bool isSportTimeTargetNotify;//Ŀ��ʱ������
    bool isSportTimeTargetHasNotify;//Ŀ��ʱ���Ѿ����ѹ�
    uint16_t sportKcalTarget;
    bool isSportKcalTargetNotify;
    bool isSportKcalTargetHasNotify;
    bool isSportOneHourNotify;//�˶�һСʱ����
    bool isSportOneHourHasNotify;
    bool isSportOneKmNotify;//�˶�һǧ������
    bool isSportOneKmHasNotify;
    uint8_t isNoTarget;//��Ŀ��
    uint8_t editStatus;
    uint8_t showType;
    uint8_t showIndex;
} ute_module_sport_target_data_t;

#if APP_MODULE_SCREENS_TARGET_MORE_SUPPORT
typedef struct
{
    uint32_t sportDistanceTargeCnt;//��
    uint32_t sportTimeTargetSec;
    uint16_t sportKcalTarget;
    uint8_t isNoTarget;//��Ŀ��
    uint8_t showType;
} ute_module_sport_target_set_data_t;
#endif

typedef enum
{
    SPORT_TARGET_IDLE = 0,    //��ʾ�˶�Ŀ�꿪ʼ����
    SPORT_TARGET_SELECT = 1,            //��ʾ�˶�Ŀ��ѡ�����
    SPORT_TARGET_DISTANCE_SET = 2,      //��ʾ�˶�Ŀ��������ý���
    SPORT_TARGET_TIME_SET = 3,          //��ʾ�˶�Ŀ��ʱ�����ý���
    SPORT_TARGET_KCAL_SET = 4,          //��ʾ�˶�Ŀ�꿨·�����ý���
    SPORT_TARGET_HEART_INFO = 5,          //��ʾ�����������
    SPORT_TARGET_START = 6,          //��ʼ�˶�
} sport_target_edit_status; //�����ж�Ŀǰ��ʾ�ĸ�״̬

void uteModuleSportTargetInit(void);
void uteModuleSportTargetReadConfig(void);

void uteModuleSportTargetSetDistanceGoal(uint32_t sportDistanceTargeCnt);
uint32_t uteModuleSportTargetGetDistanceGoal(void);
void uteModuleSportTargetSetDistanceGoalNotify(bool isSportDistanceTargetNotify);
bool uteModuleSportTargetGetDistanceGoalNotify(void);
void uteModuleSportTargetSetDistanceGoalHasNotify(bool isSportDistanceTargetHasNotify);
bool uteModuleSportTargetGetDistanceGoalHasNotify(void);

void uteModuleSportTargetSetTimeGoal(uint32_t sportTimeTargetSec);
uint32_t uteModuleSportTargetGetTimeGoal(void);
void uteModuleSportTargetSetTimeGoalNotify(bool isSportDistanceTargetNotify);
bool uteModuleSportTargetGetTimeGoalNotify(void);
void uteModuleSportTargetSetTimeGoalHasNotify(bool isSportTimeTargetHasNotify);
bool uteModuleSportTargetGetTimeGoalHasNotify(void);

void uteModuleSportTargetSetKcalGoal(uint16_t sportKcalTarget);
uint16_t uteModuleSportTargetGetKcalGoal(void);
void uteModuleSportTargetSetKcalGoalNotify(bool isSportDistanceTargetNotify);
bool uteModuleSportTargetGetKcalGoalNotify(void);
void uteModuleSportTargetSetKcalGoalHasNotify(bool isSportKcalTargetHasNotify);
bool uteModuleSportTargetGetKcalGoalHasNotify(void);

void uteModuleSportTargetSetOneHourNotify(bool isSportOneHourNotify);
bool uteModuleSportTargetGetOneHourNotify(void);
void uteModuleSportTargetSetOneHourHasNotify(bool isSportOneHourHasNotify);
bool uteModuleSportTargetGetOneHourHasNotify(void);
void uteModuleSportTargetSetOneKmNotify(bool isSportOneKmNotify);
bool uteModuleSportTargetGetOneKmNotify(void);
void uteModuleSportTargetSetOneKmHasNotify(bool isSportOneKmHasNotify);
bool uteModuleSportTargetGetOneKmHasNotify(void);
void uteModuleSportTargetSetIsNoTarget(uint8_t isNoTarget);
uint8_t uteModuleSportTargetGetIsNoTarget(void);
void uteModuleSportTargetSetEditStatus(uint8_t status);
uint8_t uteModuleSportTargetGetEditStatus(void);
void uteModuleSportTargetSetShowType(uint8_t type);
uint8_t uteModuleSportTargetGetShowType(void);
#if APP_MODULE_SCREENS_TARGET_MORE_SUPPORT
void uteModuleSportTargetMoreReadConfig(void);
void uteModuleSportTargetMoreSaveData(bool reset);
void uteModuleSportTargetMoreSetMoreFromIndex(uint8_t index);
void uteModuleSportTargetMoreGetMoreFromIndex(uint8_t index);
void uteModuleSportTargetSetShowIndex(uint8_t index);
uint8_t uteModuleSportTargetGetShowIndex(void);
#endif

#endif

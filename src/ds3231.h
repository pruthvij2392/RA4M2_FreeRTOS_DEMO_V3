#ifndef DS3231_H_
#define DS3231_H_

#include <comman.h>
#include <stdbool.h>

extern volatile bool g_sqw_flag;

void ds3231_init(void);
void ds3231_set_time(Run_Send_t *p_data);
void ds3231_get_time(Run_Send_t *p_data);
void RTC_WrtFromStr(uint8_t *StrTime);

#endif /* DS3231_H_ */

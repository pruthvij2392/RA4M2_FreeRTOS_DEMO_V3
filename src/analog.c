#include "stdint.h"
#include <analog.h>
#include <comman.h>

#define ADC0_POINTS_COUNT (sizeof(table) / sizeof(table[0]))
typedef struct
{
  int32_t ADC00;
  int32_t ADC00_Count;
} ADC00_point;

#define ADC1_POINTS_COUNT (sizeof(table1) / sizeof(table1[0]))
typedef struct
{
  int32_t ADC01;
  int32_t ADC01_Count;
} ADC01_point;

//-----------------ADC00---------------------
const ADC00_point table[] = {{-110, 0},      {0, 81},        {5000, 3753},
                             {10000, 7475},  {15000, 11182}, {20000, 14902},
                             {25000, 18622}, {30000, 22338}, {35000, 26045},
                             {40000, 29745}, {45000, 33469}, {50000, 37183},
                             {55000, 40888}, {56500, 40935}};

//-----------------ADC01---------------------
const ADC01_point table1[] = {
    {-349, 0},      {0, 136},        {5000, 2082},    {10000, 4000},
    {15000, 6049},  {20000, 8024},   {25000, 10058},  {30000, 11992},
    {35000, 13964}, {40000, 15999},  {45000, 17935},  {50000, 19906},
    {55000, 21957}, {60000, 23849},  {65000, 25870},  {70000, 27874},
    {75000, 29832}, {80000, 31812},  {85000, 33812},  {90000, 35827},
    {95000, 37773}, {100000, 39837}, {105000, 40886}, {110000, 40905},
    {120000, 40918}};

long interpolate(long input, long in_min, long in_max, long out_min,
                 long out_max);
int interpolate_ADC0(int32_t ADC0V, unsigned char i0);
unsigned char search_ADC0Value(int32_t ADC00_value);
int interpolate_ADC1(int32_t ADC1V, unsigned char i1);
unsigned char search_ADC1Value(int32_t ADC01_value);

void ADC_Read(void)
{
  for (uint16_t adc_loop = 0; adc_loop < 100; adc_loop++)
  {
    temp.ADC_Raw0 += R_ADC0->ADDR[0];
    temp.ADC_Raw1 += R_ADC0->ADDR[1];
    temp.ADC_Raw2 += R_ADC0->ADDR[2];
  }
  temp.AD_Cal0 += temp.ADC_Raw0 / 10;
  temp.AD_Cal1 += temp.ADC_Raw1 / 10;
  temp.AD_Cal2 += temp.ADC_Raw2 / 10;

  temp.ADC_Raw0 = temp.ADC_Raw1 = temp.ADC_Raw2 = 0;
  temp.iAvg++;
  if (temp.iAvg >= 40)
  {
    temp.AD_AVG0 = temp.AD_Cal0 / temp.iAvg;
    temp.AD_AVG1 = temp.AD_Cal1 / temp.iAvg;
    temp.AD_AVG2 = temp.AD_Cal2 / temp.iAvg;
    temp.AD_Cal0 = temp.AD_Cal1 = temp.AD_Cal2 = 0;
    temp.iAvg = 0;

    temp.ADC0_Count = (uint16_t)(temp.AD_AVG0);
    //        temp.AD_AVG0=interpolate(temp.AD_AVG0, 81,
    //        37183,(long)first.ADC0_Zero,(long)first.ADC0_Span);
    //        temp.jVal=search_ADC0Value(temp.AD_AVG0);
    //        temp.AD_AVG0 = interpolate_ADC0(temp.AD_AVG0,temp.jVal);
    //        temp.AD_AVG0 = interpolate(temp.AD_AVG0, 0,
    //        50000,first.ADC0_LowRange,first.ADC0_HighRange); Run.Pressure =
    //        (float)(((float)temp.AD_AVG0 * first.ADC0_Gain) +
    //        (float)first.ADC0_Offset); Run.Pressure /= 100.0f;
    //-----------------------------------------------
    temp.ADC1_Count = (uint16_t)(temp.AD_AVG1);
    //        temp.AD_AVG1=interpolate(temp.AD_AVG1, 65, 40269,
    //        (long)first.ADC1_Zero, (long)first.ADC1_Span);
    //        temp.jVal=search_ADC1Value(temp.AD_AVG1);
    //        temp.AD_AVG1 = interpolate_ADC1(temp.AD_AVG1,temp.jVal);
    //        temp.AD_AVG1 = interpolate(temp.AD_AVG1, 0,
    //        100000,first.ADC1_LowRange,first.ADC1_HighRange);
    //        Run.SolarRadiation = (float)(((float)temp.AD_AVG1 *
    //        first.ADC1_Gain) + (float)first.ADC1_Offset); Run.SolarRadiation
    //        /= 10.0f;
    //-----------------------------------------------
    temp.ADC2_Count = (uint16_t)(temp.AD_AVG2);
    temp.AD_AVG2 = interpolate(temp.AD_AVG2, (long)first.ADC2_Zero,
                               (long)first.ADC2_Span, 0, 1250);
    if ((temp.AD_AVG2 % 10) >= 5)
    {
      temp.AD_AVG2 += 10;
    }
    Run.Battery_Volt = (float)(temp.AD_AVG2);
    Run.Battery_Volt /= 100.0f;

    temp.BV_VAL = (float)((float)temp.AD_AVG2 / 10.0f);
    if (temp.BV_VAL <= 65.0f)
    {
      temp.BV_VAL = 55.0f;
    }
    else if (temp.BV_VAL >= 125.0f)
    {
      temp.BV_VAL = 125.0f;
    }
    temp.Volt_Percentage =
        (int8_t)(((temp.BV_VAL - 55.0f) / (125.0f - 55.0f)) * 100.0f);
  }
}
//========================================================================================================================
void ADC_Init(void)
{
  R_ADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
  R_ADC_ScanCfg(&g_adc0_ctrl, &g_adc0_channel_cfg);
  R_ADC_ScanStart(&g_adc0_ctrl);
}

long interpolate(long input, long in_min, long in_max, long out_min,
                 long out_max)
{
  long long numerator =
      (long long)(input - in_min) * (long long)(out_max - out_min);
  long denominator = in_max - in_min;
  if (denominator == 0)
  {
    return out_min;
  }
  long long result = numerator / denominator + out_min;
  return (long)result;
}

//----------------------------------- ADC0
//--------------------------------------------------------
int interpolate_ADC0(int32_t ADC0V, unsigned char i0)
{
  return interpolate(ADC0V, table[i0 - 1].ADC00_Count, table[i0].ADC00_Count,
                     table[i0 - 1].ADC00, table[i0].ADC00);
}

unsigned char search_ADC0Value(int32_t ADC00_value)
{
  unsigned char i00;
  for (i00 = 0; i00 < ADC0_POINTS_COUNT; i00++)
  {
    if (table[i00].ADC00_Count > ADC00_value)
    {
      return (i00 == 0) ? 1 : i00;
    }
  }
  return ADC0_POINTS_COUNT - 1;
}

//----------------------------------- ADC1
//--------------------------------------------------------
int interpolate_ADC1(int32_t ADC1V, unsigned char i1)
{
  return interpolate(ADC1V, table1[i1 - 1].ADC01_Count, table1[i1].ADC01_Count,
                     table1[i1 - 1].ADC01, table1[i1].ADC01);
}

unsigned char search_ADC1Value(int32_t ADC01_value)
{
  unsigned char i11;
  for (i11 = 0; i11 < ADC1_POINTS_COUNT; i11++)
  {
    if (table1[i11].ADC01_Count > ADC01_value)
    {
      return (i11 == 0) ? 1 : i11;
    }
  }
  return ADC1_POINTS_COUNT - 1;
}

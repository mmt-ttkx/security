/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include "MQ2.h"
#include "Flame.h"
#include "Key.h"
#include "PIR.h"
#include "Bluetooth.h"
#include "Buzzer.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* 一条报警记录 */
typedef struct
{
  uint8_t  type;   /* 报警类型：0=烟雾 1=火焰 2=人体 */
  uint16_t value;  /* 触发时的传感器读数（人体无数值，填0） */
  uint32_t sec;    /* 触发时刻：开机后经过的秒数 */
} AlarmRecord_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* 人体红外(HC-SR501)上电预热屏蔽时间，单位ms。
 * 模块上电后约30~60s输出不稳定，此期间不让其参与报警，避免误触发。 */
#define PIR_WARMUP_MS   60000u

/* 报警历史环形缓冲区容量（存 RAM，断电清空；存满后覆盖最旧一条） */
#define ALARM_LOG_MAX   20u
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* 报警历史环形缓冲区 */
static AlarmRecord_t g_alarmLog[ALARM_LOG_MAX];
static uint8_t g_logHead  = 0;   /* 下一条要写入的位置 */
static uint8_t g_logCount = 0;   /* 当前已存条数（<=ALARM_LOG_MAX） */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/**
  * @brief  把报警类型转成中文短名（用于 OLED / 蓝牙文本）
  * @param  type 0=烟雾 1=火焰 2=人体
  * @retval 对应的字符串
  */
static const char *Alarm_TypeName(uint8_t type)
{
  if (type == 0u) { return "烟雾"; }
  if (type == 1u) { return "火焰"; }
  return "人体";
}

/**
  * @brief  追加一条报警记录到环形缓冲区（存满则覆盖最旧一条），
  *         同时把这条报警立即经蓝牙推送到手机 APP。
  * @param  type  报警类型：0=烟雾 1=火焰 2=人体
  * @param  value 触发时读数（人体填0）
  */
static void Alarm_Log(uint8_t type, uint16_t value)
{
  uint32_t sec = HAL_GetTick() / 1000u;                  /* 开机秒数 */

  g_alarmLog[g_logHead].type  = type;
  g_alarmLog[g_logHead].value = value;
  g_alarmLog[g_logHead].sec   = sec;
  g_logHead = (uint8_t)((g_logHead + 1u) % ALARM_LOG_MAX);
  if (g_logCount < ALARM_LOG_MAX)
  {
    g_logCount++;
  }

  /* 报警一发生就推送给手机，格式如：[报警] 烟雾 数值=1234 时间=251秒 */
  BT_SendString("[报警] ");
  BT_SendString(Alarm_TypeName(type));
  BT_SendString(" 数值=");
  BT_SendNumber((uint32_t)value);
  BT_SendString(" 时间=");
  BT_SendNumber(sec);
  BT_SendString("秒\r\n");
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */


  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* 配置 PA1 为推挽输出，用于驱动 LED
   * 接法：LED 正极接 3.3V，负极接 PA1
   * 因此 PA1 输出低电平 -> LED 点亮，高电平 -> LED 熄灭 */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);   /* 初始熄灭 */
  GPIO_InitStruct.Pin   = GPIO_PIN_1;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* 各外设初始化 */
  OLED_Init();          /* OLED（SCL->PB6，SDA->PB7） */
  MQ2_Init();           /* MQ-2 烟雾（AOUT->PB1=CH9, DOUT->PB10） */
  Flame_Init();         /* 火焰（AO->PB0=CH8, DO->PB12） */
  PIR_Init();           /* 人体红外感应（HC-SR501，OUT->PB11） */
  Key_Init();           /* 按键1（PA11，实时界面切换传感器） */
  Key2_Init();          /* 按键2（PA12，进入/退出历史查询界面） */
  Key3_Init();          /* 按键3（PA15，历史界面往前翻页） */
  Key4_Init();          /* 按键4（PB3，历史界面往后翻页） */
  BT_Init();            /* 蓝牙 JDY-24M（USART2：TX->PA3, RX->PA2，9600） */
  Buzzer_Init();        /* 蜂鸣器（PA6），与报警 LED 联动做声光报警 */

  /* 显示界面初始为“烟雾”模式（dispMode=0），第1行为标题，2行数值，3行状态 */
  OLED_ShowString_UTF8(1, 1, "烟雾浓度");
  OLED_ShowString_UTF8(2, 1, "数值：");  /* 第2行显示实时值 */
  OLED_ShowString_UTF8(3, 1, "状态：");  /* 第3行显示报警状态 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    /* ---- 界面/翻页状态（首次进入循环时初始化一次） ---- */
    static uint8_t dispMode  = 0;   /* 实时界面：0=烟雾 1=火焰 2=人体 */
    static uint8_t histMode  = 0;   /* 0=实时界面 1=历史查询界面 */
    static uint8_t histIndex = 0;   /* 历史界面当前查看第几条（0=最新） */
    static uint8_t needRedraw = 1;  /* 界面骨架(标题/固定文字)是否需要重绘 */
    /* 上一次的报警状态，用于“正常->报警”上升沿只记录一条 */
    static uint8_t prevSmoke = 0, prevFlame = 0, prevPerson = 0;

    /* ---- 按键处理 ---- */
    /* KEY2(PA12)：进入/退出历史查询界面 */
    if (Key2_Scan())
    {
      histMode  = (uint8_t)(!histMode);
      histIndex = 0;                       /* 每次进入历史都从最新一条看起 */
      needRedraw = 1;

      /* 刚进入历史界面时，把全部历史记录一次性发到手机（新->旧） */
      if (histMode)
      {
        BT_SendString("[历史] 数量=");
        BT_SendNumber((uint32_t)g_logCount);
        BT_SendString("\r\n");
        for (uint8_t i = 0; i < g_logCount; i++)
        {
          uint8_t idx = (uint8_t)((g_logHead + ALARM_LOG_MAX - 1u - i)
                                  % ALARM_LOG_MAX);
          AlarmRecord_t r = g_alarmLog[idx];
          BT_SendNumber((uint32_t)(i + 1u));   /* 序号：1=最新 */
          BT_SendString(". ");
          BT_SendString(Alarm_TypeName(r.type));
          BT_SendString(" 数值=");
          BT_SendNumber((uint32_t)r.value);
          BT_SendString(" 时间=");
          BT_SendNumber(r.sec);
          BT_SendString("秒\r\n");
        }
      }
    }
    /* KEY1(PA11)：实时界面下切换传感器（烟雾->火焰->人体 循环） */
    if (Key_Scan())
    {
      if (!histMode)
      {
        dispMode = (uint8_t)((dispMode + 1) % 3);
        needRedraw = 1;
      }
    }
    /* KEY3(PA15)：历史界面下往前翻页（较新记录，索引减1） */
    if (Key3_Scan())
    {
      if (histMode && g_logCount > 0)
      {
        histIndex = (histIndex == 0u) ? (uint8_t)(g_logCount - 1u) : (uint8_t)(histIndex - 1u);
        needRedraw = 1;
      }
    }
    /* KEY4(PB3)：历史界面下往后翻页（较旧记录，索引加1） */
    if (Key4_Scan())
    {
      if (histMode && g_logCount > 0)
      {
        histIndex = (uint8_t)((histIndex + 1) % g_logCount);
        needRedraw = 1;
      }
    }

    /* ---- 三个传感器始终监控（与当前显示哪个界面无关） ----
     *   烟雾：浓度升高 -> 读数增大 -> 高于阈值报警；
     *   火焰：检测到火 -> AO电压降低 -> 低于阈值报警；
     *   人体：检测到人 -> OUT为高 -> 报警。 */
    uint16_t smoke = MQ2_GetADC();
    uint16_t flame = Flame_GetADC();
    uint8_t  person      = PIR_GetStatus();
    /* 上电预热：开机不足 PIR_WARMUP_MS 时，PIR 结果不稳定，暂不参与报警 */
    uint8_t  pirReady    = (HAL_GetTick() >= PIR_WARMUP_MS);
    uint8_t  smokeAlarm  = (smoke > MQ2_ALARM_THRESHOLD);
    uint8_t  flameAlarm  = (flame < FLAME_ALARM_THRESHOLD);
    uint8_t  personAlarm = (person != 0u) && pirReady;
    uint8_t  alarm       = smokeAlarm || flameAlarm || personAlarm; /* 任一触发即报警 */

    /* ---- 报警记录：仅在“正常->报警”的上升沿各记一条，避免重复刷屏式记录 ---- */
    if (smokeAlarm  && !prevSmoke)  { Alarm_Log(0, smoke); }
    if (flameAlarm  && !prevFlame)  { Alarm_Log(1, flame); }
    if (personAlarm && !prevPerson) { Alarm_Log(2, 0u);    }
    prevSmoke  = smokeAlarm;
    prevFlame  = flameAlarm;
    prevPerson = personAlarm;

    /* ---- 实时数据上报：主循环约每 200ms 一圈，每 10 圈(~2s)向手机发一次 ----
     *   格式如：[实时] 烟雾=1234 火焰=2345 人体=1 系统=报警              */
    static uint8_t rtTick = 0;
    if (++rtTick >= 10u)
    {
      rtTick = 0;
      BT_SendString("[实时] 烟雾=");
      BT_SendNumber((uint32_t)smoke);
      BT_SendString(" 火焰=");
      BT_SendNumber((uint32_t)flame);
      BT_SendString(" 人体=");
      BT_SendNumber(person ? 1u : 0u);
      BT_SendString(" 系统=");
      BT_SendString(alarm ? "报警" : "正常");
      BT_SendString("\r\n");
    }

    /* ---- 界面显示 ---- */
    if (!histMode)
    {
      /* === 实时界面 === */
      if (needRedraw)                      /* 切换/进入时才重绘标题，避免每帧清屏闪烁 */
      {
        OLED_Clear();
        if (dispMode == 0)                 /* 烟雾 */
        {
          OLED_ShowString_UTF8(1, 1, "烟雾浓度");
          OLED_ShowString_UTF8(2, 1, "数值：");
          OLED_ShowString_UTF8(3, 1, "状态：");
        }
        else if (dispMode == 1)            /* 火焰 */
        {
          OLED_ShowString_UTF8(1, 1, "火焰：");
          OLED_ShowString_UTF8(2, 1, "数值：");
          OLED_ShowString_UTF8(3, 1, "状态：");
        }
        else                               /* 人体 */
        {
          OLED_ShowString_UTF8(1, 1, "人体红外：");
          OLED_ShowString_UTF8(2, 1, "人体：");
          OLED_ShowString_UTF8(3, 1, "状态：");
        }
        OLED_ShowString_UTF8(4, 1, "系统：");
        needRedraw = 0;
      }

      /* 动态刷新当前传感器的实时数据/状态 */
      if (dispMode == 0)                   /* 烟雾模式 */
      {
        OLED_ShowNum(2, 7, smoke, 4);
        OLED_ShowString_UTF8(3, 7, smokeAlarm ? "报警" : "正常");
      }
      else if (dispMode == 1)              /* 火焰模式 */
      {
        OLED_ShowNum(2, 7, flame, 4);
        OLED_ShowString_UTF8(3, 7, flameAlarm ? "报警" : "正常");
      }
      else                                 /* 人体模式 */
      {
        OLED_ShowString_UTF8(2, 7, person ? "是" : "否");
        if (!pirReady)                       /* 预热中：显示 Warmup */
        {
          OLED_ShowString_UTF8(3, 7, "预热中");
        }
        else
        {
          OLED_ShowString_UTF8(3, 7, personAlarm ? "报警" : "正常");
        }
      }

      /* 第4行：系统总报警状态（任一传感器超标即为 ALARM），与LED一致 */
      OLED_ShowString_UTF8(4, 7, alarm ? "报警" : "正常");
    }
    else
    {
      /* === 历史查询界面 === */
      if (needRedraw)                      /* 进入/翻页时清屏一次 */
      {
        OLED_Clear();
        needRedraw = 0;

        if (g_logCount == 0)               /* 还没有任何记录 */
        {
          OLED_ShowString_UTF8(1, 1, "历史 0/0");
          OLED_ShowString_UTF8(2, 1, "无记录");
        }
        else
        {
          /* 计算第 histIndex 条（0=最新）在缓冲区里的真实下标 */
          uint8_t idx = (uint8_t)((g_logHead + ALARM_LOG_MAX - 1u - histIndex)
                                  % ALARM_LOG_MAX);
          AlarmRecord_t rec = g_alarmLog[idx];

          /* 第1行：History  当前序号/总数（1=最新） */
          OLED_ShowString_UTF8(1, 1, "历史");
          OLED_ShowNum(1, 7,  (uint32_t)(histIndex + 1u), 2);
          OLED_ShowChar(1, 9, '/');
          OLED_ShowNum(1, 10, (uint32_t)g_logCount, 2);

          /* 第2行：报警类型 */
          OLED_ShowString_UTF8(2, 1, "类型：");
          if (rec.type == 0u)      { OLED_ShowString_UTF8(2, 7, "烟雾"); }
          else if (rec.type == 1u) { OLED_ShowString_UTF8(2, 7, "火焰"); }
          else                     { OLED_ShowString_UTF8(2, 7, "人体"); }

          /* 第3行：触发时读数（人体为0） */
          OLED_ShowString_UTF8(3, 1, "数值：");
          OLED_ShowNum(3, 7, (uint32_t)rec.value, 4);

          /* 第4行：触发时刻（开机后的秒数） */
          OLED_ShowString_UTF8(4, 1, "时间：");
          OLED_ShowNum(4, 7, rec.sec, 6);
          OLED_ShowChar(4, 13, 's');
        }
      }
    }

    /* ---- 声光报警（不受当前界面影响） ----
     * 任一超标：LED 以 200ms 间隔闪烁，蜂鸣器与 LED 同步鸣叫；
     * 都正常：LED 熄灭、蜂鸣器静音。
     * LED 接法为 PA1 低电平点亮，故“PA1=低”即代表 LED 当前点亮。 */
    if (alarm)
    {
      HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1);
      /* 让蜂鸣器与 LED 亮灭保持同步：LED 亮(PA1=低)时发声，灭时静音 */
      Buzzer_Set((GPIOA->IDR & GPIO_PIN_1) == 0u);
    }
    else
    {
      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
      Buzzer_Off();
    }
    HAL_Delay(200);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

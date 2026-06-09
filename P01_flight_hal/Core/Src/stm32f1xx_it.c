/**
 * @file    stm32f1xx_it.c
 * @brief   Cortex-M3 中断服务例程
 *          实现 STM32F103 所有必需的内核异常处理器和飞控板使用的外设中断。
 *
 * @note    SysTick_Handler 的特殊性：
 *          飞控板使用 FreeRTOS，SysTick 作为 RTOS 系统节拍源。
 *          CubeMX 配置中 SysTick 优先服务于 HAL 库的 HAL_IncTick()，
 *          而 FreeRTOS 的 xPortSysTickHandler() 需要手动调用。
 *          因此这里先判断 FreeRTOS 调度器状态，再决定是否调用
 *          xPortSysTickHandler()，最后调用 HAL_IncTick()。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f1xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FreeRTOS.h"
#include "task.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
extern void xPortSysTickHandler(void);
/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M3 Processor Interruption and Exception Handlers          */
/******************************************************************************/

/**
 * @brief  不可屏蔽中断 (NMI) 处理器
 *         NMI 通常由硬件紧急事件触发（如看门狗、VDD 电压下降）。
 *         进入死循环等待系统复位。
 */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
 * @brief  硬件错误 (HardFault) 处理器
 *         当发生不可恢复的错误（如总线错误、MMU 故障、未定义指令）时触发。
 *         进入死循环，供调试器捕获现场。
 */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
 * @brief  内存管理故障 (MemManage) 处理器
 *         Cortex-M3 MPU 保护违规时触发。
 */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
 * @brief  总线故障 (BusFault) 处理器
 *         指令预取或数据访问期间检测到内存访问错误时触发。
 */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
 * @brief  用法错误 (UsageFault) 处理器
 *         执行未定义指令、无效对齐访问或除零操作时触发。
 */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
 * @brief  调试监视器 (DebugMon) 处理器
 *         调试事件（断点、数据监视点）触发时调用。
 *         未使用调试功能时保持为空。
 */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
 * @brief  系统节拍定时器 (SysTick) 中断处理器
 *         此中断同时服务于 FreeRTOS 和 HAL 库：
 *         1. 先检查 FreeRTOS 调度器是否已启动
 *         2. 若已启动，调用 xPortSysTickHandler() 驱动 RTOS 时间片
 *         3. 最后调用 HAL_IncTick() 提供 HAL_Delay() 计时基准
 *
 * @note    FreeRTOS 和 HAL 共享同一个 SysTick 中断的常见做法。
 *          CubeMX 的 SysTick 默认配置为 1ms 周期。
 */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
  /*
   * FreeRTOS 必须在调度器启动后才有自己的 SysTick 处理，
   * 启动前调用 xPortSysTickHandler() 会导致断言失败。
   */
  if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
  {
    xPortSysTickHandler();
  }

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F1xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f1xx.s).                    */
/******************************************************************************/

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

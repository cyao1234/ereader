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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi3;

PCD_HandleTypeDef hpcd_USB_DRD_FS;

/* USER CODE BEGIN PV */

#include "eink.h"

#include <stdint.h>
#include <stdio.h>

#include "lut-opt.h"
#include "peripherals.h"
#include "ports.h"

const static uint8_t Eink_Init_Code[] = {
		// Commands to initialize eink
		// Panel Settings: Reg LUT, BW mode, Scan up, Shift right, Booster on
		0x00, 1, 0x37,
		// Booster soft start / drive strength (Good Display reference values)
		// Stronger booster keeps VDH/VDL from sagging on dense pages
		0x06, 4, 0x17, 0x17, 0x28, 0x17,
		// PLL Clock Frequency
		0x30, 1, 0x06,
		// VCOM and DATA Interval Setting
		// LUT with OLD/NEW
		0x50, 2, 0x21, 0x03,
		// Resolution
		0x61, 4, (HEIGHT / 256), (HEIGHT % 256), (WIDTH / 256), (WIDTH % 256)};

void init_eink(void) {
	// Reset the screen
	funDigitalWrite(RESET, 0);
	Delay_Ms(1);
	funDigitalWrite(RESET, 1);
	Delay_Ms(4);

	send_sequence(Eink_Init_Code, sizeof(Eink_Init_Code));
	wait_busy();

	// Power ON booster
	const uint32_t start = funSysTick32();
	power_on();
	const uint32_t end = funSysTick32();
	printf("Booster power on took %ld\n", end - start);

	setup_lut(DEFAULT_LUT_SETTINGS);

	load_lut(REG_C, BOOT_CLEAR_LUT_C);
	load_lut(REG_KW, BOOT_CLEAR_LUT_KW);

	// Clear screen
	send(0x10);
	set_dc(1);
	// OLD
	for (int i = 0; i < 800 * 480 / 8; ++i) {
		send(0x00);
	}
	set_dc(0);

	send(0x13);
	set_dc(1);
	for (int i = 0; i < 800 * 480 / 8; ++i) {
		send(0xFF);
	}
	set_dc(0);

	refresh();

	// Disable border
	send(0x50);
	set_dc(1);
	send(0xA1);
	send(0x03);
	set_dc(0);
}

void refresh(void) {
	const uint32_t start = funSysTick32();
	send(0x12);
	wait_busy();
	const uint32_t end = funSysTick32();
	printf("Refreshed: %ld\n", end - start);
}

void refresh_no_wait(void) { send(0x12); }

void setup_lut(const uint8_t LUT_SETTINGS[]) {
	// Frame rate
	send(0x30);
	set_dc(1);
	send(LUT_SETTINGS[0] >> 4);
	set_dc(0);

	// End voltage
	send(0x52);
	set_dc(1);
	send((LUT_SETTINGS[0] & 0b1000) | (LUT_SETTINGS[1] >> 6));
	set_dc(0);

	// Power settings
	send(0x01);
	set_dc(1);
	send(0b00111); // Internal DC/DC
	send((LUT_SETTINGS[0] & 0x07) | (0b1 << 4));
	send(LUT_SETTINGS[1] & 0x3F);
	send(LUT_SETTINGS[2] & 0x3F);
	send(LUT_SETTINGS[3] & 0x3F);
	set_dc(0);

	send(0x2A);
	set_dc(1);
	send(LUT_SETTINGS[2] & (0x3 << 6));
	send(LUT_SETTINGS[4]);
	set_dc(0);

	send(0x2B);
	set_dc(1);
	send(0b01);
	send(LUT_SETTINGS[3] & (0x3 << 6));
	send(0); // No KWE[7:0]
	set_dc(0);

	send(0x82);
	set_dc(1);
	send(LUT_SETTINGS[5]); // -1.90 VCOM
	set_dc(0);

	// Clear luts
	for (int i = 0; i < 5; ++i) {
		send(0x20 + i);
		set_dc(1);

		int num = 42;

		if (i != 1) {
			num += 18;
		}

		for (int j = 0; j < num; ++j) {
			send(0);
		}
		set_dc(0);
	}

	// Border LUT is LUTKW (BDV[1:0] = 0b10)

	wait_busy();
}

// One LUT group: 4 phase levels (2 bits each, phase 0 in bits 7:6),
// 4 phase frame counts and a repeat count. Remaining groups are zeroed.
static void load_lut_group(const uint8_t bank, const uint8_t levels,
						   const uint8_t frames[5]) {
	send(bank + 0x20);
	set_dc(1);
	send(levels);
	for (int j = 0; j < 5; ++j) {
		send(frames[j]);
	}

	for (int j = 0; j < 36; ++j) {
		send(0);
	}

	if (bank != REG_WW) {
		for (int j = 0; j < 18; ++j) {
			send(0);
		}
	}
	set_dc(0);
}

// Level bytes: 00 = hold, 01 = drive black, 10 = drive white
void load_draw_luts(void) {
	load_lut_group(REG_C, 0x00, LUT_WB_DELAYS);
	load_lut_group(REG_WW, 0x55, LUT_WB_DELAYS); // Black: all 4 phases
	load_lut_group(REG_KW, 0x50, LUT_WB_DELAYS); // Dark gray: phases 0-1
	load_lut_group(REG_WK, 0x40, LUT_WB_DELAYS); // Light gray: phase 0
	load_lut_group(REG_KK, 0x00, LUT_WB_DELAYS); // White: hold
}

void load_clear_luts(void) {
#if BALANCED_CLEAR
	// Phase 0: short black kick, phase 1: white for the black drive the pixel
	// got when drawn, plus the kick, plus a small white margin. Net drive per
	// flip is FRAMES_WHITE_MARGIN toward white.
#define CLEAR_WHITE(drive) ((drive) + FRAMES_SHAKE + FRAMES_WHITE_MARGIN)
	const uint8_t black[5] = {FRAMES_SHAKE, CLEAR_WHITE(DRIVE_BLACK), 0, 0, 1};
	const uint8_t dgray[5] = {FRAMES_SHAKE, CLEAR_WHITE(DRIVE_DGRAY), 0, 0, 1};
	const uint8_t lgray[5] = {FRAMES_SHAKE, CLEAR_WHITE(DRIVE_LGRAY), 0, 0, 1};
	const uint8_t white[5] = {FRAMES_SHAKE, CLEAR_WHITE(0), 0, 0, 1};
#undef CLEAR_WHITE

	// VCOM LUT spans the longest pixel LUT
	load_lut_group(REG_C, 0x00, black);
	load_lut_group(REG_WW, 0x60, black);
	load_lut_group(REG_KW, 0x60, dgray);
	load_lut_group(REG_WK, 0x60, lgray);
	load_lut_group(REG_KK, 0x60, white);
#else
	load_lut_group(REG_C, 0x00, LUT_BW_DELAYS);
	load_lut_group(REG_WW, 0x0A, LUT_BW_DELAYS);
	load_lut_group(REG_KW, 0x1A, LUT_BW_DELAYS);
	load_lut_group(REG_WK, 0x5A, LUT_BW_DELAYS);
	load_lut_group(REG_KK, 0x42, LUT_BW_DELAYS);
#endif
}

void load_lut(const uint8_t bank, const uint8_t data[]) {
	send(bank + 0x20);
	set_dc(1);
	for (int j = 0; j < 42; ++j) {
		send(data == 0 ? 0 : data[j]);
	}

	// WW and border LUTs are 42 bytes, the others 60
	if (bank != REG_WW && bank != REG_BD) {
		for (int j = 0; j < 18; ++j) {
			send(0);
		}
	}
	set_dc(0);
}

void power_on(void) {
	send(0x04);
	wait_busy();
}

void power_off(void) {
	send(0x02);
	wait_busy();
}

int8_t get_temperature(void) {
	// Enable (optional)
	send(0x41);
	set_dc(1);
	send(0x0);
	set_dc(0);

	// Now really read the value
	send(0x40);
	set_dc(1);

	(void)SPI2->DATAR;

	SPI2->CTLR1 &= ~CTLR1_SPE_Set;
	SPI2->CTLR1 &= ~SPI_CTLR1_BIDIOE;
	SPI2->CTLR1 |= CTLR1_SPE_Set;

	uint8_t buf[2];

	__disable_irq();
	for (int i = 0; i < 2 - 1; ++i) {
		while (!(SPI2->STATR & SPI_STATR_RXNE))
			;
		buf[i] = SPI2->DATAR;
	}
	// Clear last value
	SPI2->CTLR1 &= ~CTLR1_SPE_Set;
	while (!(SPI2->STATR & SPI_STATR_RXNE))
		;
	buf[1] = SPI2->DATAR;
	__enable_irq();

	SPI2->CTLR1 |= SPI_CTLR1_BIDIOE;
	SPI2->CTLR1 |= CTLR1_SPE_Set;

	set_dc(0);

	return buf[0];
}

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USB_PCD_Init(void);
static void MX_SPI1_Init(void);
static void MX_SPI3_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

	/* USER CODE BEGIN 1 */

	/* USER CODE END 1 */

	/* MCU
	 * Configuration--------------------------------------------------------*/

	/* Reset of all peripherals, Initializes the Flash interface and the
	 * Systick. */
	HAL_Init();

	/* USER CODE BEGIN Init */

	/* USER CODE END Init */

	/* Configure the system clock */
	SystemClock_Config();

	/* USER CODE BEGIN SysInit */

	/* USER CODE END SysInit */

	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_USB_PCD_Init();
	MX_SPI1_Init();
	MX_SPI3_Init();
	MX_I2C1_Init();
	/* USER CODE BEGIN 2 */

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */
		/* USER CODE BEGIN 3 */
	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

	/** Configure the main internal regulator output voltage
	 */
	HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType =
			RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_MSI;
	RCC_OscInitStruct.LSIState = RCC_LSI_ON;
	RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_11;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType =
			RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK) {
		Error_Handler();
	}

	/** Enable MSI Auto calibration
	 */
	HAL_RCCEx_EnableMSIPLLMode();
}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C1_Init(void) {

	/* USER CODE BEGIN I2C1_Init 0 */

	/* USER CODE END I2C1_Init 0 */

	/* USER CODE BEGIN I2C1_Init 1 */

	/* USER CODE END I2C1_Init 1 */
	hi2c1.Instance = I2C1;
	hi2c1.Init.Timing = 0x00506682;
	hi2c1.Init.OwnAddress1 = 0;
	hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	hi2c1.Init.OwnAddress2 = 0;
	hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
	hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
	if (HAL_I2C_Init(&hi2c1) != HAL_OK) {
		Error_Handler();
	}

	/** Configure Analogue filter
	 */
	if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) !=
		HAL_OK) {
		Error_Handler();
	}

	/** Configure Digital filter
	 */
	if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN I2C1_Init 2 */

	/* USER CODE END I2C1_Init 2 */
}

/**
 * @brief SPI1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI1_Init(void) {

	/* USER CODE BEGIN SPI1_Init 0 */

	/* USER CODE END SPI1_Init 0 */

	/* USER CODE BEGIN SPI1_Init 1 */

	/* USER CODE END SPI1_Init 1 */
	/* SPI1 parameter configuration*/
	hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_MASTER;
	hspi1.Init.Direction = SPI_DIRECTION_1LINE;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi1.Init.NSS = SPI_NSS_SOFT;
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi1.Init.CRCPolynomial = 7;
	hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
	hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
	if (HAL_SPI_Init(&hspi1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI1_Init 2 */

	/* USER CODE END SPI1_Init 2 */
}

/**
 * @brief SPI3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI3_Init(void) {

	/* USER CODE BEGIN SPI3_Init 0 */

	/* USER CODE END SPI3_Init 0 */

	/* USER CODE BEGIN SPI3_Init 1 */

	/* USER CODE END SPI3_Init 1 */
	/* SPI3 parameter configuration*/
	hspi3.Instance = SPI3;
	hspi3.Init.Mode = SPI_MODE_MASTER;
	hspi3.Init.Direction = SPI_DIRECTION_2LINES;
	hspi3.Init.DataSize = SPI_DATASIZE_4BIT;
	hspi3.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi3.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi3.Init.NSS = SPI_NSS_HARD_OUTPUT;
	hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi3.Init.CRCPolynomial = 7;
	hspi3.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
	hspi3.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
	if (HAL_SPI_Init(&hspi3) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI3_Init 2 */

	/* USER CODE END SPI3_Init 2 */
}

/**
 * @brief USB Initialization Function
 * @param None
 * @retval None
 */
static void MX_USB_PCD_Init(void) {

	/* USER CODE BEGIN USB_Init 0 */

	/* USER CODE END USB_Init 0 */

	/* USER CODE BEGIN USB_Init 1 */

	/* USER CODE END USB_Init 1 */
	hpcd_USB_DRD_FS.Instance = USB_DRD_FS;
	hpcd_USB_DRD_FS.Init.dev_endpoints = 8;
	hpcd_USB_DRD_FS.Init.speed = USBD_FS_SPEED;
	hpcd_USB_DRD_FS.Init.phy_itface = PCD_PHY_EMBEDDED;
	hpcd_USB_DRD_FS.Init.Sof_enable = DISABLE;
	hpcd_USB_DRD_FS.Init.low_power_enable = DISABLE;
	hpcd_USB_DRD_FS.Init.lpm_enable = DISABLE;
	hpcd_USB_DRD_FS.Init.battery_charging_enable = DISABLE;
	if (HAL_PCD_Init(&hpcd_USB_DRD_FS) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USB_Init 2 */

	/* USER CODE END USB_Init 2 */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	/* USER CODE BEGIN MX_GPIO_Init_1 */

	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOA, DC_Pin | EINK_PWR_Pin | SD_PWR_Pin | TRES_Pin,
					  GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(RESs_GPIO_Port, RESs_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pins : PF2 PF3 */
	GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	/*Configure GPIO pin : DC_Pin */
	GPIO_InitStruct.Pin = DC_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(DC_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : SD_DET_Pin */
	GPIO_InitStruct.Pin = SD_DET_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(SD_DET_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : BUSY_Pin */
	GPIO_InitStruct.Pin = BUSY_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(BUSY_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : RESs_Pin */
	GPIO_InitStruct.Pin = RESs_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RESs_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pins : EINK_PWR_Pin SD_PWR_Pin TRES_Pin */
	GPIO_InitStruct.Pin = EINK_PWR_Pin | SD_PWR_Pin | TRES_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* USER CODE BEGIN MX_GPIO_Init_2 */

	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state
	 */
	__disable_irq();
	while (1) {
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
void assert_failed(uint8_t* file, uint32_t line) {
	/* USER CODE BEGIN 6 */
	/* User can add his own implementation to report the file name and line
	   number, ex: printf("Wrong parameters value: file %s on line %d\r\n",
	   file, line) */
	/* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/*
 *                       ***NOT***
 *Bu fonksiyon, CMSIS DSP kütüphanesi kullanılarak üretilen sinüsün Fast Fourier Transform(FFT) alır, frekans spektrumunu çıkartıp,
 *en güçlü frekans bileşenini bulmakta ve bu bileşenin frekansını hesaplamaktadır.
 *FFT sonucu hamdır, FFT_SIZE’a bölerek ölçeklenir.
 *Reel sinyalde negatif frekanslar atıldığı için DC dışındaki tüm frekanslar 2 ile çarpılarak gerçek genlik elde edilmektedir.
 *
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "arm_math.h"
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

/* USER CODE BEGIN PV */

#define FFT_SIZE 4096                   //Anlamlı FFT noktası sayısı = FFT_SIZE / 2 | benzersiz frekans sayısı = 2048
float32_t fft_in[FFT_SIZE];				//Zaman sinyali
float32_t fft_out[FFT_SIZE];			//FFT sonucu(kompleks, paketli)
float32_t fft_out_abs[FFT_SIZE/2];		//Genlik(|X|)
float32_t fft_out_abs_norm[FFT_SIZE/2]; //FFT sonucu elde edilen genlik spektrumunun normalize edilmiş(ölçeklenmiş) halini tutmaktadır.
arm_rfft_fast_instance_f32 rfft_f32;    //Giriş: reel sinyal, Çıkış: kompleks FFT ama özel paketlenmiş formattadır.

//fft_out[0] = DC (0 Hz)
//fft_out[1] = Nyquist (fs/2)
//fft_out[2] = Re(1)
//fft_out[3] = Im(1)
//fft_out[4] = Re(2)
//fft_out[5] = Im(2)
//...
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

float32_t take_fft(unsigned int fs, unsigned char amp, unsigned int freq);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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

  arm_rfft_fast_init_f32(&rfft_f32, FFT_SIZE);    //FFT başlatır. FFT algoritmasının iç yapısını hazırlar.

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  take_fft(1000, 5, 100);
	  HAL_Delay(100);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

float32_t take_fft(unsigned int fs, unsigned char amp, unsigned int freq)  //fs = örnekleme frekansı, amp = sinüs genliği, freq = sinüsün frekansı
{
	uint32_t i;
	float32_t f_step, max_Value;                                      //max_Value = en büyük spektrum genliği, f_step = FFT’de bir bin kaç Hz?
	uint32_t max_index;

	f_step = (float32_t)fs / (float32_t)FFT_SIZE;                     //Frekans eksenini dilimlere(bin) böler.
	for (i = 0; i < FFT_SIZE; i++)
	{
		fft_in[i] = amp*((float32_t)sin(2.0f*PI*freq*(float32_t)i/(float32_t)fs));   //FFT’ye girecek FFT_SIZE adet örnekten oluşan
																					 //saf bir sinüs elde ettim.
	}


	arm_rfft_fast_f32(&rfft_f32, fft_in, fft_out, 0); //Zaman domenindeki fft_in[] frekans domenine çevirir. Sonuç kompleks FFT olarak fft_out[] içine yazılır.
	arm_cmplx_mag_f32(fft_out, fft_out_abs, FFT_SIZE/2); //Kompleks -> genlik, anlamlı frekanslar sadece ilk yarıdır.


	fft_out_abs_norm[0] = fft_out_abs[0] / (float32_t)FFT_SIZE;     //(DC, 0 Hz) DC’nin negatif frekans karşılığı yok bu yüzden 2 ilel çarpmıyoruz.
	for(i = 1; i < FFT_SIZE/2; i++)                                 //Döngüyü i = 1’den başlattığımız için DC’yi ezmiyoruz.
	{
		fft_out_abs_norm[i] = (2.0f*fft_out_abs[i]) / (float32_t)FFT_SIZE;   //FFT genliği FFT_SIZE ile ölçeklenir.
												    //Negatif frekanslar atıldığı için 2 ile çarpılır. Böylece gerçek sinüs genliğine yaklaşırız.
	}

	arm_max_f32(fft_out_abs_norm, FFT_SIZE/2, &max_Value, &max_index);  //En baskın frekansı bulmak için olan fonksiyondur.
	float32_t frequency = max_index * f_step;                         //FFT’den frekans ölçümü sonucudur.

	return frequency;
}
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

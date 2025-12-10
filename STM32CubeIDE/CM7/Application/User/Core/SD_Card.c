/*
 * SD_Card.c
 *
 *  Created on: 10 May 2023
 *      Author: James
 */

#include "main.h"
#include "SD_Card.h"
#include "fatfs.h"
#include "string.h"
#include "stdio.h"

extern SD_HandleTypeDef hsd1;

int SD_Present=0;
int SD_Mounted=0;
int SD_Counter=0;

extern float settings[12];  // Global float array to hold the settings

//#define File_LEN 20

//extern char FILE_NAME[14];


FRESULT res; /* FatFs function common result code */
uint32_t byteswritten, bytesread; /* File write/read counts */
uint8_t wtext[] = "MicroSD Card is working....."; /* File write buffer */
uint8_t rtext[_MAX_SS];/* File read buffer */

//void SD_Detect()
//{
//	if (BSP_SD_IsDetected() ==SD_PRESENT)
//  {
//
//	  HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, GPIO_PIN_RESET);
//	  SD_Present=1;
//	  if (SD_Mounted==0)
//			  {
//		  	  SCB_DisableDCache();
//		  	  if(f_mount(&SDFatFS, (TCHAR const*)SDPath, 0) != FR_OK)
//		  	  	  {
//		  		  Error_Handler();
//		  	       }
//		  	               	   SCB_EnableDCache();
//		  	               	   SD_Mounted=1;
//		  	           	}
//			  }
//
//	else
//	{
//		HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, GPIO_PIN_SET);
//		SD_Present=0;
//		SD_Mounted=0;
//	}
//}



void SD_Detect()
{
    if (BSP_SD_IsDetected() == SD_PRESENT)
    {
      //  HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, GPIO_PIN_RESET);
        SD_Present = 1;

        if (SD_Mounted == 0)
        {
            SCB_DisableDCache();

            // Initialize the SD card
            if (BSP_SD_Init() != MSD_OK)
            {
                // SD card initialization failed
                Error_Handler();
            }

            // Mount the filesystem
            FRESULT res = f_mount(&SDFatFS, (TCHAR const*)SDPath, 1);
            if (res != FR_OK)
            {
                // Handle specific error codes if needed
                Error_Handler();
            }

            SCB_EnableDCache();
            SD_Mounted = 1;
        }
    }
    else
    {
    //    HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, GPIO_PIN_SET);
        SD_Present = 0;
        SD_Mounted = 0;
    }
}


void SD_Mount()
{
	  if (SD_Present==1)
	  {
		if(f_mount(&SDFatFS, (TCHAR const*)SDPath, 0) != FR_OK)
	  	  	  {
	  	  		  Error_Handler();
	  	  	  }
	  }
}

void SD_Test()
{
	  if (SD_Mounted==1)  // SDIO CLOCK must be reduced for some cards.  4 was choosen and works well
	  {
		  SCB_DisableDCache();

				  	            	 if(f_open(&SDFile, "STM321.TXT", FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
		  {
				  	                   Error_Handler();
				  	               }
				  	               else
				  	               	   {
				  	            	   	   res = f_write(&SDFile, wtext, strlen((char *)wtext), (void *)&byteswritten);
				  	            	   	   if((byteswritten == 0) || (res != FR_OK))
				  	            	   	   {
				  	            	   		   Error_Handler();
				  	            	   	   }
				  	            	   	   else
				  	            	   	   {
		  		  	                       f_close(&SDFile);
				  	            	   	   }
				  	               	   }
		  		  	       f_mount(&SDFatFS, (TCHAR const*)NULL, 0);
		 SCB_EnableDCache();
		 SD_Counter++;
	  }
}

void SD_Format()
{

	if (SD_Mounted==1)  // SDIO CLOCK must be reduced for some cards.  4 was choosen and works well
	{
		SCB_DisableDCache();


//	    if(f_mount(&SDFatFS, (TCHAR const*)SDPath, 0) != FR_OK)
//	    {
//	        Error_Handler();
//	    }
//	    else
//	    {

		 if(f_mkfs((TCHAR const*)SDPath, FM_FAT, 16 * 1024, rtext, sizeof(rtext))!= FR_OK);
	 //       if(f_mkfs((TCHAR const*)SDPath, FM_ANY, 0, rtext, sizeof(rtext)) != FR_OK)
	        {
	            Error_Handler();
	        }
//	        else
//	        {
//	            //Open file for writing (Create)
//	            if(f_open(&SDFile, "STM32.TXT", FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
//	            {
//	                Error_Handler();
//	            }
//	            else
//	            {
//
//
//
//	                //Write to the text file
//	                res = f_write(&SDFile, wtext, strlen((char *)wtext), (void *)&byteswritten);
//	                if((byteswritten == 0) || (res != FR_OK))
//	                {
//	                    Error_Handler();
//	                }
//	                else
//	                {
//
//
//
//	                    f_close(&SDFile);
//	                }
//	            }
//	        }
//	    }
//	    f_mount(&SDFatFS, (TCHAR const*)NULL, 0);



//		if(f_mkfs((TCHAR const*)SDPath, FM_ANY, 0, rtext, sizeof(rtext)) != FR_OK)
//		{
//			Error_Handler();
//		}
		SCB_EnableDCache();
	}
}


//void SD_New_File(const char* FILE_NAME)
//{
//    if (SD_Mounted == 1)
//    {
//        SCB_DisableDCache();
//        if (f_open(&SDFile, (const TCHAR*)FILE_NAME, FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
//        {
//            Error_Handler();
//        }
//        else
//        {
//            res = f_write(&SDFile, wtext, strlen((char *)wtext), (void *)&byteswritten);
//            if ((byteswritten == 0) || (res != FR_OK))
//            {
//                Error_Handler();
//            }
//            else
//            {
//                f_close(&SDFile);
//            }
//        }
//        f_mount(&SDFatFS, NULL, 0);
//        SCB_EnableDCache();
//        SD_Counter++;
//    }
//}

void saveSettings(void)
{
    if (SD_Mounted == 1)  // SDIO CLOCK must be reduced for some cards. 4MHz was chosen and works well.
    {
        SCB_DisableDCache();

        FRESULT res;
        UINT byteswritten;
        char buffer[256];  // Buffer for formatted float string

        // Format the settings into a CSV line
        snprintf(buffer, sizeof(buffer),
                 "%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f",
                 settings[0], settings[1], settings[2], settings[3],
                 settings[4], settings[5], settings[6], settings[7],
                 settings[8], settings[9], settings[10], settings[11]);

        // Open the file (create if not exists, overwrite if it does)
        res = f_open(&SDFile, "setting.CSV", FA_CREATE_ALWAYS | FA_WRITE);
        if (res != FR_OK)
        {
            Error_Handler();
        }
        else
        {
            res = f_write(&SDFile, buffer, strlen(buffer), (void *)&byteswritten);
            if ((byteswritten == 0) || (res != FR_OK))
            {
                Error_Handler();
            }
            else
            {
                f_close(&SDFile);
            }
        }

        f_mount(&SDFatFS, (TCHAR const*)NULL, 0);
        SCB_EnableDCache();
        SD_Counter++;
    }
}

void restoreSettings(void)
{
    if (SD_Mounted == 1)  // SDIO CLOCK must be reduced for some cards. 4MHz was chosen and works well.
    {
        SCB_DisableDCache();

        FRESULT res;
        UINT bytesread;
        char buffer[256];
        char *token;
        int i = 0;

        if (f_open(&SDFile, "setting.CSV", FA_READ) != FR_OK)
        {
            Error_Handler();
        }
        else
        {
            res = f_read(&SDFile, buffer, sizeof(buffer)-1, &bytesread);
            if ((bytesread == 0) || (res != FR_OK))
            {
                Error_Handler();
            }
            else
            {
                buffer[bytesread] = '\0';  // Null-terminate

                // Parse the CSV float values
                token = strtok(buffer, ",\n\r");
                while (token != NULL && i < 12)
                {
                    settings[i++] = strtof(token, NULL);
                    token = strtok(NULL, ",\n\r");
                }

                if (i != 12)
                {
                    Error_Handler();  // Not enough floats read
                }
            }

            f_close(&SDFile);
        }

        f_mount(&SDFatFS, (TCHAR const*)NULL, 0);
        SCB_EnableDCache();
        SD_Counter++;
    }
}





void SD_New_File(const char* FILE_NAME, const float* values, size_t num_values)
{
    if (SD_Mounted == 1)
    {
        SCB_DisableDCache();

        // Open the file for writing
        if (f_open(&SDFile, FILE_NAME, FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
        {
            Error_Handler();
        }
        else
        {
            // Write each float value to the file as text
            for (size_t i = 0; i < num_values; ++i)
            {
                char buffer[32];
                int length = snprintf(buffer, sizeof(buffer), "%f\n", values[i]);
                UINT bytes_written;

                if (length > 0)
                {
                    FRESULT res = f_write(&SDFile, buffer, length, &bytes_written);
                    if (res != FR_OK || bytes_written != length)
                    {
                        f_close(&SDFile);
                        Error_Handler();
                    }
                }
                else
                {
                    f_close(&SDFile);
                    Error_Handler(); // snprintf failed
                }
            }

            // Close the file after writing
            f_close(&SDFile);
        }

        // Unmount the filesystem
        f_mount(&SDFatFS, NULL, 0);
        SCB_EnableDCache();
        SD_Counter++;
    }
}

int GetFilenames(char filenames[][14], int max_files)
{
	 SCB_DisableDCache();

	FILINFO fno;
    DIR dir;
    int file_count = 0;
    FRESULT res;

    res = f_opendir(&dir, "/");
    if (res != FR_OK)
    {
        return -1; // Error opening directory
    }

    while (file_count < max_files)
    {
        res = f_readdir(&dir, &fno);
        if (res != FR_OK || fno.fname[0] == 0)
        {
            break; // End of directory or error
        }
        if (fno.fattrib & AM_DIR)
        {
            continue; // Skip directories
        }

        // Copy filename to the array
        strncpy(filenames[file_count], fno.fname, 14);
        filenames[file_count][14] = '\0'; // Ensure null-termination
        file_count++;
    }

    f_closedir(&dir);
    return file_count; // Return the number of files found
    SCB_EnableDCache();
}


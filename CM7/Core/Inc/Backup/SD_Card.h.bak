#ifndef APPLICATION_USER_CORE_SD_CARD_H_
#define APPLICATION_USER_CORE_SD_CARD_H_

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

void SD_Detect(void); // Detects SD card
void SD_Mount(void);  // Mounts SD card if present
void SD_Format(void);
void SD_New_File(const char* FILE_NAME, const float* values, size_t num_values);
void SD_Test(void);
int GetFilenames(char filenames[][14], int max_files);
void saveSettings(void);
void restoreSettings(void);

#ifdef __cplusplus
}
#endif

#endif /* APPLICATION_USER_CORE_SD_CARD_H_ */

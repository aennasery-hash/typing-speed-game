#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

bool Audio_Init(void);
void Audio_PlaySubmit(void);
void Audio_PlayFinish(void);
void Audio_Shutdown(void);

#endif

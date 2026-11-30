#include <nitro/os.h>

#define OSi_TICK_TIMERCONTROL  (REG_OS_TM0CNT_H_E_MASK | REG_OS_TM0CNT_H_I_MASK | OS_TIMER_PRESCALER_64)
#define OSi_TICK_TIMER         OS_TIMER_0
#define OSi_TICK_IE_TIMER      OS_IE_TIMER0

static u16 OSi_UseTick = FALSE;
vu64 OSi_TickCounter;
BOOL OSi_NeedResetTimer = FALSE;

extern u16 OSi_IsTimerReserved(int timerNum);
extern void OSi_SetTimerReserved(int timerNum);
static void OSi_CountUpTick(void);
u32 OSi_GetTick_noProfile(void);

void OS_InitTick (void)
{
    if (!OSi_UseTick) {
        OSi_UseTick = TRUE;

        SDK_ASSERT(!OSi_IsTimerReserved(OSi_TICK_TIMER));
        OSi_SetTimerReserved(OSi_TICK_TIMER);

        OSi_TickCounter = 0;
        OS_SetTimerControl(OSi_TICK_TIMER, 0);
        OS_SetTimerCount((OSTimer)OSi_TICK_TIMER, (u16)0);
        OS_SetTimerControl(OSi_TICK_TIMER, (u16)OSi_TICK_TIMERCONTROL);

        OS_SetIrqFunction(OSi_TICK_IE_TIMER, OSi_CountUpTick);

        (void)OS_EnableIrqMask(OSi_TICK_IE_TIMER);

        OSi_NeedResetTimer = FALSE;
    }
}

BOOL OS_IsTickAvailable (void)
{
    return OSi_UseTick;
}

static void OSi_CountUpTick (void)
{
    OSi_TickCounter++;

    if (OSi_NeedResetTimer) {
        OS_SetTimerControl(OSi_TICK_TIMER, 0);
        OS_SetTimerCount((OSTimer)OSi_TICK_TIMER, (u16)0);
        OS_SetTimerControl(OSi_TICK_TIMER, (u16)OSi_TICK_TIMERCONTROL);

        OSi_NeedResetTimer = FALSE;
    }

    OSi_EnterTimerCallback(OSi_TICK_TIMER, (void (*)(void *)) OSi_CountUpTick, 0);
}

#if SDK_VERSION_MAJOR == 5
#ifdef SDK_ARM7
#ifdef SDK_TWL
extern u32 MIC_GetDelayIF(void);
#endif
#endif
#endif

OSTick OS_GetTick (void)
{
    vu16 countL;
    vu64 countH;

    OSIntrMode prev = OS_DisableInterrupts();
    SDK_ASSERT(OSi_UseTick);

    #ifdef SDK_PORT
    #ifdef SDK_BUILD_ORBIS
    u64 milliseconds = SDL_GetTicks();
    #else
    u64 milliseconds = SDL_GetTicks64();
    #endif
    return ((OSTick)( ((OS_SYSTEM_CLOCK/1000) * (u64)(milliseconds)) / 64 ));
    #else
    countL = *(REGType16 *)((u32)REG_TM0CNT_L_ADDR + OSi_TICK_TIMER * 4);
    countH = OSi_TickCounter & 0xffffffffffffULL;

    #if SDK_VERSION_MAJOR == 4
    if (reg_OS_IF & OSi_TICK_IE_TIMER && !(countL & 0x8000)) 
    #elif SDK_VERSION_MAJOR == 5
#ifdef SDK_ARM7
#ifdef SDK_TWL
  if (((reg_OS_IF | MIC_GetDelayIF()) & OSi_TICK_IE_TIMER) &&
      !(countL & 0x8000))
#else
  if (reg_OS_IF & OSi_TICK_IE_TIMER && !(countL & 0x8000))
#endif
#else
  if (reg_OS_IF & OSi_TICK_IE_TIMER && !(countL & 0x8000))
#endif
#endif /* SDK_VERSION_MAJOR */
    {
        countH++;
    }

    (void)OS_RestoreInterrupts(prev);

    return (countH << 16) | countL;
    #endif
}

#pragma profile off

u32 OSi_GetTick_noProfile (void)
{
    vu16 countL;
    vu16 countH;

    OSIntrMode prev = OS_DisableInterrupts();
    SDK_ASSERT(OSi_UseTick);

    countL = *(REGType16 *)((u32)REG_TM0CNT_L_ADDR + OSi_TICK_TIMER * 4);
    countH = (u16)OSi_TickCounter;

    if (reg_OS_IF & OSi_TICK_IE_TIMER && !(countL & 0x8000)) {
        countH++;
    }

    (void)OS_RestoreInterrupts(prev);

    return (u32)(countH << 16) | countL;
}

#pragma profile reset

u16 OS_GetTickLo (void)
{
    SDK_ASSERT(OSi_UseTick);
    #ifdef SDK_PORT
    return *(REGType16 *)(REG_TM0CNT_L_ADDR + OSi_TICK_TIMER * 4);
    #else
    return *(REGType16 *)((u32)REG_TM0CNT_L_ADDR + OSi_TICK_TIMER * 4);
    #endif
}

void OS_SetTick (OSTick count)
{
    OSIntrMode prev;

    SDK_ASSERT(OSi_UseTick);
    prev = OS_DisableInterrupts();

    reg_OS_IF = OSi_TICK_IE_TIMER;

    OSi_NeedResetTimer = TRUE;
    OSi_TickCounter = (u64)(count >> 16);

    OS_SetTimerControl(OSi_TICK_TIMER, 0);
    OS_SetTimerCount((OSTimer)OSi_TICK_TIMER, (u16)(count & 0xffff));
    OS_SetTimerControl(OSi_TICK_TIMER, (u16)OSi_TICK_TIMERCONTROL);

    (void)OS_RestoreInterrupts(prev);
}

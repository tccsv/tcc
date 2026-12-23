#include <TCC/TCC_money.h>
#include <TCC/TCC_STS.h>
//#include <TCC/TCC_compute_shader.h>

//для printf
#include <stdio.h>

// //для таймера
#include <TCC/utils/TCC_timer.h>

int main(void)
{
	//test();
	size_t initLength = 100000000;
	TCC_MoneyNotes * moneyNotes;
	if (TCC_moneyNotesCreate(&moneyNotes, initLength) != TCC_ERROR_MISSING)
	{
		fprintf(stderr, "Not enough memory for %zu notes\n", initLength);
		return 1;
	}
	TCC_moneyNotesLoadTmp(moneyNotes);
	SDL_Init(SDL_INIT_TIMER);
	// Счётчик производительности, а не SDL_GetTicks (мс): TCC_TIMER_getDiffUS делит на его частоту
	TCC_TIMER_Time startTime = TCC_TIMER_getTime();
	TCC_Money res = TCC_STSprofitsTax(moneyNotes, 2000);
	TCC_TIMER_Time endTime = TCC_TIMER_getTime();
	printf("\n res: %llu\n", res);
	TCC_moneyNotesDel(&moneyNotes);
	printf("\n eff: %llu\n", TCC_TIMER_getDiffUS(startTime, endTime));
	SDL_Quit();

	return 0;
}
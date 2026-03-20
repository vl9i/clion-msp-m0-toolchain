#include "ti_msp_dl_config.h"

int main(void)
{
	SYSCFG_DL_init();
	DL_GPIO_setPins(GPIO_HEADER_PORT, GPIO_HEADER_LED_PIN);
	while (1)
	{
		delay_cycles(CPUCLK_FREQ / 4);
		DL_GPIO_togglePins(GPIO_HEADER_PORT, GPIO_HEADER_LED_PIN);
	}
}

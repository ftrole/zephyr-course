#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int scratch_frdm_mcxn236_init(void)
{
	printk("Hello from scratch_frdm_mcxn236 board initialization!\n");
	printk("Board Initialized!\n");
	return 0;
}

SYS_INIT(scratch_frdm_mcxn236_init, APPLICATION, 0);

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>

DECLARE_TASKLET(my_tasklet, NULL);

static void tasklet_handler(unsigned long data)
{
    printk(KERN_INFO "imitation_softirq: Задание tasklet выполнено после активации!\n");
}

static int __init ex_softirq_init(void)
{
    tasklet_init(&my_tasklet, tasklet_handler, 0);

    tasklet_schedule(&my_tasklet);

    printk(KERN_INFO "imitation_softirq: Модуль загружен. Задание tasklet запланировано (имитация softirq).\n");
    return 0;
}

static void __exit ex_softirq_exit(void)
{
    tasklet_kill(&my_tasklet);

    printk(KERN_INFO "imitation_softirq: Модуль выгружен.\n");
}

module_init(ex_softirq_init);
module_exit(ex_softirq_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Anton Zubin");
MODULE_DESCRIPTION("Имитация softirq с использованием tasklet.");

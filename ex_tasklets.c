#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>

DECLARE_TASKLET(my_tasklet, NULL);

static void tasklet_handler(unsigned long data)
{
    printk(KERN_INFO "tasklets: Задание tasklet выполнено с данными: %lu\n", data);
}

static int __init ex_tasklets_init(void)
{
    tasklet_init(&my_tasklet, tasklet_handler, 0x1234);

    tasklet_schedule(&my_tasklet);

    printk(KERN_INFO "tasklets: Модуль загружен. Задание tasklet запланировано.\n");
    return 0;
}

static void __exit ex_tasklets_exit(void)
{
    tasklet_kill(&my_tasklet);

    printk(KERN_INFO "tasklets: Модуль выгружен.\n");
}

module_init(ex_tasklets_init);
module_exit(ex_tasklets_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Anton Zubin");
MODULE_DESCRIPTION("Пример использования tasklets.");

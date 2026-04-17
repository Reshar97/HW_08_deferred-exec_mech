#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/workqueue.h>

static struct workqueue_struct *my_wq;
static DECLARE_WORK(my_work, NULL);

static void work_handler(struct work_struct *work)
{
    printk(KERN_INFO "workqueue: Задание workqueue выполнено!\n");
}

static int __init ex_workqueue_init(void)
{
    my_wq = create_singlethread_workqueue("my_wq");
    if (!my_wq) {
        printk(KERN_ERR "workqueue: Ошибка при создании workqueue\n");
        return -ENOMEM;
    }

    INIT_WORK(&my_work, work_handler);
    queue_work(my_wq, &my_work);

    printk(KERN_INFO "workqueue: Модуль загружен. Задание workqueue запланировано.\n");
    return 0;
}

static void __exit ex_workqueue_exit(void)
{
    flush_workqueue(my_wq);
    destroy_workqueue(my_wq);

    printk(KERN_INFO "workqueue: Модуль выгружен.\n");
}

module_init(ex_workqueue_init);
module_exit(ex_workqueue_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Anton Zubin");
MODULE_DESCRIPTION("Пример использования workqueue.");

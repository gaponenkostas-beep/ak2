// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Stanislav Haponenko <gaponenkostas@gmail.com>");
MODULE_DESCRIPTION("Lab 5: Module hello1 (list management and time measurement)");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_entry {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(hello_list);

void print_hello(void)
{
	struct hello_entry *entry;

	entry = kmalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		pr_err("hello1: Failed to allocate memory for list entry\n");
		return;
	}

	entry->time_before = ktime_get();
	pr_info("Hello, world!\n");
	entry->time_after = ktime_get();

	list_add_tail(&entry->list, &hello_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: Module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_entry *entry, *tmp;
	s64 delta_ns;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		delta_ns = ktime_to_ns(ktime_sub(entry->time_after, entry->time_before));
		pr_info("hello1: Print duration = %lld ns\n", delta_ns);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("hello1: Module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);

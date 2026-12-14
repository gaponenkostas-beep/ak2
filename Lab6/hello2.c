// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/bug.h>
#include "hello1.h"

MODULE_AUTHOR("Stanislav Haponenko <gaponenkostas@gmail.com>");
MODULE_DESCRIPTION("Lab 6: Module hello2 (BUG_ON parameter check)");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print 'Hello, world!' (default=1)");

static int __init hello2_init(void)
{
	unsigned int i;

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello2: Warning! count is %u (0 or between 5 and 10)\n", count);

	BUG_ON(count > 10);

	for (i = 0; i < count; i++)
		print_hello();

	pr_info("hello2: Module loaded with count=%u\n", count);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: Module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

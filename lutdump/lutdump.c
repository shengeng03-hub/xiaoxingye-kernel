// SPDX-License-Identifier: GPL-2.0
/*
 * ruyi_lutdump: read-only EPSS LUT dump for Xiaomi MIX Flip (ruyi).
 * Ioremaps the four EPSS freq-domain register blocks (from FDT:
 * 0x17d91000/0x17d92000/0x17d93000/0x17d94000, 0x1000 each) and exposes
 * a hex dump via /proc/ruyi_lutdump. Performs no writes to hardware.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#define DOMAIN_COUNT 4
#define DOMAIN_SIZE 0x1000

static const phys_addr_t domain_base[DOMAIN_COUNT] = {
	0x17d91000, 0x17d92000, 0x17d93000, 0x17d94000,
};

static void __iomem *domain_io[DOMAIN_COUNT];

static int lutdump_show(struct seq_file *m, void *v)
{
	int d, i;

	for (d = 0; d < DOMAIN_COUNT; d++) {
		seq_printf(m, "DOMAIN %d base 0x%llx\n", d,
			   (unsigned long long)domain_base[d]);
		if (!domain_io[d]) {
			seq_puts(m, "  ioremap failed\n");
			continue;
		}
		for (i = 0; i < DOMAIN_SIZE; i += 16) {
			seq_printf(m, "%04x: %08x %08x %08x %08x\n", i,
				   readl(domain_io[d] + i),
				   readl(domain_io[d] + i + 4),
				   readl(domain_io[d] + i + 8),
				   readl(domain_io[d] + i + 12));
		}
	}
	return 0;
}

static int lutdump_open(struct inode *inode, struct file *file)
{
	return single_open(file, lutdump_show, NULL);
}

static const struct proc_ops lutdump_ops = {
	.proc_open = lutdump_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init lutdump_init(void)
{
	int d;

	for (d = 0; d < DOMAIN_COUNT; d++)
		domain_io[d] = ioremap(domain_base[d], DOMAIN_SIZE);
	proc_create("ruyi_lutdump", 0444, NULL, &lutdump_ops);
	pr_info("ruyi_lutdump: loaded, read /proc/ruyi_lutdump\n");
	return 0;
}

static void __exit lutdump_exit(void)
{
	int d;

	remove_proc_entry("ruyi_lutdump", NULL);
	for (d = 0; d < DOMAIN_COUNT; d++)
		if (domain_io[d])
			iounmap(domain_io[d]);
}

module_init(lutdump_init);
module_exit(lutdump_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Read-only EPSS LUT dump for ruyi");

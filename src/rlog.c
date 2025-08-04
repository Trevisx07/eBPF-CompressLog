#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/bpf.h>
#include <linux/btf.h>
#include <linux/bpf_verifier.h>
#include <linux/rculist.h>
#include <linux/debugfs.h>
#include <linux/kfifo.h>

#define RLOG_DEVNAME "rlog"
#define RLOG_BUFFER_ORDER 8

static dev_t rlog_devt;
static struct cdev rlog_cdev;
static DEFINE_KFIFO(rlog_fifo, char, 1 << RLOG_BUFFER_ORDER);

static ssize_t rlog_write(struct file *f, const char __user *ubuf, size_t len, loff_t *off)
{
    char buf[256];
    size_t copy = min(len, sizeof(buf));

    if (copy_from_user(buf, ubuf, copy))
        return -EFAULT;

    kfifo_in(&rlog_fifo, buf, copy);
    return copy;
}

static ssize_t rlog_read(struct file *f, char __user *ubuf, size_t len, loff_t *off)
{
    char buf[256];
    unsigned int copied;
    int ret;

    ret = kfifo_out(&rlog_fifo, buf, min(len, sizeof(buf)));
    if (!ret)
        return 0;

    copied = ret;
    if (copy_to_user(ubuf, buf, copied))
        return -EFAULT;

    return copied;
}

static const struct file_operations rlog_fops = {
    .owner = THIS_MODULE,
    .read  = rlog_read,
    .write = rlog_write,
    .llseek = no_llseek,
};

static int __init rlog_init(void)
{
    int rc;

    rc = alloc_chrdev_region(&rlog_devt, 0, 1, RLOG_DEVNAME);
    if (rc)
        return rc;

    cdev_init(&rlog_cdev, &rlog_fops);
    rc = cdev_add(&rlog_cdev, rlog_devt, 1);
    if (rc)
        goto unregister;

    return 0;

unregister:
    unregister_chrdev_region(rlog_devt, 1);
    return rc;
}

static void __exit rlog_exit(void)
{
    cdev_del(&rlog_cdev);
    unregister_chrdev_region(rlog_devt, 1);
}

module_init(rlog_init);
module_exit(rlog_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("eBPF-CompressLog Kernel Module");
/*
 * /dev/disp Adapter - Compatibility layer for traditional DISP ioctl
 * 
 * This kernel module creates a /dev/disp character device, providing
 * a compatible interface for applications expecting traditional Allwinner
 * DISP interfaces (e.g., fbturbo).
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include "disp_types.h"

#define DISP_ADAPTER_MAJOR 0  /* 动态分配 */
#define DISP_ADAPTER_MINOR 0
#define DISP_ADAPTER_NAME "disp_adapter"
#define DEVICE_NAME "disp"
#define CLASS_NAME "disp_adapter"

/* DISP ioctl command definitions (from sunxi_display2.h) */
#define DISP_LAYER_GET_CONFIG 0x48
#define DISP_LAYER_SET_CONFIG 0x47
#define DISP_LAYER_ENABLE 0x40
#define DISP_LAYER_DISABLE 0x41

/* Module parameters */
static int major = DISP_ADAPTER_MAJOR;
module_param(major, int, S_IRUGO);
MODULE_PARM_DESC(major, "Major device number");

/* Device structures */
static struct class *disp_adapter_class = NULL;
static struct device *disp_adapter_device = NULL;
static struct cdev disp_adapter_cdev;
static dev_t dev_num;

/* TODO: DRM device integration */
/* static struct drm_device *drm_dev = NULL; */

/* Device open count */
static int open_count = 0;
static DEFINE_MUTEX(open_mutex);

/*
 * Open device
 */
static int disp_adapter_open(struct inode *inode, struct file *file)
{
    mutex_lock(&open_mutex);
    open_count++;
    mutex_unlock(&open_mutex);
    
    pr_info("disp_adapter: device opened by PID %d (count: %d)\n", 
            current->pid, open_count);
    return 0;
}

/*
 * Close device
 */
static int disp_adapter_release(struct inode *inode, struct file *file)
{
    mutex_lock(&open_mutex);
    open_count--;
    mutex_unlock(&open_mutex);
    
    pr_info("disp_adapter: device closed (count: %d)\n", open_count);
    return 0;
}

/*
 * DISP_LAYER_GET_CONFIG handler
 * Parameters: arg[0] = screen_id, arg[1] = layer_id, arg[2] = &config
 */
static long disp_layer_get_config(unsigned long arg)
{
    unsigned long user_arg[3];
    struct disp_layer_info *user_info;
    struct disp_layer_info info;
    
    pr_debug("disp_adapter: DISP_LAYER_GET_CONFIG: copying args from 0x%lx\n", arg);
    
    /* Copy arguments from userspace */
    if (copy_from_user(user_arg, (void __user *)arg, sizeof(user_arg))) {
        pr_err("disp_adapter: DISP_LAYER_GET_CONFIG: copy_from_user failed\n");
        return -EFAULT;
    }
    
    pr_debug("disp_adapter: DISP_LAYER_GET_CONFIG: screen=%lu, layer=%lu, info_ptr=0x%lx\n",
            user_arg[0], user_arg[1], user_arg[2]);
    
    user_info = (struct disp_layer_info __user *)(uintptr_t)user_arg[2];
    
    /* TODO: Get layer configuration from DRM and convert to DISP format */
    /* Currently returns reasonable default configuration */
    memset(&info, 0, sizeof(info));
    info.mode = LAYER_MODE_BUFFER;
    info.id = user_arg[1];
    info.screen_win.x = 0;
    info.screen_win.y = 0;
    info.screen_win.width = 1920;  /* Reasonable default */
    info.screen_win.height = 1080;
    info.fb.format = DISP_FORMAT_ARGB_8888;
    info.fb.flags = DISP_BF_NORMAL;
    info.fb.scan = DISP_SCAN_PROGRESSIVE;
    info.zorder = 0;
    info.alpha_mode = 1;
    info.alpha_value = 0xff;
    
    if (copy_to_user(user_info, &info, sizeof(info))) {
        pr_err("disp_adapter: DISP_LAYER_GET_CONFIG: copy_to_user failed\n");
        return -EFAULT;
    }
    
    pr_debug("disp_adapter: DISP_LAYER_GET_CONFIG: success\n");
    
    return 0;
}

/*
 * DISP_LAYER_SET_CONFIG handler
 * Parameters: arg[0] = screen_id, arg[1] = &config, arg[2] = layer_count
 */
static long disp_layer_set_config(unsigned long arg)
{
    unsigned long user_arg[3];
    struct disp_layer_config *user_config;
    struct disp_layer_config config;
    
    pr_debug("disp_adapter: DISP_LAYER_SET_CONFIG: copying args from 0x%lx\n", arg);
    
    /* Copy arguments from userspace */
    if (copy_from_user(user_arg, (void __user *)arg, sizeof(user_arg))) {
        pr_err("disp_adapter: DISP_LAYER_SET_CONFIG: copy_from_user failed\n");
        return -EFAULT;
    }
    
    pr_debug("disp_adapter: DISP_LAYER_SET_CONFIG: screen=%lu, config_ptr=0x%lx, layers=%lu\n",
            user_arg[0], user_arg[1], user_arg[2]);
    
    user_config = (struct disp_layer_config __user *)(uintptr_t)user_arg[1];
    
    /* Copy configuration from userspace */
    if (copy_from_user(&config, user_config, sizeof(config))) {
        pr_err("disp_adapter: DISP_LAYER_SET_CONFIG: copy_from_user config failed\n");
        return -EFAULT;
    }
    
    pr_debug("disp_adapter: DISP_LAYER_SET_CONFIG: channel=%u, layer_id=%u, enable=%u, mode=%u\n",
            config.channel, config.layer_id, config.enable, config.info.mode);
    pr_debug("disp_adapter: DISP_LAYER_SET_CONFIG: screen_win=(%d,%d,%u,%u), format=0x%x\n",
            config.info.screen_win.x, config.info.screen_win.y,
            config.info.screen_win.width, config.info.screen_win.height,
            config.info.fb.format);
    
    /* TODO: Convert DISP configuration to DRM calls */
    /* Currently stub implementation - returns success without actual operation */
    
    return 0;
}

/*
 * ioctl handler
 */
static long disp_adapter_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    long ret = 0;
    
    pr_debug("disp_adapter: ioctl cmd=0x%x (0x%02x), arg=0x%lx\n", cmd, cmd & 0xff, arg);
    
    switch (cmd) {
    case DISP_LAYER_GET_CONFIG:
        ret = disp_layer_get_config(arg);
        break;
        
    case DISP_LAYER_SET_CONFIG:
        ret = disp_layer_set_config(arg);
        break;
        
    case DISP_LAYER_ENABLE:
    case DISP_LAYER_DISABLE:
        /* TODO: Implement layer enable/disable */
        pr_debug("disp_adapter: DISP_LAYER_%s (stub, returning success)\n",
                cmd == DISP_LAYER_ENABLE ? "ENABLE" : "DISABLE");
        ret = 0;
        break;
        
    default:
        pr_warn("disp_adapter: unknown ioctl cmd=0x%x (0x%02x), arg=0x%lx\n", 
                cmd, cmd & 0xff, arg);
        ret = -ENOTTY;
        break;
    }
    
    return ret;
}

/* File operations structure */
static const struct file_operations disp_adapter_fops = {
    .owner = THIS_MODULE,
    .open = disp_adapter_open,
    .release = disp_adapter_release,
    .unlocked_ioctl = disp_adapter_ioctl,
};

/*
 * Module initialization
 */
static int __init disp_adapter_init(void)
{
    int ret;
    
    pr_info("disp_adapter: initializing...\n");
    
    /* Allocate device number */
    if (major) {
        dev_num = MKDEV(major, DISP_ADAPTER_MINOR);
        ret = register_chrdev_region(dev_num, 1, DEVICE_NAME);
    } else {
        ret = alloc_chrdev_region(&dev_num, DISP_ADAPTER_MINOR, 1, DEVICE_NAME);
        major = MAJOR(dev_num);
    }
    
    if (ret < 0) {
        pr_err("disp_adapter: failed to register chrdev region\n");
        return ret;
    }
    
    pr_info("disp_adapter: registered with major number %d\n", major);
    
    /* Initialize character device */
    cdev_init(&disp_adapter_cdev, &disp_adapter_fops);
    disp_adapter_cdev.owner = THIS_MODULE;
    
    ret = cdev_add(&disp_adapter_cdev, dev_num, 1);
    if (ret < 0) {
        pr_err("disp_adapter: failed to add cdev\n");
        goto err_cdev;
    }
    
    /* Create device class */
    disp_adapter_class = class_create(CLASS_NAME);
    if (IS_ERR(disp_adapter_class)) {
        pr_err("disp_adapter: failed to create class\n");
        ret = PTR_ERR(disp_adapter_class);
        goto err_class;
    }
    
    /* Create device node */
    disp_adapter_device = device_create(disp_adapter_class, NULL, dev_num, NULL, DEVICE_NAME);
    if (IS_ERR(disp_adapter_device)) {
        pr_err("disp_adapter: failed to create device\n");
        ret = PTR_ERR(disp_adapter_device);
        goto err_device;
    }
    
    pr_info("disp_adapter: device /dev/%s created (major=%d, minor=%d)\n",
            DEVICE_NAME, major, DISP_ADAPTER_MINOR);
    
    /* TODO: Find and connect to DRM device */
    
    return 0;
    
err_device:
    class_destroy(disp_adapter_class);
err_class:
    cdev_del(&disp_adapter_cdev);
err_cdev:
    unregister_chrdev_region(dev_num, 1);
    return ret;
}

/*
 * Module cleanup
 */
static void __exit disp_adapter_exit(void)
{
    pr_info("disp_adapter: cleaning up...\n");
    
    /* Remove device node */
    if (disp_adapter_device && !IS_ERR(disp_adapter_device)) {
        device_destroy(disp_adapter_class, dev_num);
    }
    
    /* Remove device class */
    if (disp_adapter_class) {
        class_destroy(disp_adapter_class);
    }
    
    /* Remove character device */
    cdev_del(&disp_adapter_cdev);
    
    /* Release device number */
    unregister_chrdev_region(dev_num, 1);
    
    pr_info("disp_adapter: module removed\n");
}

module_init(disp_adapter_init);
module_exit(disp_adapter_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("G2D Integration Project");
MODULE_DESCRIPTION("/dev/disp adapter for DRM compatibility");
MODULE_VERSION("0.1");


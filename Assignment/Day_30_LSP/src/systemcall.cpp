#include <linux/kernel.h>
//#include <linux/syscalls.h>
#include <linux/uaccess.h>
#include <linux/slab.h>

SYSCALL_DEFINE2(reverse_string,
    const char __user *, input,
    char __user *, output)
{
    char *kbuf;
    int len, i;

    if (!input || !output)
        return -EINVAL;

    // Get length of user string
    len = strnlen_user(input, 4096);
    if (len <= 0 || len > 4096)
        return -EFAULT;

    // Allocate kernel memory
    kbuf = kmalloc(len, GFP_KERNEL);
    if (!kbuf)
        return -ENOMEM;

    // Copy string from user to kernel
    if (copy_from_user(kbuf, input, len))
    {
        kfree(kbuf);
        return -EFAULT;
    }

    // Reverse string in kernel space
    for (i = 0; i < len / 2; i++)
    {
        char temp = kbuf[i];
        kbuf[i] = kbuf[len - i - 2];
        kbuf[len - i - 2] = temp;
    }

    // Copy reversed string back to user
    if (copy_to_user(output, kbuf, len))
    {
        kfree(kbuf);
        return -EFAULT;
    }

    kfree(kbuf);
    return 0;
}

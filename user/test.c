#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    int fd = open("/dev/rlog", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    const char *msg = "Log entry via driver\n";
    write(fd, msg, strlen(msg));

    char buf[128];
    ssize_t r = read(fd, buf, sizeof(buf) - 1);
    if (r > 0) {
        buf[r] = '\0';
        printf("Read back: %s", buf);
    }

    close(fd);
    return 0;
}
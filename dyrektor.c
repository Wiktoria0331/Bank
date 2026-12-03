#include <stdio.h>
#include <unistd.h>


int main() {
    printf("Dyrektor otwiera bank\n");
    printf("PID dyrektora: %d\n",getpid());

    sleep(5);

    printf("Dyrektor zamyka bank\n");

    return 0;
}
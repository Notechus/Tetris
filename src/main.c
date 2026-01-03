#include <stdlib.h>
#include "notche.h"

int main(int argc, char *argv[])
{
    srand(time(0));
    gtk_init(&argc, &argv);
    createWindow();
    run();

    return 0;
}

#include "System.hpp"

int main(int argc, char *argv[])
{
    string holidayFile = argv[1];
    System system(holidayFile);
    system.handleInput();
    return 0;
}
                                                        
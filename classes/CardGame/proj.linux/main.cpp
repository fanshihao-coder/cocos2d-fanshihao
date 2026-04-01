#include "../Classes/AppDelegate.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string>

USING_NS_CC;

int main(int argc, char **argv)
{
    // 设置资源搜索路径
    AppDelegate app;
    return Application::getInstance()->run();
}

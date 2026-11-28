#include "application.h"
static MyEditor editor;
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    Application application(editor);
    return application.Run(instance, show);
}

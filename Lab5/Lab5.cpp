#include "application.h"
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    Application application(MyEditor::Instance());
    return application.Run(instance, show);
}

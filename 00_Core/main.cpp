#include "Engine.h"
#include "SolarSystem.h"
#include "..\01_Manager\RenderManager.h"
#include "..\01_Manager\WindowManager.h"
#include "..\01_Manager\InputManager.h"

#include <memory>

using namespace std;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) 
{
    unique_ptr<Engine> solarSystem = make_unique<SolarSystem>();
    if (solarSystem->Initialize(hInstance, L"GRP07 - SolarSystem", 1920, 1080) == false)
    {
        return -1;
    }

    return solarSystem->Run();
}
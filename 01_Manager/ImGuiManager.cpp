#include "ImGuiManager.h"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include <DirectXMath.h>
#include <cmath>
#include <algorithm>

#include "..\02_Scene\GameObject.h"
#include "..\03_Component\Camera.h"
#include "..\03_Component\MeshRenderer.h"

ImGuiManager::ImGuiManager(void)
    : _panelWidth(300.0f)
{
}

bool ImGuiManager::Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsLight();
    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplDX11_Init(device, context);
    return true;
}

void ImGuiManager::BeginFrame()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void ImGuiManager::Render(size_t fps, Camera* camera, const std::vector<std::pair<std::string, GameObject*>>& buttonObjects, const std::vector<std::pair<std::string, MeshRenderer*>>& orbitRenderers, float& timeScale)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - _panelWidth, 0));
    ImGui::SetNextWindowSize(ImVec2(_panelWidth, io.DisplaySize.y));

    ImGui::Begin("Inspector");
    {
        ImGui::SeparatorText("Stats");
        ImGui::Text("FPS: %zu", fps);
        ImGui::SliderFloat("Day Scale", &timeScale, 1.0f, 1e2f, "%.0f", ImGuiSliderFlags_Logarithmic);
    }
    
    if (camera != nullptr)
    {
        ImGui::SeparatorText("Solar System");
        for (const auto& [name, object] : buttonObjects)
        {
            if (ImGui::Button(name.c_str()))
            {
                auto transform = object->GetTransform();
                DirectX::XMFLOAT3 position = transform->GetPosition();
                float scale = transform->GetScale().x;
                DirectX::XMFLOAT3 cameraPosition = { position.x, position.y + scale * 5.0f, position.z - scale * 8.0f};
                
                DirectX::XMFLOAT3 direction = {
                    position.x - cameraPosition.x,
                    position.y - cameraPosition.y,
                    position.z - cameraPosition.z
                };
                float distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
                float yaw = atan2f(direction.x, direction.z);
                float pitch = -asinf(direction.y / distance);
                
                camera->MoveTo(cameraPosition, { pitch, yaw, 0.0f }, 1.0f);
                camera->Follow(object, 3.0f);
            }
        }
    }

    ImGui::SeparatorText("Orbits");
    bool showAll = std::all_of(orbitRenderers.begin(), orbitRenderers.end(), [](const auto& pair)
        {
            return pair.second->IsVisible();
        });
    if (ImGui::Checkbox("Show All", &showAll))
    {
        for (const auto& [name, renderer] : orbitRenderers)
        {
            renderer->SetVisible(showAll);
        }
    }
    for (const auto& [name, renderer] : orbitRenderers)
    {
        bool visible = renderer->IsVisible();
        std::string label = "Show " + name + " Orbit";
        if (ImGui::Checkbox(label.c_str(), &visible))
        {
            renderer->SetVisible(visible);
        }
    }
    ImGui::End();
}

void ImGuiManager::EndFrame()
{
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void ImGuiManager::Shutdown()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

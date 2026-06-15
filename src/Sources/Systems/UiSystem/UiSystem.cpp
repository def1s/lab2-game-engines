#include "UiSystem.h"

#include "imgui.h"

#include <algorithm>

void UiSystem::OnInit() {}

void UiSystem::OnUpdate() {
    ImGui::Begin("ECS debug");

    ImGui::TextUnformatted("Asteroid spawning");
    ImGui::InputFloat("Minimum interval (ms)", &_config.AsteroidSpawnMinMs, 50.f, 100.f);
    ImGui::InputFloat("Maximum interval (ms)", &_config.AsteroidSpawnMaxMs, 50.f, 100.f);
    _config.AsteroidSpawnMinMs = std::max(1.f, _config.AsteroidSpawnMinMs);
    _config.AsteroidSpawnMaxMs = std::max(_config.AsteroidSpawnMinMs, _config.AsteroidSpawnMaxMs);

    if (ImGui::Button("Spawn asteroid")) {
        const int event = world.CreateEntity();
        _spawnEvents.Add(event, AsteroidSpawnEvent());
    }

    ImGui::Separator();
    ImGui::TextUnformatted("Entities");
    for (const auto& entity : world.Entities()) {
        if (!world.IsEntityAlive(entity.Id)) {
            continue;
        }

        if (ImGui::TreeNode(reinterpret_cast<void*>(static_cast<intptr_t>(entity.Id)), "Entity %d", entity.Id)) {
            if (_positions.Has(entity.Id)) {
                const auto& position = _positions.Get(entity.Id);
                ImGui::Text("Position: %.1f, %.1f", position.X, position.Y);
            } else {
                ImGui::TextUnformatted("Position: none");
            }

            ImGui::TextUnformatted("Components:");
            for (const auto& storage : world.ComponentStorages()) {
                if (storage->Has(entity.Id)) {
                    ImGui::BulletText("%s", storage->TypeName());
                }
            }
            ImGui::TreePop();
        }
    }

    ImGui::End();
}

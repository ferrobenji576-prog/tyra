#pragma once

#include <tyra>
#include <memory>
#include "./camera.hpp"

namespace Tyra {

class Tutorial04 : public Game {
 public:
  Tutorial04(Engine* engine);
  ~Tutorial04();

  void init();
  void loop();

 private:
  void loadWeapon();
  void updateWeaponPosition();

  Engine* engine;
  Camera camera;

  StaticPipeline stapip;
  StaPipOptions renderOptions;
  StaPipLightingOptions lightingOptions;
  Light directionalLight;

  std::unique_ptr<StaticMesh> weaponMesh;
  float recoilOffset;
};

}  // namespace Tyra

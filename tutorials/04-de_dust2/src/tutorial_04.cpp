#include <tyra>
#include "tutorial_04.hpp"

namespace Tyra {

Tutorial04::Tutorial04(Engine* t_engine)
    : engine(t_engine), camera(&t_engine->pad), recoilOffset(0.0F) {}

Tutorial04::~Tutorial04() {}

void Tutorial04::init() {
  stapip.setRenderer(&engine->renderer.core);
  engine->renderer.setClearScreenColor(Color(110.0F, 175.0F, 245.0F));

  directionalLight.setDirection(Vec4(0.5F, -1.0F, 0.5F));
  directionalLight.setAmbientColor(Color(90.0F, 90.0F, 90.0F));
  directionalLight.setDiffuseColor(Color(200.0F, 200.0F, 200.0F));

  lightingOptions.light = &directionalLight;
  renderOptions.lighting = &lightingOptions;
  renderOptions.frustumCulling = Tyra::PipelineFrustumCulling_None;

  loadWeapon();
}

void Tutorial04::loadWeapon() {
  ObjLoaderOptions options;
  options.scale = 18.0F;

  auto data = ObjLoader::load(FileUtils::fromCwd("AssaultRifle_01.obj"), options);
  weaponMesh = std::make_unique<StaticMesh>(data.get());
}

void Tutorial04::updateWeaponPosition() {
  if (engine->pad.getClicked().Cross || engine->pad.getClicked().R1) {
    recoilOffset = 8.0F;
  }

  if (recoilOffset > 0.0F) {
    recoilOffset -= 0.8F;
    if (recoilOffset < 0.0F) recoilOffset = 0.0F;
  }

  Vec4 forward = Vec4(camera.unitCircle.x, 0.0F, camera.unitCircle.z).getNormalized();
  Vec4 right = Vec4(-forward.z, 0.0F, forward.x);

  float distForward = 32.0F - recoilOffset;
  float distRight = 14.0F;
  float distDown = -14.0F;

  weaponMesh->translation.set(
      camera.position.x + forward.x * distForward + right.x * distRight,
      camera.position.y + distDown,
      camera.position.z + forward.z * distForward + right.z * distRight);

  float yaw = Math::atan2(forward.x, forward.z);
  weaponMesh->rotation.set(0.0F, yaw + Math::PI, 0.0F);
}

void Tutorial04::loop() {
  camera.update();
  updateWeaponPosition();

  engine->renderer.beginFrame(camera.getCameraInfo());
  {
    engine->renderer.renderer3D.usePipeline(stapip);
    stapip.render(weaponMesh.get(), renderOptions);
  }
  engine->renderer.endFrame();
}

}  // namespace Tyra

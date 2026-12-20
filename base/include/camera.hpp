#pragma once

#include "window.hpp"
#include "shader.hpp"
#include "computeShader.hpp"
#include "SparseVoxelDAG.hpp"
#include "skybox.hpp"
#include "palette.hpp"
#include "utils.hpp"
#include "VMesh/voxelGrid.hpp"

namespace RTVE {
  struct Node {
    glm::vec3 origin;
    uint32_t index;
  };

  #pragma pack(1) // This should pack fine with no padding without this pragma
  struct Metadata {
    uint32_t indicesIndex, midpoint, size, paletteIndex;
    glm::tvec3<float> translation;
    uint32_t paletteSize;
  };
  #pragma pack()

  class Camera {
  public:
    Camera();

    void reallocateIndicesBuffer(const size_t& pNewSize);

    void enablePathTracing();
    void disablePathTracing();
    void togglePathTracing();

    void setLightPos(const glm::vec3& pPos);

    void setDirection(float pYaw, float pPitch);
    void setYaw(float pYaw);
    void setPitch(float pPitch);
    float getYaw();
    float getPitch();
    glm::vec3 getDirectionVector();
    void setPos(const glm::vec3& pPos) { mPos = pPos; }
    glm::vec3 getPos() { return mPos; }

    void moveForward(float pSpeed);
    void moveBackward(float pSpeed);
    void moveLeft(float pSpeed);
    void moveRight(float pSpeed);
    void moveUp(float pSpeed);
    void moveDown(float pSpeed);

    void updateMovement(const glm::vec3& pDir, float pSpeed, float pDeltaTime);
    void updateSmoothMovement(const glm::vec3& pDir, float pSpeed, float pDeltaTime);

    void updateViewportSize(const glm::vec2& pSize);

    void render();
    void debugRender(Window& pWindow);
    
    void attachColourPalette(ColourPalette* pPalette);
    void attach(SparseVoxelDAG* pSVDAG);
    void detach(SparseVoxelDAG* pSVDAG);
    void attach(VMesh::VoxelGrid* pGrid);
    void detach(VMesh::VoxelGrid* pGrid);
    void attachSkybox(Skybox* pSkybox);
    void detachSkybox();

    ~Camera();
  private:
    uint mShaderFrameCount {};
    glm::vec3 mPos {}, mMoveDir {}, mTargetPos {};
    const float mAcceleration {8.f};

    void updateVectors();

    glm::vec3 mFront, mUp, mRight, mWorldUp {0, 0, 0};
    float mYaw {0.f}, mPitch {0.f};

    const float mNear {1.f};
    const float mFar {10000.f};
    const float mInverseNear {1.f/mNear};
    const float mInverseFrustumDepth {1.f/(1.f/mFar - mInverseNear)};
    glm::vec2 mHalfResolutionInv;
    glm::mat4 mProjection;

    glm::ivec2 mScreenSize;

    std::vector<SparseVoxelDAG*> mSVDAGs;
    std::vector<Metadata> mSVDAGMetadata;

    ColourPalette* mColourPalette;
    Skybox* mSkybox;

    GLsync mFrameFence {nullptr};

    ComputeShader mSVDAGShader, mPathTracingShader;
    ComputeShader* mActiveShader;

    Shader mLightSourceShader;

    Shader mScreenShader, mSkyboxShader;
    uint mComputeTexture;
    uint mScreenVAO, mScreenVBO;
    uint mIndicesBufferSize {0u}, mMetadataBufferSize {0u}, mColourDataBufferSize {0u};
    uint64_t mIndicesBufferSizeBytes {0u};
    uint mColourDataBufferSizeBytes {0u}, mMetadataBufferSizeBytes {0u};
    uint mSVDAGindicesSSBO, mSVDAGcolourDataSSBO, mMetadataSSBO;
#ifdef _DEBUG
    Shader mDebugShader;
#endif
  };
}


#ifndef LIBNTR_SIM_G3_GLOBAL_STATE_HPP
#define LIBNTR_SIM_G3_GLOBAL_STATE_HPP

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/gx/g3.h>
#include <nitro/gx/gx_vramcnt.h>
#include "simulator/sim_g3_DrawCall.hpp"
#include "simulator/sim_g3_ShaderPackManager.hpp"
#include "simulator/sim_g3_TextureCache.hpp"

#include <array>
#include <vector>

namespace SIM::G3 {

union RGBBytes {
    u8 bytes[3];
    struct {
        u8 r;
        u8 g;
        u8 b;
    };
};

struct FixedPointVertex {
    union {
        struct {
            fx32 x;
            fx32 y;
            fx32 z;
            fx32 w;
        };
        fx32 nums[4];
    };
    // TODO: eventually keep these in fixed point format
    float normalX;
    float normalY;
    float normalZ;
    float s;
    float t;
    float r;
    float g;
    float b;
    float a;
};

class GlobalState {
 public:
  GlobalState();
  ~GlobalState();

  // Singleton class
  // Disallow copy, move, assignment
  GlobalState(GlobalState const&) = delete;
  GlobalState(GlobalState&&) = delete;
  GlobalState& operator=(GlobalState&&) = delete;
  GlobalState& operator=(const GlobalState&) = delete;

  void Init();

  void NewFrame();

  void SubmitPolygon(int numVerts);

  void FlushDrawCall();
  void DrawTransparentItems();

  // Matrix stack operations
  void PushMatrix();
  void PopMatrix(u8 popNum);
  void StoreMatrix(u8 idx);
  void RestoreMatrix(u8 idx);

  // Matrix operations with logic handled by GlobalState
  void IdentityMatrix();

  inline std::shared_ptr<DrawCall> GetCurrentDrawCall() { return mCurrentDrawCall; }
  inline GXMtxMode GetMatrixMode() { return mCurrentMatrixMode; };
  MtxFx44 GetCurrentMatrix();
  inline MtxFx44 GetProjectionMatrix() { return mCurrentProjectionMatrix; };
  inline MtxFx44 GetPositionMatrix() { return mCurrentPositionMatrix; };
  inline MtxFx44 GetVectorMatrix() { return mCurrentVectorMatrix; };
  inline MtxFx44 GetTextureMatrix() { return mCurrentTextureMatrix; };
  inline MtxFx44 GetClipMatrix() { return mCurrentClipMatrix; }
  inline RGBBytes GetVertexColor() { return mVertexColor; }
  inline RGBBytes GetDiffuseColor() { return mDiffuseColor; }
  inline RGBBytes GetAmbientColor() { return mAmbientColor; }
  inline RGBBytes GetSpecularColor() { return mSpecularColor; }
  inline RGBBytes GetEmissionColor() { return mEmissionColor; }
  inline RGBBytes GetLightColor(int lightId) { return mLightColor[lightId]; }
  inline const s16 * GetLightVector(int lightId) { return (const s16*)(mLightVector[lightId].data()); }
  inline int GetCurrentIndexInPolygon() { return mCurrentIndexInPolygon; }
  inline bool GetPolygonReady() { return mPolygonReady; }
  inline u32 GetTriStripTriangleIndex() { return mTriStripTriangleIndex; }
  inline u32 GetQuadStripQuadIndex() { return mQuadStripQuadIndex; }
  inline GXBegin GetPrimitiveType() { return mCurrentPrimitiveType; }
  inline bool GetUseWBuffering() { return mUseWBuffering; }
  inline bool GetSwapBuffersCalledThisFrame() { return mSwapBuffersCalledThisFrame; }
  inline float GetNextTexCoordS() { return mNextTexCoordS; }
  inline float GetNextTexCoordT() { return mNextTexCoordT; }
  inline float GetNextNormalX() { return mNextNormal[0]; }
  inline float GetNextNormalY() { return mNextNormal[1]; }
  inline float GetNextNormalZ() { return mNextNormal[2]; }
  inline FixedPointVertex GetPolygonVertex(int index) { return mPolygonVerts[index]; }
  inline GXVRamTex GetVramTex() { return mVramTex; }
  inline GXVRamTexPltt GetVramTexPalette() { return mVramTexPalette; }
  void * GetTexturePointer();
  void * GetTexturePalettePointer();
  inline TextureCache& GetTextureCache() { return mTextureCache; }
  inline u32 GetDrawCallCountThisFrame() { return mDrawCallCountThisFrame; }
  inline const s32 * GetSpecularReciprocal() { return (const s32*)mSpecularReciprocal.data(); }
  inline float * GetFogDepthTable() { return mFogDepthTable; }
  inline float * GetFogDensityTable() { return mFogDensityTable; }
  inline float * GetFogColor() { return mFogColor; }
  inline std::shared_ptr<ShaderPackManager> GetShaderPackManager() { return mShaderPackManager; }

  inline void SetMatrixMode(GXMtxMode mode) { mCurrentMatrixMode = mode; }
  void SetCurrentMatrix(const MtxFx44& matrix);
  void SetProjectionMatrix(const MtxFx44& matrix);
  void SetPositionMatrix(const MtxFx44& matrix);
  inline void SetVectorMatrix(const MtxFx44& matrix) { mCurrentVectorMatrix = matrix; }
  inline void SetTextureMatrix(const MtxFx44& matrix) { mCurrentTextureMatrix = matrix; }
  inline void SetVertexColor(const RGBBytes& color) { mVertexColor = color; }
  inline void SetDiffuseColor(const RGBBytes& color) { mDiffuseColor = color; }
  inline void SetAmbientColor(const RGBBytes& color) { mAmbientColor = color; }
  inline void SetSpecularColor(const RGBBytes& color) { mSpecularColor = color; }
  inline void SetEmissionColor(const RGBBytes& color) { mEmissionColor = color; }
  inline void SetLightColor(int lightId, const RGBBytes& color) { mLightColor[lightId] = color; }
  inline void SetLightVector(int lightId, const s16 * vector) { 
    mLightVector[lightId][0] = vector[0];
    mLightVector[lightId][1] = vector[1];
    mLightVector[lightId][2] = vector[2]; 
  }
  inline void SetCurrentIndexInPolygon(int index) { mCurrentIndexInPolygon = index; }
  inline void SetPolygonReady(bool ready) { mPolygonReady = ready; }
  inline void SetTriStripTriangleIndex(u32 index) { mTriStripTriangleIndex = index; }
  inline void SetQuadStripQuadIndex(u32 index) { mQuadStripQuadIndex = index; }
  inline void SetPrimitiveType(GXBegin type) { mCurrentPrimitiveType = type; }
  inline void SetUseWBuffering(bool useWBuffering) { mUseWBuffering = useWBuffering; }
  inline void SetSwapBuffersCalledThisFrame(bool swapBuffers) { mSwapBuffersCalledThisFrame = swapBuffers; }
  inline void SetNextTexCoordS(float texCoord) { mNextTexCoordS = texCoord; }
  inline void SetNextTexCoordT(float texCoord) { mNextTexCoordT = texCoord; }
  inline void SetPolygonVertex(int index, const FixedPointVertex& vertex) { mPolygonVerts[index] = vertex; }
  inline void SetNextNormal(float x, float y, float z) {
    mNextNormal[0] = x;
    mNextNormal[1] = y;
    mNextNormal[2] = z;
  }
  inline void SetVramTex(GXVRamTex tex) { mVramTex = tex; }
  inline void SetVramTexPalette(GXVRamTexPltt texPalette) { mVramTexPalette = texPalette; }
  inline void SetSpecularReciprocal(const s32 * specRecip) {
    mSpecularReciprocal[0] = specRecip[0];
    mSpecularReciprocal[1] = specRecip[1];
    mSpecularReciprocal[2] = specRecip[2];
    mSpecularReciprocal[3] = specRecip[3];
  }
  inline void SetFogColor(float r, float g, float b, float a) {
    mFogColor[0] = r;
    mFogColor[1] = g;
    mFogColor[2] = b;
    mFogColor[3] = a;
  }
  void SetFogDepthTable(float * depthTable);
  void SetFogDensityTable(float * densityTable);

 private:
  void UpdateClipMatrix();
  GXMtxMode mCurrentMatrixMode = GX_MTXMODE_PROJECTION;
  GXBegin mCurrentPrimitiveType = GX_BEGIN_TRIANGLES;

  u32 mDrawCallCountThisFrame = 0;

  std::array<RGBBytes, 4> mLightColor = {};
  std::array<std::array<s16, 3>, 4> mLightVector = {};

  std::array<float, 3> mNextNormal = {};

  int mCurrentIndexInPolygon = 0;
  bool mPolygonReady = false;
  u32 mTriStripTriangleIndex = 0;
  u32 mQuadStripQuadIndex = 0;

  bool mUseWBuffering = false;
  bool mSwapBuffersCalledThisFrame = false;

  FixedPointVertex mPolygonVerts[4];

  RGBBytes mVertexColor = {0};
  RGBBytes mDiffuseColor = {0};
  RGBBytes mAmbientColor = {0};
  RGBBytes mSpecularColor = {0};
  RGBBytes mEmissionColor = {0};
  std::array<s32, 4> mSpecularReciprocal = {0};

  MtxFx44 mCurrentProjectionMatrix = {};
  MtxFx44 mCurrentPositionMatrix = {};
  MtxFx44 mCurrentVectorMatrix = {};
  MtxFx44 mCurrentTextureMatrix = {};
  MtxFx44 mCurrentClipMatrix = {};

  int mProjectionMatrixStackPointer;
  int mPositionVectorMatrixStackPointer;
  int mTextureMatrixStackPointer;

  std::array<MtxFx44, 1> mProjectionStack = {};
  std::array<MtxFx44, 31> mPositionStack = {};
  std::array<MtxFx44, 31> mVectorStack = {};
  std::array<MtxFx44, 1> mTextureStack = {};
  
  std::shared_ptr<DrawCall> mCurrentDrawCall = nullptr;
  std::vector<std::shared_ptr<DrawCall>> mTransparentDrawCalls = {};
  std::shared_ptr<ShaderPackManager> mShaderPackManager = nullptr;

  float mNextTexCoordS = 0.0f;
  float mNextTexCoordT = 0.0f;

  TextureCache mTextureCache;

  GXVRamTex mVramTex;
  GXVRamTexPltt mVramTexPalette;

  float mFogColor[4] = {};
  float mFogDepthTable[32] = {};
  float mFogDensityTable[32] = {};
};

GlobalState& GetGlobalState();

}



#endif
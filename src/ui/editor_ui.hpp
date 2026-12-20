#pragma once
#include "core/workspace.hpp"
#include "emu/pcsx_redux.hpp"
#include "crash/formats/nsf/nsf_archive.hpp"
#include "crash/formats/nsd/nsd_file.hpp"
#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "ui/gool_script_editor.hpp"
namespace CrashEdit {
enum class GameVersion { Crash1Beta1995, Crash1BetaMAR08, Crash1BetaMAY11, Crash1, Crash2, Crash3BetaMAY14, Crash3 };
class EditorUI {
public:
 explicit EditorUI(Workspace& w,const std::filesystem::path& temporaryDirectory={}); ~EditorUI(); void draw();
 void handleDroppedFiles(int count,const char** paths);
private:
 struct EditorSnapshot;
 void drawMenu(); void drawPcsxReduxWindow(); void sendPcsxCommand(const std::string& command); bool preparePlayEnvironment(std::filesystem::path& cueFile,std::filesystem::path& discDirectory,std::string& error); void cleanupPlayEnvironment(); void stopPlaySession(); void drawConvertModelAnimationWindow(); void drawToolbar(); void drawHierarchy(); void drawResourceActionDialog(); void drawViewport(); void drawBottom(); void drawCameraInspector(); void drawCameraExtrasSelector(); void drawGoolDataWindows(); void drawGoolScriptEditor();
 void undo(); void redo(); void jumpToHistory(std::size_t stateIndex); void resetUndoHistory(); void trackUndoHistory(); void refreshUndoBaselineBytes(); void drawActionHistory(); void drawZoneDetails(); void rebuildZoneAnimationExclusions(); bool loadZoneAnimationExclusions(std::string& error); bool saveZoneAnimationExclusions(); void clearHistoryLog(); void writeHistoryLog(); bool saveHistorySnapshot(std::size_t stateIndex,const EditorSnapshot& snapshot); bool loadHistorySnapshot(std::size_t stateIndex,EditorSnapshot& snapshot); void restoreHistoryState(std::size_t stateIndex);
 void drawNode(const ResourceNode&); void drawSearchWindow(); void drawAnimationTimeline(); void drawAnimationViewer(); void drawAnimationFrameEditor(); void drawBoneRigEditor(); void drawFaceEditor(); void drawFaceTextureSelector(); void drawModelEditor(); void drawGoolInspector(); void drawGoolGraph(); void drawGoolBlueprintGraph(); void drawGoolBlueprintInstructions(); void drawNsdGoolMap(); void drawTextureViewer(); void drawClutEditor(); void drawSpawnPointsEditor(); void openVersionDialog(); bool loadLevel(const std::filesystem::path&,std::string&); bool saveFiles();
 Workspace& workspace_;
 PcsxRedux pcsxRedux_; bool pcsxWindowOpen_=false,pcsxPlayRequested_=false,pcsxSessionActive_=false,padBindingsWindowOpen_=false,pcsxPaused_=false; int padCaptureIndex_=-1; bool pcsxInputFocusActive_=false,pcsxKeyboardNavWasEnabled_=false; float pcsxAudioVolume_=100.0f; std::filesystem::path pcsxCommandFile_,pcsxCommandAckFile_; bool gameInspectorOpen_=false; float gameInspectorWidth_=320.0f; std::filesystem::path pcsxInspectorTelemetryFile_; std::map<std::string,std::string> pcsxInspectorValues_; std::filesystem::path applicationDirectory_,temporaryDirectory_; unsigned int pcsxTexture_=0; std::uint32_t pcsxTextureFrame_=0; int pcsxTextureWidth_=0,pcsxTextureHeight_=0; std::vector<std::uint8_t> pcsxRgb_; char pcsxExecutablePath_[1024]{}; std::string pcsxStatus_="Not started."; PcsxReduxDisplayInfo pcsxDisplayInfo_{}; std::vector<std::uint16_t> pcsxVram_; bool pcsxFrameAvailable_=false;
 bool openDialog_=false,searchWindow_=false,convertModelAnimationWindow_=false,nsdGoolMapWindow_=false,versionDialog_=false,centerOpenDialog_=false,centerVersionDialog_=false,about_=false,assets_=true,textureViewer_=true,clutEditor_=true,spawnPointsEditor_=true,entityDataChanged_=false,cameraListStructureChanged_=false,openSelectedHierarchy_=false,restoredLastNsfPath_=false;
 bool animationFrameEditorOpen_=false,animationFrameEditorFocus_=false;
 struct BoneRigBone { std::string name; std::vector<int> vertices; int parentBone=-1; float pivotX=0.0f,pivotY=0.0f,pivotZ=0.0f; bool pivotInitialized=false; std::map<std::uint64_t,std::array<float,3>> frameRotations; std::map<std::uint64_t,std::vector<Crash::NsfAnimationVertex>> frameRestVertices; std::map<std::uint64_t,std::array<std::int16_t,3>> frameRestOffsets; };
 struct BoneRigJoint { std::string name; int boneA=-1,endpointA=-1,boneB=-1,endpointB=-1; };
 struct EditorSnapshot { Crash::NsfArchive nsf; Crash::NsdFile nsd; std::vector<BoneRigBone> bones; std::vector<BoneRigJoint> joints; };
 std::vector<BoneRigBone> boneRigBones_;
 std::vector<BoneRigJoint> boneRigJoints_;
 std::vector<std::pair<int,int>> boneRigSelectedEndpoints_;
 int boneRigConnectSourceBone_=-1,boneRigConnectSourceEndpoint_=-1,boneRigContextBone_=-1,boneRigContextEndpoint_=-1;
 std::vector<std::string> historyLabels_;
 std::vector<std::filesystem::path> historySnapshotPaths_;
 std::size_t historyCursor_=0;
 std::filesystem::path historyLogPath_,historySnapshotDirectory_;
 EditorSnapshot undoBaseline_;
 std::vector<std::uint8_t> undoNsfBytes_,undoNsfPoseBytes_,undoNsdBytes_;
 bool undoBaselineValid_=false;
 int boneRigSelectedBone_=-1,boneRigConnectSource_=-1;
 std::vector<int> boneRigSelectedBones_;
 std::uint32_t boneRigModelEid_=0,boneRigAnimationEid_=0;
 bool boneRigRotateMode_=false,boneRigLocalSpace_=true,boneRigUsePivot_=true,boneRigVertexEditMode_=false;
 char boneRigName_[64]="Bone";
 bool boneRigWindowOpen_=false;
 bool chunkExpansionDialog_=false;
 int chunkExpansionOperation_=0,chunkExpansionSourceChunk_=-1,chunkExpansionSourceEntry_=-1;
 std::size_t chunkExpansionFrame_=0;
 char animationFrameModelEname_[6]{}; std::uint32_t animationFrameModelEid_=0,animationFrameModelEnameAnimationEid_=0; int animationFrameModelEnameFrame_=-1; bool animationFrameModelEnameInitialized_=false;
 bool animationSelectionModel_=false,animationEditorFocus_=false,animationWorkspaceWasVisible_=false;
 int animationSelectionChunk_=-1,animationSelectionEntry_=-1;
 std::uint32_t animationSelectedModelEid_=0;
 bool showGoolDataPool_=false,showGoolStateMap_=false,showGoolStateDescriptions_=false,showGoolFrameGroups_=false,focusGoolDataPool_=false,showGoolBlueprintInstructions_=true;
 bool showGoolScriptNavigator_=true;
 int activeGoolChunk_=-1,activeGoolEntry_=-1;
 std::uint32_t blueprintSelectedEid_=0;
 std::size_t selectedGoolBlueprintBlock_=0;
 std::vector<std::array<char,6>> frameGroupEidBuffers_;
 float sceneYaw_=0.0f,scenePitch_=0.261799f,sceneDistance_=20.0f;
 float sceneTargetX_=0.0f,sceneTargetY_=0.0f,sceneTargetZ_=0.0f;
 float animationYaw_=0.0f,animationPitch_=0.261799f,animationDistance_=3.0f,animationFrameTimer_=0.0f;

 double animationPlaybackFrame_=0.0;
 float animationTargetX_=0.0f,animationTargetY_=0.0f,animationTargetZ_=0.0f;
 float animationGridCenterX_=0.0f,animationGridCenterY_=0.0f,animationGridCenterZ_=0.0f,animationGridRadius_=1.0f;
 unsigned int animationDockId_=0;
 int animationViewerChunk_=-1,animationViewerEntry_=-1,animationFrame_=0;
 int animationCameraEntryEid_=-1;
 std::array<std::array<char,16384>,4> cameraListText_{};
 int cameraListChunk_=-1,cameraListEntry_=-1,cameraListEntity_=-1;
 std::array<bool,4> cameraListBufferReady_{};
 std::array<int,4> cameraListRowIndex_{};
 std::array<int,4> cameraListLoadedRow_{{-1,-1,-1,-1}};
 std::array<int,4> cameraListMetaValue_{};
 int cameraPayloadPosition_=0;
 bool cameraExtrasOpen_=false;
 bool animationPlaying_=false,animationCameraInitialized_=false,animationWireframe_=false,animationInterpolate_=true,animationHalfSpeed_=false,animationCollisionViewer_=false,animationTexturesDisabled_=false,animationShowVertices_=false,animationFrameBoundsVisible_=false,animationFaceEditing_=false,animationTextureSelectorOpen_=false; int animationSelectedVertex_=-1,animationSelectedFace_=-1,animationHoveredFace_=-1; std::vector<int> animationSelectedVertices_;
 bool sceneCameraInitialized_=false,zoneTexturesDisabled_=false,zoneAnimationsDisabled_=false,zoneAnimationsPlaying_=true,zoneAnimationInterpolate_=true,zoneEntityDetailsVisible_=true; double zoneAnimationPlaybackFrame_=0.0; float zoneAnimationFrameTimer_=0.0f;
 char zoneAnimationExclusionText_[32768]{},zoneAnimationPauseText_[32768]{}; std::vector<std::string> zoneExcludedAnimationNames_,zonePausedAnimationNames_; std::vector<std::uint32_t> zoneExcludedAnimationEids_,zonePausedAnimationEids_;
 int textureFormat_=1,textureColorMode_=0,textureBlendMode_=0;
 int textureX_=0,textureY_=0,textureW_=64,textureH_=64,textureClutX_=0,textureClutY_=0;
 float textureZoom_=1.0f;
 int sceneCameraChunk_=-1,sceneCameraEntry_=-1;
 char path_[1024]{}; char searchQuery_[256]{}; int searchTypeFilter_=-1;
 std::filesystem::path nsfPath_,nsdPath_;
 int selectedChunk_=-1,selectedSpawn_=-1,selectedEntry_=-1,selectedEntity_=-1,selectedItem_=-1;
 int convertModelChunk_=-1,convertModelEntry_=-1;
 int resourceAction_=0,resourceTargetKind_=0,resourceTargetChunk_=-1,resourceTargetEntry_=-1,resourceTargetItem_=-1;
 char resourceActionPath_[1024]{};
 int viewerChunk_=-1,viewerEntry_=-1;
 std::string status_="Ready — open a Crash 2 level archive.";
 std::string cameraCheckStatus_;
 int cameraCheckStatusLevel_=0; // 0=success, 1=attention, 2=error
 GameVersion pendingVersion_=GameVersion::Crash2,gameVersion_=GameVersion::Crash2;
 Crash::NsfArchive nsf_; Crash::NsdFile nsd_; bool nsfValid_=false,nsdValid_=false;
};
}

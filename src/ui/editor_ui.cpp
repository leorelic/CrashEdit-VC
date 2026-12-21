#include "ui/editor_ui.hpp"
#include "ui/gool_script_editor.hpp"
#include "core/diagnostics.hpp"
#include "core/file_save.hpp"
#include "crash/formats/eid.hpp"
#include "crash/formats/gool/gool_opcodes.hpp"
#include "crash/formats/gool/gool_control_flow.hpp"
#include "crash/formats/gool/gool_ir.hpp"
#include "crash/formats/gool/gool_decompiler.hpp"
#include "crash/formats/gool/gool_script.hpp"
#include "render/gl_api.hpp"
#include <imgui.h>
#include <imgui_internal.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <map>
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cfloat>
#include <cstdint>
#include <string_view>
#include <sstream>
#include <stdexcept>
#include <chrono>
#include <ctime>
#include <thread>
#include <mutex>
#include <atomic>
#include <iterator>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <tuple>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <commdlg.h>
#endif
namespace CrashEdit {

static const char* zoneEntityVisualName(int type,int subtype){
 static const std::map<std::pair<int,int>,const char*> visuals={
  {{0, 0}, "Cr10V"},
  {{1, 1}, "WWP0V"},
  {{1, 7}, "WGB0V"},
  {{1, 8}, "WGb0V"},
  {{1, 907}, "WGT0V"},
  {{1, 908}, "WGt0V"},
  {{1, 1007}, "WGB5V"},
  {{1, 1008}, "WGb5V"},
  {{1, 1907}, "WGT5V"},
  {{1, 1908}, "WGt5V"},
  {{1, 2007}, "WGBzV"},
  {{1, 2008}, "WGbzV"},
  {{1, 2907}, "WGTzV"},
  {{1, 2908}, "WGtzV"},
  {{1, 3007}, "WGBdV"},
  {{1, 3008}, "WGbdV"},
  {{1, 3907}, "WGTdV"},
  {{1, 3908}, "WGtdV"},
  {{1, 4007}, "WGBiV"},
  {{1, 4008}, "WGbiV"},
  {{1, 4907}, "WGTiV"},
  {{1, 4908}, "WGtiV"},
  {{1, 5007}, "WGBBV"},
  {{1, 5008}, "WGbBV"},
  {{1, 5907}, "WGTBV"},
  {{1, 5908}, "WGtBV"},
  {{2, 0}, "Ts1bV"},
  {{2, 5}, "Tu1bV"},
  {{3, 24}, "Cry1V"},
  {{3, 25}, "Ge10V"},
  {{6, 0}, "Di1bV"},
  {{7, 0}, "Fa1fV"},
  {{8, 0}, "Sw2bV"},
  {{8, 1000}, "Sw2lV"},
  {{9, 6}, "El1eV"},
  {{9, 8}, "El1eV"},
  {{9, 262}, "El3eV"},
  {{9, 15622}, "El1pV"},
  {{9, 15878}, "El1pV"},
  {{9, 31}, "El2eV"},
  {{9, 32}, "El1eV"},
  {{9, 288}, "El2eV"},
  {{9, 15904}, "El1pV"},
  {{9, 33}, "HG1bV"},
  {{9, 289}, "HG2bV"},
  {{9, 35}, "El2eV"},
  {{9, 39}, "El2eV"},
  {{10, 0}, "Mo1fV"},
  {{11, 0}, "Go1fV"},
  {{12, 0}, "Do1aV"},
  {{12, 8}, "Ee1aV"},
  {{14, 1}, "Pl1aV"},
  {{14, 1001}, "Pl1eV"},
  {{14, 2}, "Pl1pV"},
  {{14, 1002}, "Pl2gV"},
  {{14, 3}, "Pl1fV"},
  {{14, 1003}, "Pl2fV"},
  {{14, 4}, "Pl1fV"},
  {{14, 1004}, "Pl2fV"},
  {{14, 6}, "Pl2eV"},
  {{14, 7}, "Pl2lV"},
  {{14, 8}, "Pl50V"},
  {{15, 0}, "JuBbV"},
  {{15, 1}, "JubbV"},
  {{15, 2}, "JufbV"},
  {{15, 1000}, "JuBpV"},
  {{15, 1001}, "JubpV"},
  {{15, 1002}, "JufpV"},
  {{15, 10}, "sw1bV"},
  {{16, 0}, "We1aV"},
  {{18, 0}, "Be2lV"},
  {{18, 1000}, "Be4lV"},
  {{20, 0}, "Ar1bV"},
  {{20, 1}, "Ar3bV"},
  {{20, 1000}, "Ar1lV"},
  {{20, 1001}, "Ar3lV"},
  {{21, 1}, "Mw2cV"},
  {{21, 3}, "Mw1cV"},
  {{21, 4}, "Mw2cV"},
  {{21, 5}, "Mw1cV"},
  {{24, 0}, "Se1eV"},
  {{24, 1}, "Se2eV"},
  {{25, 0}, "Pe2eV"},
  {{25, 1}, "Pe2eV"},
  {{26, 1000}, "Pr1fV"},
  {{26, 2000}, "Pr2fV"},
  {{26, 3000}, "Pr3fV"},
  {{26, 4000}, "Pr4fV"},
  {{26, 4}, "PlafV"},
  {{26, 7}, "Si0fV"},
  {{27, 0}, "Po1eV"},
  {{28, 0}, "Ra1aV"},
  {{28, 2}, "Pb2cV"},
  {{28, 3}, "Lp1cV"},
  {{28, 1002}, "Pb2mV"},
  {{28, 1003}, "Lp1mV"},
  {{28, 4}, "Ra1aV"},
  {{30, 0}, "Ob2bV"},
  {{32, 0}, "Sm1eV"},
  {{32, 1}, "Sm2eV"},
  {{32, 2}, "Ro1eV"},
  {{32, 3}, "Ic3eV"},
  {{33, 0}, "AB10V"},
  {{34, 0}, "BT10V"},
  {{34, 2}, "BN10V"},
  {{34, 3}, "BS10V"},
  {{34, 4}, "BC10V"},
  {{34, 1004}, "BC1iV"},
  {{34, 5}, "BI10V"},
  {{34, 6}, "BF10V"},
  {{34, 7}, "BA10V"},
  {{34, 8}, "BL10V"},
  {{34, 9}, "BD10V"},
  {{34, 10}, "Bp10V"},
  {{34, 13}, "BG10V"},
  {{34, 15}, "BS20V"},
  {{34, 18}, "Bn10V"},
  {{34, 19}, "BG10V"},
  {{34, 23}, "Bs10V"},
  {{34, 24}, "Ba10V"},
  {{34, 11}, "BP10V"},
  {{34, 12}, "Bp20V"},
  {{34, 17}, "Bl10V"},
  {{34, 25}, "Bs20V"},
  {{34, 26}, "BF20V"},
  {{34, 27}, "Bc20V"},
  {{34, 28}, "BW10V"},
  {{34, 29}, "BW20V"},
  {{34, 30}, "Bw10V"},
  {{34, 31}, "Bw30V"},
  {{34, 32}, "Bw10V"},
  {{34, 33}, "Bw20V"},
  {{35, 1}, "Je1iV"},
  {{35, 1001}, "Je2iV"},
  {{35, 3}, "Do1iV"},
  {{35, 6}, "Do2iV"},
  {{35, 1006}, "Do4iV"},
  {{35, 15}, "Sb1iV"},
  {{35, 11}, "Ca1iV"},
  {{35, 13}, "SG60V"},
  {{36, 8}, "We1lV"},
  {{38, 0}, "Ep1nV"},
  {{38, 1000}, "Ep5nV"},
  {{38, 4}, "JuPpV"},
  {{39, 0}, "Mi1lV"},
  {{39, 1}, "Fe1lV"},
  {{39, 2}, "pl1lV"},
  {{39, 4}, "Fe3lV"},
  {{39, 6}, "Fe4lV"},
  {{39, 7}, "Ti1lV"},
  {{39, 9}, "Ft1lV"},
  {{41, 0}, "Bo1lV"},
  {{42, 0}, "SL1iV"},
  {{42, 2}, "SF1iV"},
  {{45, 1}, "LJ1lV"},
  {{46, 0}, "Dr1cV"},
  {{46, 1}, "Dr1cV"},
  {{47, 1}, "Hp1pV"},
  {{47, 2}, "Bo1pV"},
  {{47, 4}, "Mf1pV"},
  {{47, 5}, "Pa1pV"},
  {{47, 6}, "Ra1kV"},
  {{47, 7}, "Mf1pV"},
  {{50, 8}, "Cl1sV"},
  {{50, 10}, "Sw1sV"},
  {{50, 15}, "Sb1sV"},
  {{50, 19}, "Li1sV"},
  {{53, 0}, "Fr10V"},
  {{55, 0}, "Pu1gV"},
  {{55, 1}, "Pi2gV"},
  {{55, 1001}, "Pi1gV"},
  {{55, 2}, "Pa1gV"},
  {{55, 3}, "Gu1gV"},
  {{55, 4}, "Gd1gV"},
  {{55, 11}, "Bp1gV"},
  {{55, 5}, "Rw1gV"},
  {{56, 0}, "AP1gV"},
  {{57, 1}, "JuFcV"},
 };
 const auto it=visuals.find({type,subtype});return it==visuals.end()?nullptr:it->second;
}
static const char* zoneEntityVisualNameForEntity(const Crash::NsfEntity& entity){
 if(!entity.hasGoolType||!entity.hasSubtype)return nullptr;
 int visualSubtype=entity.subtype;
 if(entity.goolType==9&&entity.subtype==6&&entity.settings.size()==8U)
  visualSubtype+=entity.settings[4].valueB;
 else if(entity.goolType==9&&entity.subtype==32&&entity.settings.size()==2U)
  // CrashEdit-RE uses the full 16-bit Setting.Value here (e.g. 0x0100 for bonus),
  // not ValueB alone (the high byte), which would collapse 0x0100 to subtype + 1.
  visualSubtype+=static_cast<std::int32_t>(entity.settings[1].raw==0U?entity.settings[0].raw:entity.settings[1].raw);
 else if(entity.goolType==9&&entity.subtype==33&&entity.settings.size()==2U)
  visualSubtype+=static_cast<std::int32_t>(entity.settings[1].raw);
 return zoneEntityVisualName(entity.goolType,visualSubtype);
}
static void usePremultipliedAnimationImageBlend(const ImDrawList*,const ImDrawCmd*){GL::BlendFunc(1U,0x0303U);}
struct RendererDiagnostics { double sceneBuildMs=0.0,gpuSubmitCpuMs=0.0; std::size_t gpuDrawCalls=0,gpuUploadBytes=0,cachedTextureCount=0,cachedTextureBytes=0; };
static RendererDiagnostics rendererDiagnostics;
struct PadBinding {
 int device=1; // 0=unbound, 1=keyboard, 2=gamepad
 int code=0;
 std::string gamepadGuid;
};
struct EditorPreferences {
 int uiScaling=100;
 bool useModernFont=false,softwareRendering=false,depthBufferEnabled=true,rendererDiagnosticsVisible=false;
 bool showProperties=true,showConsole=true,createBakBackup=false,createDatedBackup=false;
 bool traditionalGoolInspection=false,palRegion=false,animationRefreshRateMode=false;
 int dockLayoutVersion=0;
 int sceneMoveSpeed=100,animationMoveSpeed=100;
 std::array<PadBinding,16> padBindings{};
 std::string lastNsfPath;
 EditorPreferences(){
  constexpr int keys[16]={ImGuiKey_Backspace,ImGuiKey_LeftShift,ImGuiKey_RightShift,ImGuiKey_Enter,ImGuiKey_UpArrow,ImGuiKey_RightArrow,ImGuiKey_DownArrow,ImGuiKey_LeftArrow,ImGuiKey_Q,ImGuiKey_E,ImGuiKey_A,ImGuiKey_D,ImGuiKey_W,ImGuiKey_S,ImGuiKey_X,ImGuiKey_Z};
  for(std::size_t i=0;i<padBindings.size();++i)padBindings[i]={1,keys[i],{}};
 }
};
static EditorPreferences editorPreferences;

struct BlueprintInstructionCacheRow {
 Crash::NsfGoolInstructionAnalysis analysis;
 std::string reads,writes,uncertain,from,usedBy;
 std::vector<std::string> fromLinks,usedByLinks;
};
struct BlueprintAnalysisCache {
 const Crash::NsfGool* source=nullptr;
 std::size_t instructionCount=0;
 Crash::NsfGoolControlFlowGraph graph;
 Crash::NsfGoolDataFlowResult dataFlow;
 std::vector<BlueprintInstructionCacheRow> rows;
 bool dataFlowReady=false;
};
static BlueprintAnalysisCache blueprintAnalysisCache;
static BlueprintAnalysisCache& blueprintCacheFor(const Crash::NsfGool& gool) {
 auto& cache=blueprintAnalysisCache;
 if(cache.source!=&gool||cache.instructionCount!=gool.instructions.size()) {
  cache=BlueprintAnalysisCache{};
  cache.source=&gool;
  cache.instructionCount=gool.instructions.size();
  cache.graph=Crash::analyzeGoolControlFlow(gool);
 }
 return cache;
}
static void prepareBlueprintDataFlow(BlueprintAnalysisCache& cache,const Crash::NsfGool& gool) {
 if(cache.dataFlowReady)return;
 cache.dataFlow=Crash::analyzeGoolDataFlow(gool);
 cache.rows.resize(gool.instructions.size());
 for(std::size_t i=0;i<gool.instructions.size();++i) {
  auto& row=cache.rows[i];
  row.analysis=Crash::analyzeGoolInstruction(gool,i);
  for(const auto& effect:row.analysis.operandEffects) {
   std::string& target=effect.access==Crash::NsfGoolOperandAccess::Read?row.reads:
    effect.access==Crash::NsfGoolOperandAccess::Write?row.writes:row.uncertain;
   if(!target.empty())target+=", ";
   target+=effect.reference;
  }
 }
 for(const auto& use:cache.dataFlow.uses) {
  if(use.instructionIndex>=cache.rows.size()||use.reachingDefinitions.empty())continue;
  std::string relation=use.location+" <- ";
  for(std::size_t n=0;n<use.reachingDefinitions.size();++n) {
   if(n)relation+="/";
   const auto definitionId=use.reachingDefinitions[n];
   if(definitionId<cache.dataFlow.definitions.size())
    relation+="#"+std::to_string(cache.dataFlow.definitions[definitionId].instructionIndex);
  }
  auto& fromLinks=cache.rows[use.instructionIndex].fromLinks;
  if(std::find(fromLinks.begin(),fromLinks.end(),relation)==fromLinks.end())
   fromLinks.push_back(relation);
  const std::string reverseRelation=use.location+" -> #"+std::to_string(use.instructionIndex);
  for(const auto definitionId:use.reachingDefinitions) {
   if(definitionId>=cache.dataFlow.definitions.size())continue;
   const auto definitionInstruction=cache.dataFlow.definitions[definitionId].instructionIndex;
   if(definitionInstruction>=cache.rows.size())continue;
   auto& links=cache.rows[definitionInstruction].usedByLinks;
   if(std::find(links.begin(),links.end(),reverseRelation)==links.end())
    links.push_back(reverseRelation);
  }
 }
 for(auto& row:cache.rows) {
  for(const auto& link:row.fromLinks) {
   if(!row.from.empty())row.from+=", ";
   row.from+=link;
  }
  for(const auto& link:row.usedByLinks) {
   if(!row.usedBy.empty())row.usedBy+=", ";
   row.usedBy+=link;
  }
 }
 cache.dataFlowReady=true;
}
static void invalidateBlueprintAnalysisCache() {
 blueprintAnalysisCache=BlueprintAnalysisCache{};
}
static void* readEditorSettingsOpen(ImGuiContext*,ImGuiSettingsHandler* handler,const char*){return handler->UserData;}
static void readEditorSettingsLine(ImGuiContext*,ImGuiSettingsHandler*,void*,const char* line){
 int value=0;
 if(std::sscanf(line,"UIScaling=%d",&value)==1)editorPreferences.uiScaling=std::clamp(value,100,200);
 else if(std::sscanf(line,"UseModernFont=%d",&value)==1)editorPreferences.useModernFont=value!=0;
 else if(std::sscanf(line,"SoftwareRendering=%d",&value)==1)editorPreferences.softwareRendering=value!=0;
 else if(std::sscanf(line,"DepthBufferEnabled=%d",&value)==1)editorPreferences.depthBufferEnabled=value!=0;
 else if(std::sscanf(line,"ShowRendererDiagnostics=%d",&value)==1)editorPreferences.rendererDiagnosticsVisible=value!=0;
 else if(std::sscanf(line,"SceneMoveSpeed=%d",&value)==1)editorPreferences.sceneMoveSpeed=std::clamp(value,100,300);
  else if(std::sscanf(line,"AnimationMoveSpeed=%d",&value)==1)editorPreferences.animationMoveSpeed=std::clamp(value,25,400);
 else if(std::sscanf(line,"ShowProperties=%d",&value)==1)editorPreferences.showProperties=value!=0;
 else if(std::sscanf(line,"ShowConsole=%d",&value)==1)editorPreferences.showConsole=value!=0;
 else if(std::sscanf(line,"TraditionalGoolInspection=%d",&value)==1)editorPreferences.traditionalGoolInspection=value!=0;
 else if(std::sscanf(line,"PALRegion=%d",&value)==1)editorPreferences.palRegion=value!=0;
 else if(std::sscanf(line,"AnimationPlaybackMode=%d",&value)==1)editorPreferences.animationRefreshRateMode=value!=0;
 else if(std::sscanf(line,"CreateSaveBackups=%d",&value)==1){editorPreferences.createBakBackup=value!=0;editorPreferences.createDatedBackup=value!=0;}
 else if(std::sscanf(line,"CreateBakBackup=%d",&value)==1)editorPreferences.createBakBackup=value!=0;
 else if(std::sscanf(line,"CreateDatedBackup=%d",&value)==1)editorPreferences.createDatedBackup=value!=0;
 else if(std::sscanf(line,"DockLayoutVersion=%d",&value)==1)editorPreferences.dockLayoutVersion=value;
 else if(std::strncmp(line,"LastNSF=",8)==0)editorPreferences.lastNsfPath=line+8;
 int index=0,mapping=0;
 if(std::sscanf(line,"PadDevice%d=%d",&index,&mapping)==2&&index>=0&&index<16)editorPreferences.padBindings[static_cast<std::size_t>(index)].device=mapping;
 else if(std::sscanf(line,"PadCode%d=%d",&index,&mapping)==2&&index>=0&&index<16)editorPreferences.padBindings[static_cast<std::size_t>(index)].code=mapping;
 else if(std::sscanf(line,"PadGuid%d=",&index)==1&&index>=0&&index<16){const char* equals=std::strchr(line,'=');if(equals)editorPreferences.padBindings[static_cast<std::size_t>(index)].gamepadGuid=equals+1;}
}
static void writeEditorSettings(ImGuiContext*,ImGuiSettingsHandler* handler,ImGuiTextBuffer* buffer){
 const auto& p=*static_cast<EditorPreferences*>(handler->UserData);
 buffer->appendf("[CrashEdit][Preferences]\nUIScaling=%d\nUseModernFont=%d\nSoftwareRendering=%d\nDepthBufferEnabled=%d\nShowRendererDiagnostics=%d\nSceneMoveSpeed=%d\nAnimationMoveSpeed=%d\nShowProperties=%d\nShowConsole=%d\nCreateBakBackup=%d\nCreateDatedBackup=%d\nTraditionalGoolInspection=%d\nPALRegion=%d\nAnimationPlaybackMode=%d\nDockLayoutVersion=%d\nLastNSF=%s\n",
 p.uiScaling,p.useModernFont?1:0,p.softwareRendering?1:0,p.depthBufferEnabled?1:0,p.rendererDiagnosticsVisible?1:0,p.sceneMoveSpeed,p.animationMoveSpeed,p.showProperties?1:0,p.showConsole?1:0,p.createBakBackup?1:0,p.createDatedBackup?1:0,p.traditionalGoolInspection?1:0,p.palRegion?1:0,p.animationRefreshRateMode?1:0,p.dockLayoutVersion,p.lastNsfPath.c_str());
 for(std::size_t i=0;i<p.padBindings.size();++i){
  const auto& binding=p.padBindings[i];
  buffer->appendf("PadDevice%zu=%d\nPadCode%zu=%d\nPadGuid%zu=%s\n",i,binding.device,i,binding.code,i,binding.gamepadGuid.c_str());
 }
 buffer->append("\n");
}
static void registerEditorSettingsHandler(){
 ImGuiSettingsHandler handler{};
 handler.TypeName="CrashEdit";handler.TypeHash=ImHashStr("CrashEdit");
 handler.ReadOpenFn=readEditorSettingsOpen;handler.ReadLineFn=readEditorSettingsLine;
 handler.WriteAllFn=writeEditorSettings;handler.UserData=&editorPreferences;
 ImGui::AddSettingsHandler(&handler);
}
static void grid(ImDrawList*d,ImVec2 a,ImVec2 b){ImVec2 c((a.x+b.x)/2,a.y+(b.y-a.y)*.58f);float h=a.y+(b.y-a.y)*.3f;d->AddRectFilled(a,b,IM_COL32(25,30,38,255));d->AddRectFilled(a,ImVec2(b.x,h),IM_COL32(29,36,46,255));for(int i=-12;i<=12;++i)d->AddLine(ImVec2(c.x+i*42,h),ImVec2(c.x+i*115,b.y),IM_COL32(86,105,126,95));for(int i=1;i<=12;++i){float t=float(i)/12;float y=h+(b.y-h)*t*t;d->AddLine(ImVec2(a.x,y),ImVec2(b.x,y),IM_COL32(86,105,126,95));}}
static const char* versionName(GameVersion v){switch(v){case GameVersion::Crash1Beta1995:return "Crash 1 — 1995 Beta";case GameVersion::Crash1BetaMAR08:return "Crash 1 — March 8 Beta";case GameVersion::Crash1BetaMAY11:return "Crash 1 — May 11 Beta";case GameVersion::Crash1:return "Crash 1";case GameVersion::Crash2:return "Crash 2";case GameVersion::Crash3BetaMAY14:return "Crash 3 — May 14 Beta";case GameVersion::Crash3:return "Crash 3";}return "Unknown";}
static Crash::NsdVariant nsdVariant(GameVersion v){if(v==GameVersion::Crash3||v==GameVersion::Crash3BetaMAY14)return Crash::NsdVariant::Crash3;if(v==GameVersion::Crash1Beta1995||v==GameVersion::Crash1BetaMAR08||v==GameVersion::Crash1BetaMAY11)return Crash::NsdVariant::Proto;if(v==GameVersion::Crash1)return Crash::NsdVariant::Old;return Crash::NsdVariant::Standard;}
static std::string lowercase(std::string value){std::transform(value.begin(),value.end(),value.begin(),[](unsigned char ch){return static_cast<char>(std::tolower(ch));});return value;}
static bool hasExtension(const std::filesystem::path& file,const char* extension){return lowercase(file.extension().string())==extension;}
static std::filesystem::path findNsdSidecar(const std::filesystem::path& nsf){
 auto expected=nsf;expected.replace_extension(".nsd");
 std::error_code ec;if(std::filesystem::is_regular_file(expected,ec))return expected;
 const std::string wantedStem=lowercase(nsf.stem().string());
 const auto directory=nsf.has_parent_path()?nsf.parent_path():std::filesystem::path(".");
 for(std::filesystem::directory_iterator it(directory,ec),end;!ec&&it!=end;it.increment(ec)){
  const auto& candidate=it->path();
  if(hasExtension(candidate,".nsd")&&lowercase(candidate.stem().string())==wantedStem){
   std::error_code fileError;if(std::filesystem::is_regular_file(candidate,fileError))return candidate;
  }
 }
 return expected;
}
#ifndef _WIN32
static std::string browseNsfPath(){
#ifdef __APPLE__
 const char* command="osascript -e 'POSIX path of (choose file with prompt \"Select a Crash NSF\")' 2>/dev/null";
#else
 const char* command="zenity --file-selection --title='Open CrashEdit NSF' --file-filter='Crash NSF | *.nsf *.NSF' 2>/dev/null";
#endif
 std::FILE* pipe=::popen(command,"r");if(!pipe)return {};
 char buffer[4096]{};std::string result;
 while(std::fgets(buffer,sizeof(buffer),pipe))result+=buffer;
 ::pclose(pipe);
 while(!result.empty()&&(result.back()=='\n'||result.back()=='\r'))result.pop_back();
 return result;
}
#endif
static Crash::NsfGoolVersion nsfGoolVersion(GameVersion v){
 switch(v){
  case GameVersion::Crash1Beta1995:
  case GameVersion::Crash1BetaMAR08:return Crash::NsfGoolVersion::Version0;
  case GameVersion::Crash1:
  case GameVersion::Crash1BetaMAY11:return Crash::NsfGoolVersion::Version1;
  case GameVersion::Crash2:return Crash::NsfGoolVersion::Version2;
  case GameVersion::Crash3BetaMAY14:
  case GameVersion::Crash3:return Crash::NsfGoolVersion::Version3;
 }
 return Crash::NsfGoolVersion::Version2;
}
static const char* chunkTypeName(std::uint16_t t){switch(t){case 0:return "Entry Chunk";case 1:return "Texture Chunk";case 2:return "Old Sound Chunk";case 3:return "Sound Chunk";case 4:return "Wavebank Chunk";case 5:return "Speech Chunk";default:return "Unknown Chunk";}}
static void pixelIcon(ImDrawList*d,ImVec2 p,float s,const char*key){
 auto r=[&](int x,int y,int w,int h,ImU32 c){d->AddRectFilled(ImVec2(p.x+x*s,p.y+y*s),ImVec2(p.x+(x+w)*s,p.y+(y+h)*s),c);};
 const ImU32 ink=IM_COL32(25,30,39,255),white=IM_COL32(245,240,220,255);
 const std::string k=key?key:"";
 if(k=="ThingViolet"){r(2,1,12,14,IM_COL32(82,42,151,255));r(4,3,8,10,IM_COL32(229,151,43,255));r(5,5,6,6,IM_COL32(62,157,70,255));r(7,6,3,4,IM_COL32(65,177,224,255));r(3,2,2,2,IM_COL32(255,211,90,255));}
 else if(k=="ThingBlue"){r(1,2,14,12,IM_COL32(24,80,139,255));r(2,4,12,8,IM_COL32(68,178,230,255));r(2,10,12,4,IM_COL32(39,126,54,255));r(4,7,4,4,white);r(9,8,4,3,IM_COL32(222,241,255,255));}
 else if(k=="ThingLime"){r(1,1,14,14,IM_COL32(38,76,45,255));r(3,3,10,10,IM_COL32(169,210,128,255));r(4,4,2,2,IM_COL32(225,244,187,255));r(8,4,2,2,IM_COL32(225,244,187,255));r(5,7,6,4,IM_COL32(46,103,57,255));r(3,6,1,6,IM_COL32(211,232,164,255));r(12,6,1,6,IM_COL32(211,232,164,255));}
 else if(k=="Arrow"){r(1,6,8,4,IM_COL32(104,112,122,255));r(7,3,5,10,IM_COL32(104,112,122,255));r(10,1,5,14,IM_COL32(104,112,122,255));r(11,2,3,12,IM_COL32(205,212,220,255));}
 else if(k=="Painting"){r(1,1,14,14,IM_COL32(142,68,10,255));r(3,3,10,10,IM_COL32(246,173,45,255));r(4,4,8,7,IM_COL32(76,178,223,255));r(4,8,3,3,IM_COL32(48,133,56,255));r(8,7,4,4,IM_COL32(44,121,52,255));r(6,12,4,1,IM_COL32(255,224,120,255));}
 else if(k.find("MusicNote")==0){ImU32 c=k=="MusicNoteBlue"?IM_COL32(49,111,230,255):k=="MusicNoteYellow"?IM_COL32(238,188,48,255):IM_COL32(225,73,58,255);r(10,1,3,11,c);r(6,3,7,2,c);r(4,11,5,3,c);r(2,12,4,3,c);r(10,1,2,2,white);}
 else if(k.find("Speaker")==0){ImU32 c=k=="SpeakerBlue"?IM_COL32(54,126,211,255):IM_COL32(222,232,242,255);r(1,6,4,6,c);r(5,4,3,10,c);r(8,3,2,12,c);r(11,5,1,8,white);r(13,7,1,4,white);}
 else if(k.find("Journal")==0||k=="File"){ImU32 c=k=="JournalOrange"?IM_COL32(222,132,39,255):k=="JournalBlue"?IM_COL32(59,133,196,255):k=="JournalGray"?IM_COL32(145,155,166,255):IM_COL32(220,232,243,255);r(3,1,10,14,c);r(2,2,2,12,IM_COL32(75,87,102,255));r(5,4,6,2,white);r(5,8,6,1,IM_COL32(91,107,123,255));r(5,10,6,1,IM_COL32(91,107,123,255));}
 else if(k=="ThingCode"){r(2,1,12,14,IM_COL32(218,233,247,255));r(4,4,8,1,IM_COL32(69,129,187,255));r(4,7,2,3,IM_COL32(49,121,206,255));r(10,7,2,3,IM_COL32(49,121,206,255));r(7,6,2,5,ink);}
 else if(k=="ThingCrimson"){r(8,1,6,4,IM_COL32(224,105,118,255));r(2,5,6,7,IM_COL32(194,73,87,255));r(8,5,6,7,IM_COL32(144,55,69,255));r(5,12,6,3,IM_COL32(117,42,56,255));r(8,5,1,10,white);}
 else if(k=="ThingYellow"){r(2,3,12,11,IM_COL32(214,164,36,255));r(4,5,3,3,IM_COL32(224,75,56,255));r(9,4,3,3,IM_COL32(58,147,214,255));r(8,9,3,3,IM_COL32(62,169,82,255));}
 else if(k=="ThingStar"){r(7,1,3,5,IM_COL32(255,205,44,255));r(5,5,7,4,IM_COL32(255,205,44,255));r(1,6,14,3,IM_COL32(255,205,44,255));r(4,9,8,3,IM_COL32(255,205,44,255));r(5,11,3,4,IM_COL32(255,205,44,255));r(9,11,3,4,IM_COL32(255,205,44,255));}
 else if(k=="ThingDoor"){r(3,1,11,14,IM_COL32(171,101,21,255));r(5,3,8,12,IM_COL32(72,45,25,255));r(10,8,1,2,IM_COL32(255,212,88,255));}
 else if(k=="Folder"||k=="FolderOpen"){r(1,4,7,3,IM_COL32(225,164,44,255));r(1,6,14,9,IM_COL32(177,111,25,255));r(2,8,12,6,IM_COL32(232,180,73,255));if(k=="FolderOpen")r(1,9,14,5,IM_COL32(245,194,87,255));}
 else {r(2,2,12,12,IM_COL32(211,137,42,255));r(4,4,8,8,IM_COL32(255,211,102,255));}
}
static bool treeNodeWithIcon(const char*label,ImGuiTreeNodeFlags flags,const char*icon){
 const ImVec2 row=ImGui::GetCursorScreenPos();
 const std::string padded=std::string("  ")+label;
 const bool open=ImGui::TreeNodeEx(padded.c_str(),flags);
 const float scale=ImGui::GetIO().FontGlobalScale;
 pixelIcon(ImGui::GetWindowDrawList(),ImVec2(row.x+17.0f*scale,row.y+1.0f*scale),scale,icon);
 return open;
}

static bool hierarchyIconRow(const char* label,bool selected,const char* icon){
 const ImVec2 row=ImGui::GetCursorScreenPos();
 const float scale=ImGui::GetIO().FontGlobalScale;
 const float iconSize=16.0f*scale;
 const float textOffset=22.0f*scale;
 const bool clicked=ImGui::Selectable("##HierarchyIconRow",selected,ImGuiSelectableFlags_SpanAvailWidth);
 const ImVec2 rowMax=ImGui::GetItemRectMax();
 const float rowHeight=rowMax.y-row.y;
 const float fontSize=ImGui::GetFontSize();
 const float iconY=row.y+std::max(0.0f,(rowHeight-iconSize)*0.5f);
 const float textY=row.y+std::max(0.0f,(rowHeight-fontSize)*0.5f);
 ImDrawList* draw=ImGui::GetWindowDrawList();
 pixelIcon(draw,ImVec2(row.x+2.0f*scale,iconY),scale,icon);
 draw->AddText(ImVec2(row.x+textOffset,textY),ImGui::GetColorU32(ImGuiCol_Text),label);
 return clicked;
}
static const char* chunkIconName(std::uint16_t type){
 switch(type){case 0:return "JournalOrange";case 1:return "Painting";case 2:case 3:return "JournalBlue";case 4:return "MusicNoteRed";case 5:return "JournalWhite";default:return "JournalGray";}
}
static const char* entryIconName(std::uint32_t type){
 switch(type){case 1:return "ThingLime";case 3:return "ThingBlue";case 7:return "ThingViolet";case 21:return "Painting";case 6:case 15:case 17:return "ThingOrange";case 11:return "ThingCode";default:return "ThingGray";}
}
static const char* entityPropertyName(std::uint16_t id){switch(id){case 0x2C:return "Name";case 0x32:return "Z modifier";case 0x4B:return "Positions";case 0x9F:return "Entity ID";case 0xA4:return "GOOL arguments / Settings";case 0xA9:return "GOOL Type";case 0xAA:return "GOOL Subtype";case 0x277:return "DDA Death / 1-Up Count";case 0x287:return "Victim Object IDs";case 0x288:return "DDA Section";case 0x28B:return "Box Count (Willy)";case 0x119:return "Camera panning";case 0x130:return "Field of view";case 0x142:return "Camera distance";case 0x162:return "Camera field 0x162";case 0x16D:return "Camera setting 0x16D";case 0x173:return "Camera index";case 0x174:return "Camera sub-index";case 0x176:return "Camera path links";case 0x185:return "Camera flags";case 0x186:return "Camera water settings";case 0x198:return "Camera event sender";case 0x1A8:return "Camera transitions";case 0x1B5:return "Camera particles";case 0x1B8:return "Camera FX control";case 0x1DE:return "Camera fog distance";case 0x1FA:return "Camera backgrounds";case 0x27F:return "Camera scenery updates";case 0x297:return "Camera mirrors";case 0x2AA:return "Camera stars";default:return "Unknown / game-specific";}}
static const char* pcsxReduxDownloadPage(){
#ifdef _WIN32
 return "https://distrib.app/storage/assets/cf4/02a/eba/2903069c64714d3710d8ca10352889b0b6b2dfe03935d819ca8f016/pcsx-redux-nightly-34717.20261217.44-x64.zip";
#elif defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__))
 return "https://distrib.app/storage/assets/ed7/13f/ef7/57cf0e58b3996134a48afd7673346b06ebbb7733f368325132a3e42/PCSX-Redux-2eae0d0a-Arm.dmg";
#elif defined(__linux__) && (defined(__x86_64__) || defined(__amd64__))
 return "https://distrib.app/storage/assets/742/c16/93f/f13e9f905b3fcf8aace0d052a478407ce1e8fc8675c7bb371392aea/PCSX-Redux-1c46c820-linux-x86_64.zip";
#else
 return nullptr;
#endif
}
static bool pcsxInstallerWindowOpen=false;
struct PcsxInstallerState {
 ~PcsxInstallerState(){if(worker.joinable())worker.join();}
 std::mutex mutex;
 std::thread worker;
 bool active=false,complete=false,success=false;
 float progress=0.0f;
 std::string status="Ready. Choose a tool to download and install.";
};
static PcsxInstallerState pcsxInstallerState;
static std::string pcsxShellQuote(const std::string& value){
#ifdef _WIN32
 std::string result="\"";
 for(char c:value){if(c=='\"')result+="\\\"";else result+=c;}
 result+='\"';return result;
#else
 std::string result="'";
 for(char c:value){if(c=='\'')result+="'\\''";else result+=c;}
 result+="'";return result;
#endif
}
static std::string pcsxPowerShellLiteral(const std::string& value){
 std::string result;
 for(char c:value){result+=c;if(c=='\'')result+='\'';}
 return result;
}
static int runPcsxInstallerCommand(const std::string& command){
#ifdef _WIN32
 int wideLength=MultiByteToWideChar(CP_UTF8,0,command.c_str(),-1,nullptr,0);
 if(wideLength<=0)return -1;
 std::wstring wideCommand(static_cast<std::size_t>(wideLength),L'\0');
 MultiByteToWideChar(CP_UTF8,0,command.c_str(),-1,wideCommand.data(),wideLength);
 STARTUPINFOW startup{};startup.cb=sizeof(startup);
 PROCESS_INFORMATION process{};
 if(!CreateProcessW(nullptr,wideCommand.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process))return -1;
 CloseHandle(process.hThread);
 const DWORD waitResult=WaitForSingleObject(process.hProcess,INFINITE);
 DWORD exitCode=1;
 if(waitResult==WAIT_OBJECT_0) GetExitCodeProcess(process.hProcess,&exitCode);
 CloseHandle(process.hProcess);
 return waitResult==WAIT_OBJECT_0?static_cast<int>(exitCode):-1;
#else
 return std::system(command.c_str());
#endif
}
static std::filesystem::path findPcsxReduxExecutable(const std::filesystem::path& root);
static void setPcsxInstallerStatus(const std::string& status){
 std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
 pcsxInstallerState.status=status;
}
static void setPcsxInstallerProgress(float progress,const std::string& status){
 std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
 pcsxInstallerState.progress=std::clamp(progress,0.0f,1.0f);
 pcsxInstallerState.status=status;
}
static float readPcsxCurlProgress(const std::filesystem::path& file){
 std::ifstream input(file,std::ios::binary);
 if(!input)return -1.0f;
 const std::string output((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());
 const auto percent=output.find_last_of('%');
 if(percent==std::string::npos)return -1.0f;
 std::size_t begin=percent;
 while(begin>0&&(std::isdigit(static_cast<unsigned char>(output[begin-1]))||output[begin-1]=='.'))--begin;
 if(begin==percent)return -1.0f;
 try{return std::clamp(std::stof(output.substr(begin,percent-begin))/100.0f,0.0f,1.0f);}catch(...){return -1.0f;}
}
static void startPcsxReduxInstaller(const std::filesystem::path& destination,const std::string& url){
 {std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);if(pcsxInstallerState.active)return;}
 if(pcsxInstallerState.worker.joinable())pcsxInstallerState.worker.join();
 {
  std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
  if(pcsxInstallerState.active)return;
  pcsxInstallerState.active=true;pcsxInstallerState.complete=false;pcsxInstallerState.success=false;
  pcsxInstallerState.progress=0.0f;
  pcsxInstallerState.status="Preparing download...";
 }
 pcsxInstallerState.worker=std::thread([destination,url](){
  namespace fs=std::filesystem;
  const fs::path parent=destination.parent_path();
#ifdef __APPLE__
  const fs::path archive=parent/"pcsx-redux-download.dmg";
#else
  const fs::path archive=parent/"pcsx-redux-download.zip";
#endif
  const fs::path staging=parent/"pcsx-redux-staging";
  const fs::path backup=parent/"pcsx-redux-previous";
  bool downloaded=false,extracted=false;
  std::string error;
  try{
   fs::create_directories(parent);
   std::error_code ec;
   if(!findPcsxReduxExecutable(destination).empty()){
    setPcsxInstallerProgress(1.0f,"PCSX-Redux is already installed. No download was needed.");
    std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
    pcsxInstallerState.active=false;pcsxInstallerState.complete=true;pcsxInstallerState.success=true;
    return;
   }
   fs::remove_all(staging,ec);fs::remove_all(backup,ec);fs::remove(archive,ec);
   const fs::path progressFile=parent/"pcsx-redux-download-progress.txt";
   fs::remove(progressFile,ec);
   setPcsxInstallerProgress(0.0f,"Downloading PCSX-Redux...");
   const std::string downloadCommand="curl -fL --progress-bar --stderr "+pcsxShellQuote(progressFile.string())+" --retry 2 --connect-timeout 30 --output "+pcsxShellQuote(archive.string())+" "+pcsxShellQuote(url);
   std::atomic<bool> downloadFinished{false};
   int downloadResult=-1;
   std::thread downloadThread([&](){downloadResult=runPcsxInstallerCommand(downloadCommand);downloadFinished.store(true);});
   while(!downloadFinished.load()){
    const float downloadProgress=readPcsxCurlProgress(progressFile);
    if(downloadProgress>=0.0f)setPcsxInstallerProgress(downloadProgress*0.80f,"Downloading PCSX-Redux... "+std::to_string(static_cast<int>(downloadProgress*100.0f))+"%");
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
   }
   downloadThread.join();
   fs::remove(progressFile,ec);
   if(downloadResult!=0)throw std::runtime_error("Download failed. Check your connection and try again.");
   downloaded=true;
   setPcsxInstallerProgress(0.82f,"Download complete. Preparing extraction...");
   fs::create_directories(staging);
   setPcsxInstallerProgress(0.84f,"Extracting emulator...");
#ifdef _WIN32
   const std::string ps="Expand-Archive -LiteralPath '"+pcsxPowerShellLiteral(archive.string())+"' -DestinationPath '"+pcsxPowerShellLiteral(staging.string())+"' -Force";
   const std::string extractCommand="powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -Command "+pcsxShellQuote(ps);
   if(runPcsxInstallerCommand(extractCommand)!=0)throw std::runtime_error("Could not extract the PCSX-Redux ZIP archive.");
#elif defined(__APPLE__)
   const fs::path mount=parent/"pcsx-redux-dmg-mount";
   fs::create_directories(mount);
   const std::string attach="hdiutil attach -nobrowse -readonly -quiet -mountpoint "+pcsxShellQuote(mount.string())+" "+pcsxShellQuote(archive.string());
   if(runPcsxInstallerCommand(attach)!=0)throw std::runtime_error("Could not mount the PCSX-Redux DMG.");
   const std::string copy="APP=$(find "+pcsxShellQuote(mount.string())+" -maxdepth 3 -name '*.app' -type d -print -quit) && [ -n \"$APP\" ] && ditto \"$APP\" "+pcsxShellQuote((staging/"PCSX-Redux.app").string());
   const int copyResult=runPcsxInstallerCommand(copy);
   const std::string detach="hdiutil detach "+pcsxShellQuote(mount.string())+" -quiet";
   runPcsxInstallerCommand(detach);fs::remove_all(mount,ec);
   if(copyResult!=0)throw std::runtime_error("The DMG did not contain a usable macOS application bundle.");
#else
   const std::string extractCommand="unzip -q -o "+pcsxShellQuote(archive.string())+" -d "+pcsxShellQuote(staging.string());
   if(std::system(extractCommand.c_str())!=0)throw std::runtime_error("Could not extract the PCSX-Redux ZIP archive. Ensure the unzip utility is installed.");
#endif
   extracted=true;
   setPcsxInstallerProgress(0.94f,"Extraction complete. Validating emulator...");
#ifndef _WIN32
   for(fs::recursive_directory_iterator it(staging,ec),end;!ec&&it!=end;it.increment(ec)){
    if(it->is_regular_file(ec)&&lowercase(it->path().filename().string())=="pcsx-redux")
     fs::permissions(it->path(),fs::perms::owner_exec|fs::perms::group_exec|fs::perms::others_exec,fs::perm_options::add,ec);
   }
#endif
   if(findPcsxReduxExecutable(staging).empty())throw std::runtime_error("The downloaded package did not contain the expected PCSX-Redux executable.");
   setPcsxInstallerProgress(0.97f,"Installing emulator files...");
   if(fs::exists(destination))fs::rename(destination,backup);
   fs::rename(staging,destination);
   fs::remove_all(backup,ec);
   fs::remove(archive,ec);
   if(ec||fs::exists(archive))throw std::runtime_error("PCSX-Redux was installed, but the downloaded archive could not be deleted.");
   setPcsxInstallerProgress(1.0f,"PCSX-Redux installed. The downloaded archive has been removed.");
  }catch(const std::exception& e){
   error=e.what();
   std::error_code ec;
   if(!downloaded)fs::remove(archive,ec);
   if(fs::exists(backup)&&!fs::exists(destination))fs::rename(backup,destination,ec);
   fs::remove_all(staging,ec);
   if(downloaded&&!extracted)error+=" The downloaded archive was kept for diagnosis.";
   setPcsxInstallerStatus(error);
  }
  {
   std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
   pcsxInstallerState.active=false;pcsxInstallerState.complete=true;pcsxInstallerState.success=error.empty();
  }
 });
}
static std::filesystem::path findPcsxReduxExecutable(const std::filesystem::path& root){
 std::error_code ec;
 if(!std::filesystem::exists(root,ec))return {};
#ifdef _WIN32
 std::filesystem::path launcher;
 for(std::filesystem::recursive_directory_iterator it(root,ec),end;!ec&&it!=end;it.increment(ec)){
  if(!it->is_regular_file(ec))continue;
  const std::string name=lowercase(it->path().filename().string());
  // The upstream Windows package includes a runtime-checking wrapper (pcsx-redux.exe)
  // and the actual emulator (pcsx-redux.main). Launch the emulator directly so its
  // hidden/no-console process flags and redirected output are not lost through a child.
  if(name=="pcsx-redux.main")return it->path();
  if(name=="pcsx-redux.exe"&&launcher.empty())launcher=it->path();
 }
 return launcher;
#else
 for(std::filesystem::recursive_directory_iterator it(root,ec),end;!ec&&it!=end;it.increment(ec)){
  if(it->is_regular_file(ec)&&it->path().filename()=="pcsx-redux")return it->path();
 }
 return {};
#endif
}
static const char* mkpsxisoDownloadUrl(){
#ifdef _WIN32
 return "https://github.com/Lameguy64/mkpsxiso/releases/download/v2.30/mkpsxiso-2.30-win64.zip";
#elif defined(__APPLE__)
 return "https://github.com/Lameguy64/mkpsxiso/releases/download/v2.30/mkpsxiso-2.30-Darwin.zip";
#elif defined(__linux__) && defined(__x86_64__)
 return "https://github.com/Lameguy64/mkpsxiso/releases/download/v2.30/mkpsxiso-2.30-Linux.zip";
#else
 return nullptr;
#endif
}
static std::filesystem::path findMkpsxisoExecutable(const std::filesystem::path& root){
 namespace fs=std::filesystem;
 std::error_code ec;
 if(!fs::exists(root,ec))return {};
 for(fs::recursive_directory_iterator it(root,ec),end;!ec&&it!=end;it.increment(ec)){
  if(!it->is_regular_file(ec))continue;
#ifdef _WIN32
  if(lowercase(it->path().filename().string())=="mkpsxiso.exe")return it->path();
#else
  if(it->path().filename()=="mkpsxiso")return it->path();
#endif
 }
 return {};
}
static void startMkpsxisoInstaller(const std::filesystem::path& destination,const std::string& url){
 {std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);if(pcsxInstallerState.active)return;}
 if(pcsxInstallerState.worker.joinable())pcsxInstallerState.worker.join();
 {
  std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
  if(pcsxInstallerState.active)return;
  pcsxInstallerState.active=true;pcsxInstallerState.complete=false;pcsxInstallerState.success=false;
  pcsxInstallerState.progress=0.0f;pcsxInstallerState.status="Preparing mkpsxiso download...";
 }
 pcsxInstallerState.worker=std::thread([destination,url](){
  namespace fs=std::filesystem;
  const fs::path parent=destination.parent_path();
  const fs::path archive=parent/"mkpsxiso-download.zip";
  const fs::path staging=parent/"mkpsxiso-staging";
  const fs::path backup=parent/"mkpsxiso-previous";
  bool downloaded=false,extracted=false;
  std::string error;
  try{
   fs::create_directories(parent);
   std::error_code ec;
   if(!findMkpsxisoExecutable(destination).empty()){
    setPcsxInstallerProgress(1.0f,"mkpsxiso is already installed.");
    std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
    pcsxInstallerState.active=false;pcsxInstallerState.complete=true;pcsxInstallerState.success=true;
    return;
   }
   fs::remove_all(staging,ec);fs::remove_all(backup,ec);fs::remove(archive,ec);
   const fs::path progressFile=parent/"mkpsxiso-download-progress.txt";
   fs::remove(progressFile,ec);
   setPcsxInstallerProgress(0.0f,"Downloading mkpsxiso...");
   const std::string command="curl -fL --progress-bar --stderr "+pcsxShellQuote(progressFile.string())+" --retry 2 --connect-timeout 30 --output "+pcsxShellQuote(archive.string())+" "+pcsxShellQuote(url);
   std::atomic<bool> finished{false};int result=-1;
   std::thread download([&](){result=runPcsxInstallerCommand(command);finished.store(true);});
   while(!finished.load()){
    const float value=readPcsxCurlProgress(progressFile);
    if(value>=0.0f)setPcsxInstallerProgress(value*0.80f,"Downloading mkpsxiso... "+std::to_string(static_cast<int>(value*100.0f))+"%");
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
   }
   download.join();fs::remove(progressFile,ec);
   if(result!=0)throw std::runtime_error("mkpsxiso download failed. Check your connection and retry.");
   downloaded=true;
   setPcsxInstallerProgress(0.82f,"Download complete. Extracting mkpsxiso...");
   fs::create_directories(staging);
#ifdef _WIN32
   const std::string ps="Expand-Archive -LiteralPath '"+pcsxPowerShellLiteral(archive.string())+"' -DestinationPath '"+pcsxPowerShellLiteral(staging.string())+"' -Force";
   if(runPcsxInstallerCommand("powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -Command "+pcsxShellQuote(ps))!=0)
    throw std::runtime_error("Could not extract the mkpsxiso ZIP archive.");
#else
   const std::string extract="unzip -q -o "+pcsxShellQuote(archive.string())+" -d "+pcsxShellQuote(staging.string());
   if(runPcsxInstallerCommand(extract)!=0)throw std::runtime_error("Could not extract mkpsxiso. Ensure unzip is installed.");
   for(fs::recursive_directory_iterator it(staging,ec),end;!ec&&it!=end;it.increment(ec)){
    if(it->is_regular_file(ec)&&it->path().filename()=="mkpsxiso")
     fs::permissions(it->path(),fs::perms::owner_exec|fs::perms::group_exec|fs::perms::others_exec,fs::perm_options::add,ec);
   }
#endif
   extracted=true;
   setPcsxInstallerProgress(0.94f,"Validating mkpsxiso...");
   const fs::path foundExecutable=findMkpsxisoExecutable(staging);
   if(foundExecutable.empty())throw std::runtime_error("The downloaded archive did not contain the mkpsxiso executable.");
#ifdef _WIN32
   const fs::path rootExecutable=staging/"mkpsxiso.exe";
#else
   const fs::path rootExecutable=staging/"mkpsxiso";
#endif
   if(foundExecutable!=rootExecutable){
    fs::copy_file(foundExecutable,rootExecutable,fs::copy_options::overwrite_existing);
#ifndef _WIN32
    fs::permissions(rootExecutable,fs::perms::owner_exec|fs::perms::group_exec|fs::perms::others_exec,fs::perm_options::add,ec);
#endif
   }
   setPcsxInstallerProgress(0.97f,"Installing mkpsxiso...");
   if(fs::exists(destination))fs::rename(destination,backup);
   fs::rename(staging,destination);
   fs::remove_all(backup,ec);ec.clear();fs::remove(archive,ec);
   if(ec||fs::exists(archive))throw std::runtime_error("mkpsxiso installed, but its ZIP archive could not be deleted.");
   setPcsxInstallerProgress(1.0f,"mkpsxiso installed. Download archive removed.");
  }catch(const std::exception& e){
   error=e.what();std::error_code ec;
   if(!downloaded)fs::remove(archive,ec);
   if(fs::exists(backup)&&!fs::exists(destination))fs::rename(backup,destination,ec);
   fs::remove_all(staging,ec);
   if(downloaded&&!extracted)error+=" The ZIP archive was kept for diagnosis.";
   setPcsxInstallerStatus(error);
  }
  std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);
  pcsxInstallerState.active=false;pcsxInstallerState.complete=true;pcsxInstallerState.success=error.empty();
 });
}
static std::filesystem::path pcsxInstallRoot(const std::filesystem::path& executable){
 std::error_code ec;
 auto path=executable;
 if(std::filesystem::is_regular_file(path,ec)||(!std::filesystem::exists(path,ec)&&path.filename()=="pcsx-redux"))path=path.parent_path();
 while(!path.empty()&&path.filename()!="pcsx-redux"&&path.has_parent_path())path=path.parent_path();
 return path.filename()=="pcsx-redux"?path:executable.parent_path();
}
EditorUI::EditorUI(Workspace& w,const std::filesystem::path& temporaryDirectory):workspace_(w){
 registerEditorSettingsHandler();
 temporaryDirectory_=temporaryDirectory.empty()?std::filesystem::current_path()/"temp":temporaryDirectory;
 applicationDirectory_=temporaryDirectory_.parent_path();
 if(applicationDirectory_.empty())applicationDirectory_=std::filesystem::current_path();
 historyLogPath_=temporaryDirectory_/"cevc-temp-history.txt";
 historySnapshotDirectory_=historyLogPath_.parent_path()/"cevc-temp-history-snapshots";
 const auto emulatorDirectory=applicationDirectory_/"emu"/"pcsx-redux";
 // Resolve the actual emulator binary during startup. The Windows package's
 // pcsx-redux.exe is a wrapper; pcsx-redux.main is the process that owns the
 // shared-display mapping. Previously this resolution happened only while
 // Extra Tools Installer was open, making Play depend on that window.
 auto emulatorExecutable=findPcsxReduxExecutable(emulatorDirectory);
 if(emulatorExecutable.empty()){
#ifdef _WIN32
  emulatorExecutable=emulatorDirectory/"pcsx-redux.exe";
#else
  emulatorExecutable=emulatorDirectory/"pcsx-redux";
#endif
 }
 std::snprintf(pcsxExecutablePath_,sizeof(pcsxExecutablePath_),"%s",emulatorExecutable.string().c_str());
}
EditorUI::~EditorUI(){
 stopPlaySession();
 clearHistoryLog();
 if(pcsxTexture_)GL::DeleteTextures(1,&pcsxTexture_);
}
void EditorUI::handleDroppedFiles(int count,const char** paths){
 for(int i=0;i<count;++i){
  if(!paths||!paths[i])continue;
  const std::string droppedPathText(paths[i]);
  std::filesystem::path droppedPath=std::filesystem::u8path(droppedPathText);
  std::string extension=droppedPath.extension().string();
  std::transform(extension.begin(),extension.end(),extension.begin(),[](unsigned char ch){return static_cast<char>(std::tolower(ch));});
  if(extension!=".nsf")continue;
  if(droppedPathText.size()>=sizeof(path_)){
   status_="Dropped NSF path is too long to fit in the file path field.";
   return;
  }
  std::snprintf(path_,sizeof(path_),"%s",droppedPathText.c_str());
  openDialog_=false;
  versionDialog_=true;
  centerVersionDialog_=true;
  status_="NSF dropped: choose its Crash game version to continue.";
  return;
 }
 status_="No NSF file found in the dropped files.";
}
bool EditorUI::loadLevel(const std::filesystem::path& file,std::string& error){
 Crash::NsfArchive archive;if(!archive.load(file,error)){Diagnostics::log(DiagnosticLevel::Error,"Failed to load NSF: "+error);return false;}if(pendingVersion_==GameVersion::Crash2||pendingVersion_==GameVersion::Crash3BetaMAY14||pendingVersion_==GameVersion::Crash3)archive.decodeZones(pendingVersion_==GameVersion::Crash3);archive.decodeGools(nsfGoolVersion(pendingVersion_));if(pendingVersion_==GameVersion::Crash2||pendingVersion_==GameVersion::Crash3)archive.decodeAnimationModels(pendingVersion_==GameVersion::Crash3);
 auto sidecar=findNsdSidecar(file);Crash::NsdFile level;std::string nsdError;
 bool haveNsd=level.load(sidecar,nsdVariant(pendingVersion_),nsdError);
 if(haveNsd)for(const auto&warning:level.validationWarnings())Diagnostics::log(DiagnosticLevel::Warning,warning);
 if(!workspace_.open(file.parent_path(),error)){Diagnostics::log(DiagnosticLevel::Error,"Failed to open level workspace: "+error);return false;}
 invalidateBlueprintAnalysisCache();nsf_=std::move(archive);cameraListStructureChanged_=false;cameraListBufferReady_.fill(false);cameraListChunk_=-1;cameraListEntry_=-1;cameraListEntity_=-1;sceneCameraInitialized_=false;sceneCameraChunk_=-1;sceneCameraEntry_=-1;viewerChunk_=-1;viewerEntry_=-1;nsfPath_=file;nsdPath_=sidecar;nsdValid_=haveNsd;if(haveNsd)nsd_=std::move(level);
 std::string exclusionLoadError;if(!loadZoneAnimationExclusions(exclusionLoadError)){Diagnostics::log(DiagnosticLevel::Warning,"Could not load Zone animation exclusions: "+exclusionLoadError);}
 nsfValid_=true;boneRigBones_.clear();boneRigJoints_.clear();boneRigSelectedEndpoints_.clear();boneRigSelectedBones_.clear();boneRigModelEid_=0;boneRigAnimationEid_=0;selectedChunk_=-1;selectedSpawn_=-1;selectedEntry_=-1;selectedEntity_=-1;gameVersion_=pendingVersion_;workspace_.selectResource(file.string());resetUndoHistory();
 status_=std::string("Loaded ")+versionName(gameVersion_)+" NSF ("+std::to_string(nsf_.chunks().size())+" chunks).";
 if(!haveNsd){status_+=" Matching NSD unavailable: "+nsdError;Diagnostics::log(DiagnosticLevel::Warning,"Matching NSD unavailable: "+nsdError);}
 editorPreferences.lastNsfPath=file.string();
 std::snprintf(path_,sizeof(path_),"%s",editorPreferences.lastNsfPath.c_str());
 ImGui::MarkIniSettingsDirty();
 Diagnostics::log(DiagnosticLevel::Info,std::string("Loaded ")+versionName(gameVersion_)+" NSF with "+std::to_string(nsf_.chunks().size())+" chunks.");
 return true;
}
bool EditorUI::saveFiles(){
 if(!nsfValid_||!nsdValid_){status_="Save requires both the NSF and its matching NSD.";Diagnostics::log(DiagnosticLevel::Warning,status_);return false;}
 std::string error;
 std::vector<std::uint8_t> nsdBytes,nsfBytes;
 if(!nsd_.saveBytes(nsdBytes,error)){status_="Save failed (NSD serialization): "+error;Diagnostics::log(DiagnosticLevel::Error,status_);return false;}
 if(!nsf_.commitAnimationEdits(error)){const auto marker=error.find(" [chunk=");int failedChunk=-1,failedEntry=-1;if(marker!=std::string::npos&&std::sscanf(error.c_str()+marker," [chunk=%d,entry=%d]",&failedChunk,&failedEntry)==2&&failedChunk>=0&&failedEntry>=0){chunkExpansionDialog_=true;chunkExpansionOperation_=3;chunkExpansionSourceChunk_=failedChunk;chunkExpansionSourceEntry_=failedEntry;status_="Animation payload expansion needs more room in its current NSF chunk. Choose whether to move that animation entry to a fresh chunk and retry saving.";Diagnostics::log(DiagnosticLevel::Warning,status_);return false;}status_="Save failed (NSF animation encoding): "+error;Diagnostics::log(DiagnosticLevel::Error,status_);return false;}
 if(!nsf_.saveUncompressedBytes(nsfBytes,error)){status_="Save failed (NSF serialization): "+error;Diagnostics::log(DiagnosticLevel::Error,status_);return false;}
 std::string dateStamp;
 if(editorPreferences.createDatedBackup){
  const std::time_t now=std::time(nullptr);std::tm localTime{};
#ifdef _WIN32
  localtime_s(&localTime,&now);
#else
  localtime_r(&now,&localTime);
#endif
  char date[11];if(std::strftime(date,sizeof(date),"%Y-%m-%d",&localTime)==0){status_="Could not format the save archive date.";Diagnostics::log(DiagnosticLevel::Error,status_);return false;}dateStamp=date;
 }
 if(!saveFilePair(nsfPath_,nsfBytes,nsdPath_,nsdBytes,editorPreferences.createBakBackup,editorPreferences.createDatedBackup,dateStamp,error)){
  status_="Save failed: "+error;Diagnostics::log(DiagnosticLevel::Error,status_);return false;
 }
 status_="Saved NSF and NSD.";
 if(editorPreferences.createBakBackup&&editorPreferences.createDatedBackup)status_="Saved NSF and NSD with .bak backups and dated archives.";
 else if(editorPreferences.createBakBackup)status_="Saved NSF and NSD with .bak backups.";
 else if(editorPreferences.createDatedBackup)status_="Saved NSF and NSD with dated archives.";
 Diagnostics::log(DiagnosticLevel::Info,status_);
 return true;
}
bool EditorUI::saveHistorySnapshot(std::size_t stateIndex,const EditorSnapshot& snapshot){
 if(historySnapshotDirectory_.empty())return false;
 std::error_code ec;std::filesystem::create_directories(historySnapshotDirectory_,ec);if(ec)return false;
 const auto path=historySnapshotDirectory_/(std::string("state-")+std::to_string(stateIndex)+".bin");
 std::vector<std::uint8_t>nsfBytes,nsdBytes;std::string error;
 std::vector<std::uint8_t>poseBytes;
 if(!snapshot.nsf.saveUncompressedSourceBytes(nsfBytes,error)||!snapshot.nsf.saveAnimationEditOverlay(poseBytes,error))return false;
 if(nsdValid_&&!snapshot.nsd.saveBytes(nsdBytes,error))return false;
 std::ofstream out(path,std::ios::binary|std::ios::trunc);if(!out)return false;
 const std::uint32_t magic=0x48435645U,version=3U;
 const std::uint8_t hasNsd=nsdValid_?1U:0U;
 auto write=[&](const auto&value){out.write(reinterpret_cast<const char*>(&value),sizeof(value));};
 auto writeBytes=[&](const std::vector<std::uint8_t>&bytes){const std::uint64_t size=bytes.size();write(size);if(size)out.write(reinterpret_cast<const char*>(bytes.data()),static_cast<std::streamsize>(size));};
 write(magic);write(version);write(hasNsd);writeBytes(nsfBytes);writeBytes(nsdBytes);writeBytes(poseBytes);
 const std::uint64_t boneCount=snapshot.bones.size();write(boneCount);
 for(const auto&bone:snapshot.bones){
  const std::uint64_t nameSize=bone.name.size(),vertexCount=bone.vertices.size(),rotationCount=bone.frameRotations.size();
  write(nameSize);if(nameSize)out.write(bone.name.data(),static_cast<std::streamsize>(nameSize));
  write(vertexCount);for(int vertex:bone.vertices)write(vertex);
  write(bone.parentBone);write(bone.pivotX);write(bone.pivotY);write(bone.pivotZ);write(bone.pivotInitialized);
  write(rotationCount);for(const auto&[frame,rotation]:bone.frameRotations){write(frame);out.write(reinterpret_cast<const char*>(rotation.data()),static_cast<std::streamsize>(sizeof(float)*rotation.size()));}
 }
 const std::uint64_t jointCount=snapshot.joints.size();write(jointCount);
 for(const auto&joint:snapshot.joints){const std::uint64_t nameSize=joint.name.size();write(nameSize);if(nameSize)out.write(joint.name.data(),static_cast<std::streamsize>(nameSize));write(joint.boneA);write(joint.endpointA);write(joint.boneB);write(joint.endpointB);}
 out.flush();if(!out)return false;
 if(stateIndex>=historySnapshotPaths_.size())historySnapshotPaths_.resize(stateIndex+1U);
 historySnapshotPaths_[stateIndex]=path;return true;
}
bool EditorUI::loadHistorySnapshot(std::size_t stateIndex,EditorSnapshot& snapshot){
 if(stateIndex>=historySnapshotPaths_.size()||historySnapshotPaths_[stateIndex].empty())return false;
 std::ifstream in(historySnapshotPaths_[stateIndex],std::ios::binary);if(!in)return false;
 auto read=[&](auto&value){in.read(reinterpret_cast<char*>(&value),sizeof(value));return static_cast<bool>(in);};
 auto readBytes=[&](std::vector<std::uint8_t>&bytes){std::uint64_t size=0;if(!read(size)||size>1024ULL*1024ULL*1024ULL)return false;bytes.resize(static_cast<std::size_t>(size));if(size)in.read(reinterpret_cast<char*>(bytes.data()),static_cast<std::streamsize>(size));return static_cast<bool>(in);};
 std::uint32_t magic=0,version=0;std::uint8_t hasNsd=0;std::string error;
 std::vector<std::uint8_t>nsfBytes,nsdBytes,poseBytes;
 if(!read(magic)||!read(version)||magic!=0x48435645U||(version!=1U&&version!=2U&&version!=3U)||!read(hasNsd)||!readBytes(nsfBytes)||!readBytes(nsdBytes))return false;
 if(version>=2U&&!readBytes(poseBytes))return false;
 Crash::NsfArchive archive;if(!archive.loadBytes(nsfBytes,error))return false;
 if(gameVersion_==GameVersion::Crash2||gameVersion_==GameVersion::Crash3BetaMAY14||gameVersion_==GameVersion::Crash3)archive.decodeZones(gameVersion_==GameVersion::Crash3);
 archive.decodeGools(nsfGoolVersion(gameVersion_));
 if(gameVersion_==GameVersion::Crash2||gameVersion_==GameVersion::Crash3)archive.decodeAnimationModels(gameVersion_==GameVersion::Crash3);
 if(version>=2U&&!archive.loadAnimationEditOverlay(poseBytes,error))return false;
 Crash::NsdFile level;if(hasNsd&&!level.loadBytes(nsdBytes,nsdVariant(gameVersion_),error))return false;
 std::uint64_t boneCount=0;if(!read(boneCount)||boneCount>100000U)return false;
 std::vector<BoneRigBone>bones;bones.reserve(static_cast<std::size_t>(boneCount));
 for(std::uint64_t i=0;i<boneCount;++i){
  BoneRigBone bone;std::uint64_t nameSize=0,vertexCount=0,rotationCount=0;
  if(!read(nameSize)||nameSize>1024U*1024U)return false;bone.name.resize(static_cast<std::size_t>(nameSize));if(nameSize)in.read(bone.name.data(),static_cast<std::streamsize>(nameSize));
  if(!in||!read(vertexCount)||vertexCount>10000000U)return false;bone.vertices.resize(static_cast<std::size_t>(vertexCount));for(int&vertex:bone.vertices)if(!read(vertex))return false;
  if(!read(bone.parentBone)||!read(bone.pivotX)||!read(bone.pivotY)||!read(bone.pivotZ)||!read(bone.pivotInitialized)||!read(rotationCount)||rotationCount>10000000U)return false;
  for(std::uint64_t j=0;j<rotationCount;++j){std::uint64_t frame=0;std::array<float,3>rotation{};if(!read(frame))return false;in.read(reinterpret_cast<char*>(rotation.data()),static_cast<std::streamsize>(sizeof(float)*rotation.size()));if(!in)return false;bone.frameRotations.emplace(frame,rotation);}
  bones.push_back(std::move(bone));
 }
 std::vector<BoneRigJoint>joints;
 if(version>=3U){std::uint64_t count=0;if(!read(count)||count>16384U)return false;for(std::uint64_t i=0;i<count;++i){BoneRigJoint joint;std::uint64_t nameSize=0;if(!read(nameSize)||nameSize>1024U*1024U)return false;joint.name.resize(static_cast<std::size_t>(nameSize));if(nameSize)in.read(joint.name.data(),static_cast<std::streamsize>(nameSize));if(!read(joint.boneA)||!read(joint.endpointA)||!read(joint.boneB)||!read(joint.endpointB))return false;joints.push_back(std::move(joint));}}
 snapshot.nsf=std::move(archive);snapshot.nsd=std::move(level);snapshot.bones=std::move(bones);snapshot.joints=std::move(joints);return static_cast<bool>(in);
}
void EditorUI::restoreHistoryState(std::size_t stateIndex){
 EditorSnapshot restored;if(!loadHistorySnapshot(stateIndex,restored)){status_="Could not restore history state "+std::to_string(stateIndex)+". The temporary snapshot may be missing or damaged.";return;}
 undoBaseline_=std::move(restored);boneRigBones_=undoBaseline_.bones;boneRigJoints_=undoBaseline_.joints;nsf_=undoBaseline_.nsf;nsd_=undoBaseline_.nsd;nsdValid_=false;cameraListStructureChanged_=false;cameraListBufferReady_.fill(false);
 if(stateIndex<historySnapshotPaths_.size()){
  std::ifstream in(historySnapshotPaths_[stateIndex],std::ios::binary);std::uint32_t magic=0,version=0;std::uint8_t hasNsd=0;in.read(reinterpret_cast<char*>(&magic),4);in.read(reinterpret_cast<char*>(&version),4);in.read(reinterpret_cast<char*>(&hasNsd),1);nsdValid_=hasNsd!=0;
 }
 historyCursor_=stateIndex;refreshUndoBaselineBytes();
 animationSelectedVertices_.clear();animationSelectedVertex_=-1;animationSelectedFace_=-1;animationHoveredFace_=-1;animationPlaying_=false;
 writeHistoryLog();
}
void EditorUI::refreshUndoBaselineBytes(){
 undoNsfBytes_.clear();undoNsfPoseBytes_.clear();undoNsdBytes_.clear();std::string error;
 if(nsfValid_){nsf_.saveUncompressedSourceBytes(undoNsfBytes_,error);nsf_.saveAnimationEditOverlay(undoNsfPoseBytes_,error);}
 if(nsdValid_)nsd_.saveBytes(undoNsdBytes_,error);
 undoBaseline_.nsf=nsf_;undoBaseline_.nsd=nsd_;undoBaseline_.bones=boneRigBones_;undoBaseline_.joints=boneRigJoints_;undoBaselineValid_=nsfValid_;
}
void EditorUI::resetUndoHistory(){
 historyLabels_.clear();historySnapshotPaths_.clear();historyCursor_=0;undoBaselineValid_=false;undoNsfBytes_.clear();undoNsfPoseBytes_.clear();undoNsdBytes_.clear();clearHistoryLog();
 if(!nsfValid_)return;
 std::string error;
 if(!nsf_.saveUncompressedSourceBytes(undoNsfBytes_,error)||!nsf_.saveAnimationEditOverlay(undoNsfPoseBytes_,error))return;
 if(nsdValid_&&!nsd_.saveBytes(undoNsdBytes_,error)){undoNsfBytes_.clear();undoNsfPoseBytes_.clear();undoNsdBytes_.clear();return;}
 undoBaseline_.nsf=nsf_;undoBaseline_.nsd=nsd_;undoBaseline_.bones=boneRigBones_;undoBaseline_.joints=boneRigJoints_;undoBaselineValid_=true;
 historyLabels_.push_back("Original file state");
 if(!saveHistorySnapshot(0U,undoBaseline_)){historyLabels_.clear();undoBaselineValid_=false;status_="Could not create the temporary original-state history snapshot.";}
 writeHistoryLog();
}
void EditorUI::trackUndoHistory(){
 if(!nsfValid_||!undoBaselineValid_||ImGui::IsMouseDown(ImGuiMouseButton_Left))return;
 if(!ImGui::IsAnyItemActive()&&!ImGui::IsMouseReleased(ImGuiMouseButton_Left)&&!ImGui::IsMouseReleased(ImGuiMouseButton_Right))return;
 std::vector<std::uint8_t>nsfBytes,nsfPoseBytes,nsdBytes;std::string error;
 if(!nsf_.saveUncompressedSourceBytes(nsfBytes,error)||!nsf_.saveAnimationEditOverlay(nsfPoseBytes,error))return;
 if(nsdValid_&&!nsd_.saveBytes(nsdBytes,error))return;
 bool jointsEqual=boneRigJoints_.size()==undoBaseline_.joints.size();
 if(jointsEqual)for(std::size_t i=0;i<boneRigJoints_.size();++i){const auto&a=boneRigJoints_[i];const auto&b=undoBaseline_.joints[i];if(a.name!=b.name||a.boneA!=b.boneA||a.endpointA!=b.endpointA||a.boneB!=b.boneB||a.endpointB!=b.endpointB){jointsEqual=false;break;}}
 bool bonesEqual=boneRigBones_.size()==undoBaseline_.bones.size();
 if(bonesEqual)for(std::size_t i=0;i<boneRigBones_.size();++i){
  const auto&a=boneRigBones_[i];const auto&b=undoBaseline_.bones[i];
  bool restVerticesEqual=a.frameRestVertices.size()==b.frameRestVertices.size();
  if(restVerticesEqual){
   auto ai=a.frameRestVertices.begin(),bi=b.frameRestVertices.begin();
   for(;ai!=a.frameRestVertices.end();++ai,++bi){
    if(ai->first!=bi->first||ai->second.size()!=bi->second.size()){restVerticesEqual=false;break;}
    for(std::size_t v=0;v<ai->second.size();++v){
     const auto&av=ai->second[v];const auto&bv=bi->second[v];
     if(av.x!=bv.x||av.y!=bv.y||av.z!=bv.z){restVerticesEqual=false;break;}
    }
    if(!restVerticesEqual)break;
   }
  }
  if(a.name!=b.name||a.vertices!=b.vertices||a.parentBone!=b.parentBone||a.pivotX!=b.pivotX||a.pivotY!=b.pivotY||a.pivotZ!=b.pivotZ||a.pivotInitialized!=b.pivotInitialized||a.frameRotations!=b.frameRotations||a.frameRestOffsets!=b.frameRestOffsets||!restVerticesEqual){bonesEqual=false;break;}
 }
 if(nsfBytes==undoNsfBytes_&&nsfPoseBytes==undoNsfPoseBytes_&&nsdBytes==undoNsdBytes_&&bonesEqual&&jointsEqual)return;
 if(historyCursor_+1U<historyLabels_.size()){
  for(std::size_t i=historyCursor_+1U;i<historySnapshotPaths_.size();++i){std::error_code ec;std::filesystem::remove(historySnapshotPaths_[i],ec);}
  historyLabels_.resize(historyCursor_+1U);historySnapshotPaths_.resize(historyCursor_+1U);
 }
 std::string actionLabel=status_;
 if(actionLabel.empty()||actionLabel=="Ready — open a Crash 2 level archive."||actionLabel=="Undo completed."||actionLabel=="Redo completed.")actionLabel="Edit NSF data";
 std::replace(actionLabel.begin(),actionLabel.end(),'\n',' ');std::replace(actionLabel.begin(),actionLabel.end(),'\r',' ');
 EditorSnapshot next;next.nsf=nsf_;next.nsd=nsd_;next.bones=boneRigBones_;next.joints=boneRigJoints_;
 const std::size_t nextIndex=historyLabels_.size();
 if(!saveHistorySnapshot(nextIndex,next)){status_="History snapshot could not be written to the temporary folder; the action was not added to Action History.";return;}
 historyLabels_.push_back(actionLabel);historyCursor_=nextIndex;
 undoBaseline_=std::move(next);undoNsfBytes_=std::move(nsfBytes);undoNsfPoseBytes_=std::move(nsfPoseBytes);undoNsdBytes_=std::move(nsdBytes);writeHistoryLog();
}
void EditorUI::clearHistoryLog(){
 historyLabels_.clear();historySnapshotPaths_.clear();historyCursor_=0;
 std::error_code ec;if(!historySnapshotDirectory_.empty())std::filesystem::remove_all(historySnapshotDirectory_,ec);
 if(!historyLogPath_.empty())std::filesystem::remove(historyLogPath_,ec);
}
void EditorUI::writeHistoryLog(){
 if(historyLogPath_.empty())return;
 std::error_code ec;std::filesystem::create_directories(historyLogPath_.parent_path(),ec);if(ec)return;
 std::ofstream out(historyLogPath_,std::ios::trunc);if(!out)return;
 out<<"CrashEdit-VC session action history\n";
 out<<"[x] = current or earlier state; [ ] = a state available through Redo.\n";
 for(std::size_t i=0;i<historyLabels_.size();++i){std::string label=historyLabels_[i];for(char&ch:label)if(ch=='\n'||ch=='\r')ch=' ';out<<(i<=historyCursor_?"[x] ":"[ ] ")<<(i==0?std::string("0. "):std::to_string(i)+". ")<<label<<"\n";}
}
void EditorUI::jumpToHistory(std::size_t stateIndex){restoreHistoryState(stateIndex);}

void EditorUI::drawActionHistory(){
 ImGui::Begin("Action History");
 if(!nsfValid_)ImGui::TextDisabled("Open an NSF archive to begin recording edits.");
 else if(historyLabels_.empty())ImGui::TextDisabled("No editing actions recorded yet.");
 else{
  ImGui::TextDisabled("%zu states | current state %zu",historyLabels_.size(),historyCursor_);
  ImGui::Separator();
  for(std::size_t i=0;i<historyLabels_.size();++i){
   ImGui::PushID(static_cast<int>(i));
   const bool applied=i<=historyCursor_,current=i==historyCursor_;
   const float width=std::max(1.0f,ImGui::GetContentRegionAvail().x);
   const std::string label=(applied?"[x] ":"[ ] ")+(i==0?std::string("0. "):std::to_string(i)+". ")+historyLabels_[i];
   const float wrapWidth=std::max(1.0f,width-12.0f);
   const ImVec2 textSize=ImGui::CalcTextSize(label.c_str(),nullptr,false,wrapWidth);
   const float rowHeight=std::max(ImGui::GetTextLineHeight(),textSize.y)+6.0f;
   const ImVec2 rowStart=ImGui::GetCursorScreenPos();
   if(current)ImGui::PushStyleColor(ImGuiCol_Header,ImVec4(0.18f,0.34f,0.52f,1.0f));
   if(ImGui::Selectable("##history-state",current,ImGuiSelectableFlags_None,ImVec2(width,rowHeight)))jumpToHistory(i);
   if(current)ImGui::PopStyleColor();
   const ImVec2 textPos(rowStart.x+4.0f,rowStart.y+3.0f);
   ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(),ImGui::GetFontSize(),textPos,ImGui::GetColorU32(current?ImGuiCol_Text:ImGuiCol_Text),label.c_str(),nullptr,wrapWidth);
   ImGui::PopID();
  }
 }
 ImGui::End();
}
void EditorUI::rebuildZoneAnimationExclusions(){
 zoneExcludedAnimationNames_.clear();zoneExcludedAnimationEids_.clear();zonePausedAnimationNames_.clear();zonePausedAnimationEids_.clear();
 auto parse=[&](const char*text,std::vector<std::string>&names,std::vector<std::uint32_t>&eids){
  std::istringstream input(text);std::string line;
  while(std::getline(input,line)){
   const auto first=line.find_first_not_of(" \t\r\n");if(first==std::string::npos)continue;
   const auto last=line.find_last_not_of(" \t\r\n");line=line.substr(first,last-first+1U);
   if(line.empty()||line[0]=='#'||line.rfind("//",0)==0)continue;
   if(std::find(names.begin(),names.end(),line)==names.end())names.push_back(line);
   if(line.size()==5U){try{const auto eid=Crash::eNameToEid(line);if(Crash::isValidEid(eid)&&std::find(eids.begin(),eids.end(),eid)==eids.end())eids.push_back(eid);}catch(const std::exception&){}}
  }
 };
 parse(zoneAnimationExclusionText_,zoneExcludedAnimationNames_,zoneExcludedAnimationEids_);
 parse(zoneAnimationPauseText_,zonePausedAnimationNames_,zonePausedAnimationEids_);
}
bool EditorUI::loadZoneAnimationExclusions(std::string& error){
 zoneAnimationExclusionText_[0]='\0';zoneAnimationPauseText_[0]='\0';
 if(nsfPath_.empty())return true;
 const auto exclusionFile=std::filesystem::current_path()/"data"/(nsfPath_.stem().string()+"-excludedanims.txt");std::error_code ec;
 if(!std::filesystem::is_regular_file(exclusionFile,ec)){rebuildZoneAnimationExclusions();return true;}
 std::ifstream input(exclusionFile,std::ios::binary);if(!input){error="could not open "+exclusionFile.string();return false;}
 std::string contents((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());if(input.bad()){error="failed while reading "+exclusionFile.string();return false;}
 const std::string legacyHeader="CRASHEDIT_ZONE_ANIMATION_EXCLUSIONS 1";
 if(contents.rfind(legacyHeader,0)==0){
  std::istringstream legacy(contents.substr(legacyHeader.size()));std::string token,converted;
  while(legacy>>token){if(!token.empty()&&token[0]=='#'){std::string rest;std::getline(legacy,rest);continue;}try{std::size_t consumed=0;const auto value=std::stoull(token,&consumed,16);if(consumed!=token.size()||value>0xffffffffULL||!Crash::isValidEid(static_cast<std::uint32_t>(value)))continue;converted+=Crash::eidToEName(static_cast<std::uint32_t>(value));converted+='\n';}catch(const std::exception&){}}
  contents=std::move(converted);
 }
 std::string excludeText,pauseText;enum class Section{Legacy,Exclude,Pause};Section section=Section::Legacy;std::istringstream lines(contents);std::string line;
 while(std::getline(lines,line)){
  const auto first=line.find_first_not_of(" \t\r");if(first==std::string::npos)continue;const auto last=line.find_last_not_of(" \t\r");const std::string trimmed=line.substr(first,last-first+1U);
  if(trimmed=="[Exclude]"){section=Section::Exclude;continue;}if(trimmed=="[Pause]"){section=Section::Pause;continue;}
  if(trimmed.size()>2&&trimmed.front()=='['&&trimmed.back()==']'){section=Section::Exclude;continue;}
  if(section==Section::Pause){pauseText+=line+'\n';}else{excludeText+=line+'\n';}
 }
 if(excludeText.size()>=sizeof(zoneAnimationExclusionText_)||pauseText.size()>=sizeof(zoneAnimationPauseText_)){error="animation list text is too large for the editor buffers.";return false;}
 std::memcpy(zoneAnimationExclusionText_,excludeText.data(),excludeText.size());zoneAnimationExclusionText_[excludeText.size()]='\0';
 std::memcpy(zoneAnimationPauseText_,pauseText.data(),pauseText.size());zoneAnimationPauseText_[pauseText.size()]='\0';rebuildZoneAnimationExclusions();return true;
}
bool EditorUI::saveZoneAnimationExclusions(){
 if(!nsfValid_||nsfPath_.empty()){status_="Open a level before saving animation lists.";return false;}
 const auto dataDirectory=std::filesystem::current_path()/"data";const auto exclusionFile=dataDirectory/(nsfPath_.stem().string()+"-excludedanims.txt");const auto temporaryFile=std::filesystem::path(exclusionFile.string()+".tmp");
 std::error_code ec;std::filesystem::create_directories(dataDirectory,ec);if(ec){status_="Could not create data directory: "+ec.message();return false;}
 std::ofstream output(temporaryFile,std::ios::binary|std::ios::trunc);bool saved=static_cast<bool>(output);
 if(saved){output<<"[Exclude]\n"<<zoneAnimationExclusionText_;if(std::strlen(zoneAnimationExclusionText_)>0&&zoneAnimationExclusionText_[std::strlen(zoneAnimationExclusionText_)-1]!='\n')output<<'\n';output<<"\n[Pause]\n"<<zoneAnimationPauseText_;if(std::strlen(zoneAnimationPauseText_)>0&&zoneAnimationPauseText_[std::strlen(zoneAnimationPauseText_)-1]!='\n')output<<'\n';output.flush();saved=static_cast<bool>(output);output.close();}
 if(saved){
#ifdef _WIN32
  saved=MoveFileExW(temporaryFile.c_str(),exclusionFile.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
  std::error_code renameError;std::filesystem::rename(temporaryFile,exclusionFile,renameError);saved=!renameError;
#endif
 }
 if(!saved){std::error_code cleanupError;std::filesystem::remove(temporaryFile,cleanupError);}
 status_=saved?"Saved Zone animation lists: "+exclusionFile.filename().string():"Could not save Zone animation lists: "+exclusionFile.string();if(saved)Diagnostics::log(DiagnosticLevel::Info,status_);else Diagnostics::log(DiagnosticLevel::Error,status_);return saved;
}
void EditorUI::drawZoneDetails(){
 if(ImGuiWindow*hierarchy=ImGui::FindWindowByName("Resource Hierarchy"))if(hierarchy->DockNode)ImGui::SetNextWindowDockID(hierarchy->DockNode->ID,ImGuiCond_FirstUseEver);
 if(!ImGui::Begin("Zone Details")){ImGui::End();return;}
 if(!nsfValid_){ImGui::TextDisabled("Open an NSF level to configure Zone animation lists.");ImGui::End();return;}
 ImGui::TextUnformatted("Zone Animation Lists");
 ImGui::TextWrapped("Use separate lists for animations to freeze at their first frame and animations to fully exclude from the Zone Viewer. Names are case-sensitive; one per line.");
 ImGui::Spacing();
 if(ImGui::Button("Load")){std::string error;if(loadZoneAnimationExclusions(error))status_="Loaded Zone animation lists for "+nsfPath_.stem().string()+".";else{status_="Could not load Zone animation lists: "+error;Diagnostics::log(DiagnosticLevel::Warning,status_);}}
 ImGui::SameLine();if(ImGui::Button("Save"))saveZoneAnimationExclusions();ImGui::Separator();
 ImGui::Text("Paused animations (%zu)",zonePausedAnimationNames_.size());
 if(ImGui::InputTextMultiline("##ZoneAnimationPauseText",zoneAnimationPauseText_,sizeof(zoneAnimationPauseText_),ImVec2(-FLT_MIN,150.0f)))rebuildZoneAnimationExclusions();
 ImGui::Spacing();ImGui::Text("Excluded animations (%zu)",zoneExcludedAnimationNames_.size());
 if(ImGui::InputTextMultiline("##ZoneAnimationExcludeText",zoneAnimationExclusionText_,sizeof(zoneAnimationExclusionText_),ImVec2(-FLT_MIN,150.0f)))rebuildZoneAnimationExclusions();
 ImGui::Separator();const auto sidecar=std::filesystem::current_path()/"data"/(nsfPath_.stem().string()+"-excludedanims.txt");ImGui::TextDisabled("Sidecar: %s",sidecar.string().c_str());ImGui::End();
}
void EditorUI::undo(){if(historyCursor_>0)restoreHistoryState(historyCursor_-1U);}
void EditorUI::redo(){if(historyCursor_+1U<historyLabels_.size())restoreHistoryState(historyCursor_+1U);}
void EditorUI::draw(){
 const ImGuiIO&historyIo=ImGui::GetIO();
 if(nsfValid_&&!historyIo.WantTextInput&&historyIo.KeyCtrl&&!historyIo.KeyAlt&&!historyIo.KeySuper){
  if(ImGui::IsKeyPressed(ImGuiKey_Z,false))undo();
  else if(ImGui::IsKeyPressed(ImGuiKey_Y,false))redo();
 }
 if(nsfValid_&&!undoBaselineValid_)resetUndoHistory();
 if(nsfValid_&&historyIo.KeyCtrl&&ImGui::IsKeyPressed(ImGuiKey_F,false))searchWindow_=true;
 auto*v=ImGui::GetMainViewport();ImGui::SetNextWindowPos(v->WorkPos);ImGui::SetNextWindowSize(v->WorkSize);ImGui::SetNextWindowViewport(v->ID);
 ImGuiWindowFlags f=ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoBringToFrontOnFocus|ImGuiWindowFlags_NoNavFocus|ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_MenuBar|ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoScrollWithMouse;
 ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,0);ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,0);ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(0,0));ImGui::Begin("CrashEditHost",nullptr,f);ImGui::PopStyleVar(3);drawMenu();drawToolbar();
 auto id=ImGui::GetID("CrashEditDockSpace");
 if(ImGui::DockBuilderGetNode(id)==nullptr||editorPreferences.dockLayoutVersion<12){if(ImGui::DockBuilderGetNode(id)!=nullptr)ImGui::DockBuilderRemoveNode(id);ImGui::DockBuilderAddNode(id,ImGuiDockNodeFlags_DockSpace|ImGuiDockNodeFlags_PassthruCentralNode);ImGui::DockBuilderSetNodeSize(id,v->WorkSize);ImGuiID center=id;auto right=ImGui::DockBuilderSplitNode(center,ImGuiDir_Right,.28f,nullptr,&center);auto rightBottom=ImGui::DockBuilderSplitNode(right,ImGuiDir_Down,.42f,nullptr,&right);auto bottom=ImGui::DockBuilderSplitNode(center,ImGuiDir_Down,.27f,nullptr,&center);ImGui::DockBuilderDockWindow("3D Zone Editor",center);ImGui::DockBuilderDockWindow("3D Animation Editor",center);ImGui::DockBuilderDockWindow("GOOL Inspector",center);ImGui::DockBuilderDockWindow("GOOL Script Editor",center);ImGui::DockBuilderDockWindow("GOOL Blueprint",center);ImGui::DockBuilderDockWindow("Resource Hierarchy",right);ImGui::DockBuilderDockWindow("Action History",right);ImGui::DockBuilderDockWindow("Zone Details",right);ImGui::DockBuilderDockWindow("Properties",rightBottom);ImGui::DockBuilderDockWindow("Bone List",rightBottom);ImGui::DockBuilderDockWindow("Animation Frame Editor",rightBottom);ImGui::DockBuilderDockWindow("Model Editor",rightBottom);ImGui::DockBuilderDockWindow("Face Editor",bottom);ImGui::DockBuilderDockWindow("Console / Diagnostics",bottom);ImGui::DockBuilderDockWindow("GOOL Data Pool",bottom);ImGui::DockBuilderDockWindow("GOOL State Map",bottom);ImGui::DockBuilderDockWindow("GOOL State Descriptions",bottom);ImGui::DockBuilderDockWindow("GOOL Frame Groups",bottom);ImGui::DockBuilderDockWindow("Search Entries",bottom);ImGui::DockBuilderDockWindow("Texture Viewer",bottom);ImGui::DockBuilderDockWindow("CLUT",bottom);ImGui::DockBuilderDockWindow("Spawn Points",bottom);ImGui::DockBuilderDockWindow("Animation Timeline",bottom);ImGui::DockBuilderFinish(id);editorPreferences.dockLayoutVersion=12;ImGui::MarkIniSettingsDirty();}
 ImGui::DockSpace(id,ImVec2(0,-(ImGui::GetTextLineHeightWithSpacing()+ImGui::GetStyle().ItemSpacing.y+ImGui::GetStyle().ItemSpacing.y)),ImGuiDockNodeFlags_PassthruCentralNode);ImGui::Separator();ImGui::SetCursorPosX(ImGui::GetCursorPosX()+4.0f);if(status_==cameraCheckStatus_){const ImVec4 color=cameraCheckStatusLevel_==2?ImVec4(1.0f,.38f,.34f,1.0f):cameraCheckStatusLevel_==1?ImVec4(1.0f,.78f,.30f,1.0f):ImVec4(.35f,.88f,.48f,1.0f);ImGui::TextColored(color,"%s",status_.c_str());}else ImGui::TextUnformatted(status_.c_str());
 drawHierarchy();drawActionHistory();drawZoneDetails();
 bool showAnimationWorkspace=false;
 const Crash::NsfEntry*selectedAnimationResource=nullptr;
 const Crash::NsfEntry*selectedModelResource=nullptr;
 if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&selectedChunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(selectedChunk.type==0&&selectedEntry_>=0&&static_cast<std::size_t>(selectedEntry_)<selectedChunk.entries.size()){
   const auto&selected=selectedChunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(selected.valid&&selected.type==1&&selected.animation.decoded)selectedAnimationResource=&selected;
   else if(selected.valid&&selected.type==2&&selected.model.decoded)selectedModelResource=&selected;
  }
 }
 showAnimationWorkspace=selectedAnimationResource||selectedModelResource;
 if(!showAnimationWorkspace)animationWorkspaceWasVisible_=false;
 if(showAnimationWorkspace){
  const bool modelMode=selectedModelResource!=nullptr;
  const std::uint32_t modelEid=modelMode?selectedModelResource->eid:0U;
  const bool selectionChanged=!animationWorkspaceWasVisible_||animationSelectionChunk_!=selectedChunk_||animationSelectionEntry_!=selectedEntry_;
  animationWorkspaceWasVisible_=true;
  if(selectionChanged||animationSelectionModel_!=modelMode||animationSelectedModelEid_!=modelEid){
   animationSelectionChunk_=selectedChunk_;animationSelectionEntry_=selectedEntry_;
   animationSelectionModel_=modelMode;animationSelectedModelEid_=modelEid;animationSelectedFace_=-1;animationHoveredFace_=-1;
   animationEditorFocus_=true;
  }
  auto animationUsesModel=[](const Crash::NsfEntry&entry,std::uint32_t eid){
   if(!entry.valid||entry.type!=1||!entry.animation.decoded)return false;
   for(const auto&frame:entry.animation.frames){
    const std::uint32_t linked=entry.animation.isCrash3?frame.linkedModelEid:frame.modelEid;
    if(linked==eid)return true;
   }
   return false;
  };
  bool currentAnimationValid=false;
  if(animationViewerChunk_>=0&&static_cast<std::size_t>(animationViewerChunk_)<nsf_.chunks().size()){
   const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
   if(chunk.type==0&&animationViewerEntry_>=0&&static_cast<std::size_t>(animationViewerEntry_)<chunk.entries.size()){
    const auto&entry=chunk.entries[static_cast<std::size_t>(animationViewerEntry_)];
    currentAnimationValid=entry.valid&&entry.type==1&&entry.animation.decoded&&
     (!modelMode||animationUsesModel(entry,modelEid));
   }
  }
  if(!modelMode){
   if(animationViewerChunk_!=selectedChunk_||animationViewerEntry_!=selectedEntry_){
    animationViewerChunk_=selectedChunk_;animationViewerEntry_=selectedEntry_;
    animationFrame_=0;animationPlaybackFrame_=0.0;animationFrameTimer_=0.0f;
    animationPlaying_=false;animationHalfSpeed_=false;animationCameraInitialized_=false;
   }
  }else if(!currentAnimationValid){
   int firstChunk=-1,firstEntry=-1;
   for(std::size_t ci=0;ci<nsf_.chunks().size()&&firstChunk<0;++ci){
    const auto&chunk=nsf_.chunks()[ci];if(chunk.type!=0||!chunk.entryTableValid)continue;
    for(std::size_t ei=0;ei<chunk.entries.size();++ei){
     if(animationUsesModel(chunk.entries[ei],modelEid)){firstChunk=static_cast<int>(ci);firstEntry=static_cast<int>(ei);break;}
    }
   }
   animationViewerChunk_=firstChunk;animationViewerEntry_=firstEntry;
   animationFrame_=0;animationPlaybackFrame_=0.0;animationFrameTimer_=0.0f;
   animationPlaying_=false;animationHalfSpeed_=false;animationCameraInitialized_=false;
  }
 }
 drawViewport();
 drawBottom();
 if(showAnimationWorkspace)drawAnimationViewer();
 if(showAnimationWorkspace&&animationFaceEditing_)drawFaceEditor();
 drawModelEditor();
 if(showAnimationWorkspace&&boneRigWindowOpen_)drawBoneRigEditor();
 if(animationFrameEditorOpen_&&showAnimationWorkspace)drawAnimationFrameEditor();
 if(editorPreferences.traditionalGoolInspection){drawGoolDataWindows();drawGoolInspector();drawGoolGraph();}
 else{drawGoolBlueprintGraph();drawGoolBlueprintInstructions();drawGoolScriptEditor();}
 if(selectedChunk_==-2&&nsdValid_)drawSpawnPointsEditor();drawNsdGoolMap();
 const bool textureChunkSelected=nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()&&nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)].type==1;
 if(textureChunkSelected){drawTextureViewer();drawClutEditor();}
 drawResourceActionDialog();
 // Keep Animation Timeline last in the dock submission order, then explicitly
 // restore focus to the main animation editor (new bottom-dock windows can
 // otherwise steal focus when they are first submitted).
 if(showAnimationWorkspace)drawAnimationTimeline();
 if(chunkExpansionDialog_){
  ImGui::OpenPopup("NSF Chunk Capacity");
  if(ImGui::BeginPopupModal("NSF Chunk Capacity",nullptr,ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings)){
   if(chunkExpansionOperation_==3)ImGui::TextWrapped("Expanding this animation frame exceeds the available space in its current 64 KiB chunk. Create a new chunk and move this entire animation entry there, then retry saving?");else ImGui::TextWrapped("Adding this frame exceeds the current 64 KiB chunk limit. Create a new chunk and move this entire entry there?");
   ImGui::TextDisabled("The entry EID, type, item payloads, and padding will be preserved.");
   if(ImGui::Button(chunkExpansionOperation_==3?"Create New Chunk and Retry Save":"Create New Chunk and Continue")){
    const int operation=chunkExpansionOperation_;
    Crash::NsfArchive backup=nsf_;
    std::size_t destinationChunk=0;std::string moveError;
    bool completed=nsf_.moveEntryToNewChunk(static_cast<std::size_t>(chunkExpansionSourceChunk_),
                                             static_cast<std::size_t>(chunkExpansionSourceEntry_),
                                             destinationChunk,moveError);
    if(completed&&operation!=3){
     const bool edited=operation==1?
      nsf_.appendAnimationFrame(destinationChunk,0U):
      nsf_.insertAnimationFrameAfter(destinationChunk,0U,chunkExpansionFrame_);
     if(!edited){nsf_=std::move(backup);completed=false;moveError="The entry was moved in memory, but the requested frame would still exceed a fresh chunk's capacity. No changes were kept.";}
    }
    if(completed){
     selectedChunk_=static_cast<int>(destinationChunk);selectedEntry_=0;selectedItem_=-1;
     animationViewerChunk_=static_cast<int>(destinationChunk);animationViewerEntry_=0;
     animationSelectionChunk_=static_cast<int>(destinationChunk);animationSelectionEntry_=0;
     animationPlaying_=false;animationFrameTimer_=0.0f;
     animationSelectedVertex_=-1;animationSelectedFace_=-1;animationHoveredFace_=-1;animationSelectedVertices_.clear();
     if(operation!=3){
      const auto&updatedFrames=nsf_.chunks()[destinationChunk].entries[0].animation.frames;
      animationFrame_=operation==1?static_cast<int>(updatedFrames.size()-1U):static_cast<int>(chunkExpansionFrame_+1U);
      animationPlaybackFrame_=static_cast<double>(animationFrame_);
      status_="Created a new NSF chunk, moved the animation entry, and completed the frame edit.";
     }else status_="Moved the animation entry to a fresh NSF chunk. Retrying save...";
    }else{
     status_="Could not expand the NSF chunk: "+moveError;
    }
    chunkExpansionDialog_=false;ImGui::CloseCurrentPopup();
    if(completed&&operation==3)saveFiles();
   }
   ImGui::SameLine();
   if(ImGui::Button("Cancel")){
    chunkExpansionDialog_=false;ImGui::CloseCurrentPopup();
    status_="Frame edit cancelled; the NSF archive was not changed.";
   }
   ImGui::EndPopup();
  }
 }
 if(showAnimationWorkspace&&animationEditorFocus_){
  // Select the editor's tab in its central dock node after every other
  // window (especially the bottom Animation Timeline) has been submitted.
  // The generic focus request alone can leave the bottom dock tab selected
  // when the animation workspace is created for the first time.
  if(ImGuiWindow* animationEditor=ImGui::FindWindowByName("3D Animation Editor")){
   if(animationEditor->DockNode)
    animationEditor->DockNode->SelectedTabId=animationEditor->ID;
   ImGui::FocusWindow(animationEditor);
  }
  animationEditorFocus_=false;
 }
 ImGui::End();
 drawSearchWindow();
 drawConvertModelAnimationWindow();
 if(!restoredLastNsfPath_){
  if(path_[0]=='\0'&&!editorPreferences.lastNsfPath.empty())
   std::snprintf(path_,sizeof(path_),"%s",editorPreferences.lastNsfPath.c_str());
  restoredLastNsfPath_=true;
 }
 const ImGuiViewport* dialogViewport=ImGui::GetMainViewport();
 const ImVec2 dialogCenter=dialogViewport->GetCenter();
 const ImGuiWindowFlags dialogFlags=ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings;
 if(openDialog_){
  const bool centerThisFrame=centerOpenDialog_;
  if(centerThisFrame)ImGui::SetNextWindowFocus();
  const bool openDialogVisible=ImGui::Begin("Open NSF",&openDialog_,dialogFlags);
  if(centerThisFrame){
   const ImVec2 windowSize=ImGui::GetWindowSize();
   ImGui::SetWindowPos(ImVec2(dialogCenter.x-windowSize.x*0.5f,dialogCenter.y-windowSize.y*0.5f),ImGuiCond_Always);
   centerOpenDialog_=false;
  }
  if(openDialogVisible){
   ImGui::TextWrapped("Select a level NSF. The game version is requested before the matching NSD is interpreted.");
   ImGui::SetNextItemWidth(420.0f);ImGui::InputText("NSF file path",path_,sizeof(path_));
   ImGui::SameLine();
   if(ImGui::Button("Browse NSF...")){
#ifdef _WIN32
    OPENFILENAMEA ofn{};char selected[MAX_PATH]{};ofn.lStructSize=sizeof(ofn);ofn.lpstrFile=selected;ofn.nMaxFile=MAX_PATH;ofn.lpstrFilter="Crash Bandicoot level archives (*.nsf)\0*.nsf;*.NSF\0All files (*.*)\0*.*\0";ofn.nFilterIndex=1;ofn.Flags=OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST|OFN_EXPLORER;if(GetOpenFileNameA(&ofn))std::snprintf(path_,sizeof(path_),"%s",selected);
#else
    const std::string selected=browseNsfPath();if(!selected.empty()){if(selected.size()<sizeof(path_)){std::snprintf(path_,sizeof(path_),"%s",selected.c_str());status_="Selected NSF: "+selected;}else status_="Selected NSF path is too long.";}else status_="No file selected. If the file picker is unavailable, enter the NSF path manually.";
#endif
   }
   if(ImGui::Button("Continue")){
    std::filesystem::path p=std::filesystem::u8path(path_);
    if(hasExtension(p,".nsf")){versionDialog_=true;centerVersionDialog_=true;openDialog_=false;}
    else status_="Please select an .nsf file.";
   }
   ImGui::SameLine();
   if(ImGui::Button("Cancel"))openDialog_=false;
  }
  ImGui::End();
 }
 if(versionDialog_){
  const bool centerThisFrame=centerVersionDialog_;
  if(centerThisFrame)ImGui::SetNextWindowFocus();
  const bool versionDialogVisible=ImGui::Begin("Choose the game version",&versionDialog_,dialogFlags);
  if(centerThisFrame){
   const ImVec2 windowSize=ImGui::GetWindowSize();
   ImGui::SetWindowPos(ImVec2(dialogCenter.x-windowSize.x*0.5f,dialogCenter.y-windowSize.y*0.5f),ImGuiCond_Always);
   centerVersionDialog_=false;
  }
  if(versionDialogVisible){
   ImGui::TextWrapped("Which Crash game/version does this NSF belong to? This controls the format loaders used for its resources and NSD.");
   const char* names[]={"Crash 1 — 1995 Beta","Crash 1 — March 8 Beta","Crash 1 — May 11 Beta","Crash 1","Crash 2","Crash 3 — May 14 Beta","Crash 3"};
   int choice=static_cast<int>(pendingVersion_);
   if(ImGui::Combo("Game version",&choice,names,7))pendingVersion_=static_cast<GameVersion>(choice);
   if(ImGui::Button("Open Level")){
    std::string e;
    if(loadLevel(std::filesystem::u8path(path_),e))versionDialog_=false;
    else status_="Could not open level: "+e;
   }
   ImGui::SameLine();
   if(ImGui::Button("Back")){versionDialog_=false;openDialog_=true;centerOpenDialog_=true;}
  }
  ImGui::End();
 }
 if(about_){ImGui::OpenPopup("About CrashEdit");about_=false;}if(ImGui::BeginPopupModal("About CrashEdit",nullptr,ImGuiWindowFlags_AlwaysAutoResize)){ImGui::Text("CrashEdit — cross-platform rewrite");ImGui::Text("C++20 / Dear ImGui / GLFW / OpenGL");ImGui::Separator();ImGui::TextWrapped("Third-party tool credits: PCSX-Redux (GPL-2.0; installed separately) and mkpsxiso by Lameguy64 and contributors (GPL-2.0; downloaded separately).");if(ImGui::Button("Close"))ImGui::CloseCurrentPopup();ImGui::EndPopup();}
 // Submit Play after the other docked editor windows so its requested focus
 // and active tab are not overwritten later in this frame.
 drawPcsxReduxWindow();
 if(pcsxInstallerWindowOpen){
  ImGui::SetNextWindowSize(ImVec2(420.0f,190.0f),ImGuiCond_FirstUseEver);
  if(ImGui::Begin("Extra Tools Installer",&pcsxInstallerWindowOpen)){
   const char* pcsxUrl=pcsxReduxDownloadPage();
   const char* mkUrl=mkpsxisoDownloadUrl();
   const auto pcsxRoot=pcsxInstallRoot(std::filesystem::u8path(pcsxExecutablePath_));
   const auto pcsxInstalled=findPcsxReduxExecutable(pcsxRoot);
   const auto mkRoot=applicationDirectory_/"emu"/"mkpsxiso";
   const auto mkInstalled=findMkpsxisoExecutable(mkRoot);
   if(!pcsxInstalled.empty())std::snprintf(pcsxExecutablePath_,sizeof(pcsxExecutablePath_),"%s",pcsxInstalled.string().c_str());
   bool active=false,complete=false,success=false;float progress=0.0f;std::string status;
   {std::lock_guard<std::mutex> lock(pcsxInstallerState.mutex);active=pcsxInstallerState.active;complete=pcsxInstallerState.complete;success=pcsxInstallerState.success;progress=pcsxInstallerState.progress;status=pcsxInstallerState.status;}
   if(!active&&pcsxInstallerState.worker.joinable())pcsxInstallerState.worker.join();
   const ImVec4 installedColor(0.20f,0.72f,0.34f,1.0f);
   auto drawToolButton=[&](const char* name,bool installed,bool available,bool busy,auto&& action){
    const std::string label=installed?std::string(name).substr(9):name;
    if(installed){ImGui::PushStyleColor(ImGuiCol_Button,installedColor);ImGui::PushStyleColor(ImGuiCol_ButtonHovered,installedColor);ImGui::PushStyleColor(ImGuiCol_ButtonActive,installedColor);}
    if(!available||installed||busy)ImGui::BeginDisabled();
    const bool clicked=ImGui::Button(label.c_str(),ImVec2(-FLT_MIN,34.0f));
    if(!available||installed||busy)ImGui::EndDisabled();
    if(installed){
     const ImVec2 minimum=ImGui::GetItemRectMin(),maximum=ImGui::GetItemRectMax();
     const ImVec2 check(minimum.x+13.0f,(minimum.y+maximum.y)*0.5f);
     ImDrawList* drawList=ImGui::GetWindowDrawList();
     drawList->AddLine(ImVec2(check.x,check.y),ImVec2(check.x+4.0f,check.y+4.0f),IM_COL32(235,255,239,255),2.5f);
     drawList->AddLine(ImVec2(check.x+4.0f,check.y+4.0f),ImVec2(check.x+11.0f,check.y-5.0f),IM_COL32(235,255,239,255),2.5f);
     ImGui::PopStyleColor(3);
    }
    if(clicked)action();
   };
   drawToolButton("Download PCSX-Redux",!pcsxInstalled.empty(),pcsxUrl!=nullptr,active,[&](){if(pcsxUrl)startPcsxReduxInstaller(pcsxRoot,pcsxUrl);});
   ImGui::Spacing();
   drawToolButton("Download mkpsxiso",!mkInstalled.empty(),mkUrl!=nullptr,active,[&](){if(mkUrl)startMkpsxisoInstaller(mkRoot,mkUrl);});
   if(!pcsxUrl||!mkUrl)ImGui::TextDisabled("A download is not available for this platform.");
   if(active||(complete&&success)){
    ImGui::Spacing();
    char label[32]{};std::snprintf(label,sizeof(label),"%d%%",static_cast<int>(progress*100.0f));
    ImGui::ProgressBar(progress,ImVec2(-FLT_MIN,0.0f),label);
   }
   if(!status.empty())ImGui::TextWrapped("%s",status.c_str());
  }
  ImGui::End();
 }
 static EditorPreferences previousPreferences=editorPreferences;
 if(previousPreferences.uiScaling!=editorPreferences.uiScaling||previousPreferences.useModernFont!=editorPreferences.useModernFont||previousPreferences.softwareRendering!=editorPreferences.softwareRendering||previousPreferences.depthBufferEnabled!=editorPreferences.depthBufferEnabled||previousPreferences.rendererDiagnosticsVisible!=editorPreferences.rendererDiagnosticsVisible||previousPreferences.sceneMoveSpeed!=editorPreferences.sceneMoveSpeed||previousPreferences.animationMoveSpeed!=editorPreferences.animationMoveSpeed||previousPreferences.palRegion!=editorPreferences.palRegion||previousPreferences.animationRefreshRateMode!=editorPreferences.animationRefreshRateMode||previousPreferences.showProperties!=editorPreferences.showProperties||previousPreferences.showConsole!=editorPreferences.showConsole){ImGui::MarkIniSettingsDirty();previousPreferences=editorPreferences;}
}


// Present the conservative IR decompilation using the chosen indentation-based
// source layout. Provenance/debug comments remain available through the Inspector.
static std::string formatGoolIRForScriptView(const std::string& source,std::size_t& hiddenAnnotations){
 std::string output;
 std::size_t indent=0,start=0;
 const auto trim=[](std::string value){
  const auto first=value.find_first_not_of(" \t\r");
  if(first==std::string::npos)return std::string{};
  const auto last=value.find_last_not_of(" \t\r");
  return value.substr(first,last-first+1U);
 };
 while(start<=source.size()){
  const auto newline=source.find('\n',start);
  const auto end=newline==std::string::npos?source.size():newline;
  std::string line=trim(source.substr(start,end-start));
  const auto comment=line.find("//");
  if(comment!=std::string::npos){
   line=trim(line.substr(0,comment));
   ++hiddenAnnotations;
  }
  bool label=false;
  if(!line.empty()){
   bool closes=line.front()=='}';
   if(closes){
    if(indent>0)--indent;
    if(line.rfind("} else if (",0)==0){
     line=trim(line.substr(11U));
     if(line.size()>=2U&&line.compare(line.size()-2U,2U," {")==0)
      line=trim(line.substr(0,line.size()-2U));
     if(!line.empty()&&line.back()==')')line.pop_back();
     line="else if "+trim(line)+":";
    }else if(line.rfind("} else",0)==0){
     line="else:";
    }else if(line=="}"){
     line.clear();
    }else{
     line.erase(line.begin());
     line=trim(line);
    }
   }else if(line.size()>=2U&&line.compare(0,2,"if")==0&&line.back()=='{'){
    line=trim(line.substr(0,line.size()-1U));
    if(line.rfind("if (",0)==0&&line.back()==')'){
     line="if "+line.substr(4U,line.size()-5U)+":";
    }else line+=":";
   }else if(line.size()>=2U&&line.back()=='{' ){
    line=trim(line.substr(0,line.size()-1U));
    if(line=="else")line="else:";
    else if(line.rfind("else if (",0)==0&&line.back()==')')
     line="else if "+line.substr(9U,line.size()-10U)+":";
    else line+=":";
   }
   if(!line.empty()){
    // Keep routine labels flush-left; all executable statements follow the
    // reconstructed block indentation.
    label=line.size()>1U&&line.back()==':'&&line.front()=='L'&&
      std::all_of(line.begin()+1,line.end()-1,[](unsigned char c){return std::isdigit(c)!=0;});
    if(label)indent=0;
    output.append(label?0U:indent*4U,' ');
    output+=line;
    output+='\n';
   }
   if(!closes&&!label&&line.size()>1U&&line.back()==':')++indent;
  }
  if(newline==std::string::npos)break;
  start=newline+1U;
 }
 return output;
}


namespace {
struct GoolDocumentationTopic { const char* title; const char* summary; const char* details; const char* example; };
static const std::array<GoolDocumentationTopic,9> goolDocumentationTopics={{
 {"GOOL Script overview","A readable, best-effort view of the selected GOOL entry.",
  "This reference explains the notation used by the decompiler. The Selected GOOL tab is read-only: it does not edit original GOOL data or recompile source. An operation is shown as source-like syntax only when its meaning is supported by current analysis. Use the Inspector to verify low-level data.",
  "Selected GOOL  →  routine listing  →  source-like preview"},
 {"Routines and labels","Routines are discovered entry points; labels identify instruction destinations.",
  "A routine is a region reached through supported entry sources such as local Code hooks or local calls. Lxxxxx labels identify instruction positions and branch destinations. Routine boundaries and shared-instruction counts are analysis results, not proof that every runtime entry has been discovered.",
  "L00012:\n    if condition:\n        goto L00020"},
 {"Conditions and loops","Structured blocks appear only when the control-flow shape can be proven.",
  "The decompiler may reconstruct if/else, while, do/while, and proven loop exits. If branches are ambiguous, cross routine boundaries, or form unsupported control flow, it keeps explicit labels and branches instead of inventing a high-level structure.",
  "if condition:\n    action()\nelse:\n    fallback()"},
 {"Calls, returns and transitions","Known control operations are rendered with readable control-flow notation.",
  "Calls and returns describe routine control flow. State transitions describe a change to a GOOL state descriptor when the descriptor can be resolved. Unresolved destinations remain explicit diagnostics or references; readable spelling does not mean every runtime side effect is understood.",
  "call RoutineName\nreturn\ntransition StateName"},
 {"Native MIPS","A mips line is a PlayStation CPU instruction embedded in the GOOL stream.",
  "Native MIPS is not a GOOL Script command. The decompiler preserves assembly where supported and records branch destinations when they resolve to exact instruction boundaries. Unsupported or malformed encodings remain represented as raw words.",
  "mips: addu $v0, $a0, $a1"},
 {"Unknown instructions","Unknown operations are retained rather than assigned speculative meanings.",
  "A .gool_word line preserves the original 32-bit GOOL instruction when its semantics are not currently modeled. A .mips_word line preserves a native instruction that could not be decoded. These markers are intentional. Consult the Inspector and evidence-backed opcode audit; do not replace them with guessed behavior.",
  ".gool_word 0x........\n.mips_word 0x........"},
 {"Offsets and raw words","The readable view hides low-level annotations to keep code uncluttered.",
  "The underlying IR/decompiler retains original instruction positions, byte offsets, and raw 32-bit words, along with source relationships. The compact script view suppresses these comments. Use the GOOL Inspector to compare a readable statement with its exact encoded instruction and operands.",
  "@ byte offset  ·  raw= original 32-bit word"},
 {"Diagnostics","Diagnostics describe gaps or uncertainty in analysis, not necessarily bad game data.",
  "A diagnostic can report an unresolved target, unsupported instruction, invalid reference, or control-flow edge that cannot safely be structured. It means the tool could not prove an interpretation. It does not automatically mean the original NSF is corrupt, and an empty diagnostic list does not prove complete semantic understanding.",
  "IR diagnostics: 2  ·  low-level annotations hidden: 14"},
 {"Operations and semantics","An opcode gets source-like notation only after its behavior is established.",
  "The project is building an evidence-backed inventory of GOOL opcodes, operand roles, object/process fields, state and hook references, and native MIPS/GTE behavior. Names and examples in the current preview are not a finalized language specification. Unknown and partially understood operations stay low-level until verified.",
  "Known operation  →  verified IR meaning  →  readable form"}
}};
static int activeGoolDocumentationTopic=0;
static bool documentationTabActive=false;
static int documentationTopicForToken(std::string token){
 std::transform(token.begin(),token.end(),token.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
 if(token=="if"||token=="else"||token=="while"||token=="do"||token=="break"||token=="goto"||token=="continue")return 2;
 if(token=="call"||token=="return"||token=="transition"||token=="state")return 3;
 if(token=="mips"||token=="mips_word")return 4;
 if(token=="gool_word"||token=="unknown")return 5;
 if(token=="routine"||token=="event"||(!token.empty()&&token.front()=='l'&&std::all_of(token.begin()+1,token.end(),[](unsigned char ch){return std::isdigit(ch)!=0;})))return 1;
 if(token=="raw"||token=="offset"||token=="byte")return 6;
 if(token=="diagnostic"||token=="diagnostics")return 7;
 return 8;
}
static void drawGoolDocumentationPage(){
 if(activeGoolDocumentationTopic<0||activeGoolDocumentationTopic>=static_cast<int>(goolDocumentationTopics.size()))activeGoolDocumentationTopic=0;
 const auto& topic=goolDocumentationTopics[static_cast<std::size_t>(activeGoolDocumentationTopic)];
 ImGui::TextDisabled("GOOL Script reference");
 ImGui::Separator();
 ImGui::Text("%s",topic.title);
 ImGui::TextWrapped("%s",topic.summary);
 ImGui::Spacing();
 ImGui::Separator();
 ImGui::TextWrapped("%s",topic.details);
 ImGui::Spacing();
 ImGui::TextDisabled("Example / notation");
 ImGui::BeginChild("GoolDocumentationExample",ImVec2(0.0f,72.0f),true);
 ImGui::TextWrapped("%s",topic.example);
 ImGui::EndChild();
 ImGui::Spacing();
 ImGui::TextDisabled("Tip: Ctrl+Click a supported term in the Selected GOOL view to open its documentation topic.");
}
} // namespace

void EditorUI::drawGoolScriptEditor(){

 const Crash::NsfGool* selectedGool=nullptr;
 std::uint32_t selectedEid=0;
 std::string selectedName;
 if(nsfValid_&&selectedChunk_>=0&&selectedEntry_>=0&&
    static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto& chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(chunk.type==0&&static_cast<std::size_t>(selectedEntry_)<chunk.entries.size()){
   const auto& entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(entry.valid&&entry.type==11&&entry.gool.decoded){
    selectedGool=&entry.gool;
    selectedEid=entry.eid;
    selectedName=Crash::eidToEName(entry.eid);
   }
  }
 }

 static const Crash::NsfGool* cachedSource=nullptr;
 static int cachedChunk=-1,cachedEntry=-1;
 static Crash::GoolIRProgram program;
 static std::size_t activeRoutine=0;
 static bool programReady=false;
 if(selectedGool&&(cachedSource!=selectedGool||cachedChunk!=selectedChunk_||
    cachedEntry!=selectedEntry_||!programReady)){
  program=Crash::buildGoolIR(*selectedGool);
  cachedSource=selectedGool;cachedChunk=selectedChunk_;cachedEntry=selectedEntry_;
  activeRoutine=0;programReady=true;
 }else if(!selectedGool){
  cachedSource=nullptr;cachedChunk=cachedEntry=-1;program={};
  activeRoutine=0;programReady=false;
 }

 if(!selectedGool)return;
 const ImGuiViewport* viewport=ImGui::GetMainViewport();
 const ImVec2 workSize=viewport->WorkSize;
 ImGui::SetNextWindowSizeConstraints(ImVec2(700.0f,480.0f),workSize);
 ImGui::SetNextWindowSize(ImVec2(std::min(1120.0f,workSize.x*0.92f),
   std::min(760.0f,workSize.y*0.88f)),ImGuiCond_FirstUseEver);
 ImGui::SetNextWindowPos(viewport->GetCenter(),ImGuiCond_FirstUseEver,ImVec2(0.5f,0.5f));
 static bool scriptDockInitialized=false;
 if(!scriptDockInitialized){
  if(ImGuiWindow* viewer=ImGui::FindWindowByName("3D Zone Editor"))
   if(viewer->DockNode){ImGui::SetNextWindowDockID(viewer->DockNode->ID,ImGuiCond_Always);scriptDockInitialized=true;}
 }
 static GoolScriptEditor selectedEditor;
 static GoolScriptEditor scratchEditor;
 static std::string selectedEditorText;
 static std::string lastScratchAnalysisText;
 static Crash::GoolScriptIndentationResult analysis;
 static std::size_t hiddenAnnotations=0;
 static int displayedChunk=-1,displayedEntry=-1;
 static std::size_t displayedRoutine=static_cast<std::size_t>(-1);
 static bool scratchEditorInitialized=false;
 if(!scratchEditorInitialized){scratchEditor.SetText(
  "event Update:\n"
  "    if health <= 0:\n"
  "        transition Dead\n"
  "    else:\n"
  "        call UpdateMovement\n");scratchEditorInitialized=true;}

 if(ImGui::Begin("GOOL Script Editor")){
  ImGui::TextDisabled("GOOL authoring workspace");
  ImGui::SameLine();
  if(ImGui::SmallButton(showGoolScriptNavigator_?"Hide Navigator":"Show Navigator"))
   showGoolScriptNavigator_=!showGoolScriptNavigator_;
  ImGui::Separator();

  const ImVec2 available=ImGui::GetContentRegionAvail();
  if(showGoolScriptNavigator_){
   ImGui::BeginChild("GoolScriptNavigator",ImVec2(190.0f,available.y),true);
   if(documentationTabActive){
    ImGui::TextUnformatted("Documentation");
    ImGui::Separator();
    for(std::size_t i=0;i<goolDocumentationTopics.size();++i)
     if(ImGui::Selectable(goolDocumentationTopics[i].title,activeGoolDocumentationTopic==static_cast<int>(i)))
      activeGoolDocumentationTopic=static_cast<int>(i);
   }else{
    ImGui::TextUnformatted("Document");
    ImGui::Separator();
    if(selectedGool)ImGui::Text("%s",selectedName.c_str());
    else ImGui::TextDisabled("No GOOL selected");
    if(selectedGool){
     ImGui::TextDisabled("EID  %08X",selectedEid);
     ImGui::TextDisabled("%zu instructions",program.instructions.size());
     ImGui::TextDisabled("%zu routines",program.routines.size());
    }
    ImGui::Spacing();
    ImGui::TextUnformatted("Outline");
    ImGui::TextDisabled("Events");
    ImGui::TextDisabled("States");
    ImGui::TextDisabled("Routines");
    if(selectedGool){
     for(std::size_t i=0;i<program.routines.size();++i){
      char label[64];std::snprintf(label,sizeof(label),"Routine %zu  ·  L%05zu",i,program.routines[i].entryInstruction);
      if(ImGui::Selectable(label,activeRoutine==i))activeRoutine=i;
     }
    }
   }
   ImGui::EndChild();
   ImGui::SameLine();
  }

  ImGui::BeginChild("GoolScriptEditorSurface",ImVec2(0.0f,available.y),false);
  if(ImGui::BeginTabBar("GoolScriptDocuments")){
   if(ImGui::BeginTabItem("Selected GOOL")){
    documentationTabActive=false;
    ImGui::Text("%s",selectedGool?selectedName.c_str():"No GOOL selected");
    ImGui::SameLine();
    ImGui::TextDisabled("EID %08X",selectedEid);
    ImGui::SameLine();
    ImGui::TextDisabled("IR preview · read-only");
    ImGui::Separator();
    if(selectedGool){
     if(!program.routines.empty()){
      if(activeRoutine>=program.routines.size())activeRoutine=0;
      const auto& routine=program.routines[activeRoutine];
      ImGui::Text("Routine %zu",activeRoutine);
      ImGui::SameLine();
      ImGui::TextDisabled("Entry L%05zu  ·  %zu instructions  ·  %zu shared",
       routine.entryInstruction,routine.instructions.size(),routine.sharedInstructions.size());
      ImGui::SameLine();
      if(ImGui::ArrowButton("##PreviousRoutine",ImGuiDir_Left)&&activeRoutine>0)--activeRoutine;
      ImGui::SameLine();
      if(ImGui::ArrowButton("##NextRoutine",ImGuiDir_Right)&&activeRoutine+1<program.routines.size())++activeRoutine;
      auto decomp=Crash::decompileGoolIRRoutine(program,activeRoutine);
      std::size_t hidden=0;
      const std::string formatted=formatGoolIRForScriptView(decomp.text,hidden);
      if(displayedChunk!=selectedChunk_||displayedEntry!=selectedEntry_||
         displayedRoutine!=activeRoutine||selectedEditorText!=formatted){
       selectedEditor.SetText(formatted);
       selectedEditorText=formatted;
       displayedChunk=selectedChunk_;displayedEntry=selectedEntry_;
       displayedRoutine=activeRoutine;hiddenAnnotations=hidden;
      }
      const float fontCount=static_cast<float>(ImGui::GetIO().Fonts->Fonts.Size);
      if(fontCount>1.0f)ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[1]);
      const ImVec2 selectedEditorAvail=ImGui::GetContentRegionAvail();
      const float selectedEditorHeight=std::max(120.0f,selectedEditorAvail.y-42.0f);
      selectedEditor.Render("##SelectedGoolCode",ImVec2(0.0f,selectedEditorHeight),true);
      if(const std::string clickedWord=selectedEditor.TakeCtrlClickedWord();!clickedWord.empty()){
       activeGoolDocumentationTopic=documentationTopicForToken(clickedWord);
       documentationTabActive=true;
      }
      if(fontCount>1.0f)ImGui::PopFont();
      if(!decomp.diagnostics.empty()||hiddenAnnotations>0){
       ImGui::TextDisabled("%zu IR diagnostics  ·  %zu low-level annotations hidden from source view",
        decomp.diagnostics.size(),hiddenAnnotations);
      }
     }else{
      ImGui::TextDisabled("No routine entry points were discovered for this object.");
      auto decomp=Crash::decompileGoolIR(program);
      std::size_t hidden=0;
      const std::string formatted=formatGoolIRForScriptView(decomp.text,hidden);
      if(selectedEditorText!=formatted){selectedEditor.SetText(formatted);selectedEditorText=formatted;}
      const float fontCount=static_cast<float>(ImGui::GetIO().Fonts->Fonts.Size);
      if(fontCount>1.0f)ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[1]);
      const ImVec2 selectedEditorAvail=ImGui::GetContentRegionAvail();
      const float selectedEditorHeight=std::max(120.0f,selectedEditorAvail.y-42.0f);
      selectedEditor.Render("##SelectedGoolCode",ImVec2(0.0f,selectedEditorHeight),true);
      if(const std::string clickedWord=selectedEditor.TakeCtrlClickedWord();!clickedWord.empty()){
       activeGoolDocumentationTopic=documentationTopicForToken(clickedWord);
       documentationTabActive=true;
      }
      if(fontCount>1.0f)ImGui::PopFont();
     }
    }else{
     ImGui::TextWrapped("Select a decoded GOOL entry in the Resource Hierarchy to inspect its IR-backed decompilation.");
    }
    ImGui::EndTabItem();
   }
   if(ImGui::BeginTabItem("Scratch Script")){
    documentationTabActive=false;
    ImGui::TextDisabled("Draft source · indentation checked as you type");
    const float diagnosticsHeight=112.0f;
    const ImVec2 editorAvail=ImGui::GetContentRegionAvail();
    const float editorHeight=std::max(140.0f,editorAvail.y-diagnosticsHeight);
    const float fontCount=static_cast<float>(ImGui::GetIO().Fonts->Fonts.Size);
    if(fontCount>1.0f)ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[1]);
    scratchEditor.Render("##ScratchGoolCode",ImVec2(0.0f,editorHeight),false);
    if(fontCount>1.0f)ImGui::PopFont();
    const std::string scratchText=scratchEditor.GetText();
    if(scratchText!=lastScratchAnalysisText){
     analysis=Crash::analyzeGoolScript(scratchText);
     lastScratchAnalysisText=scratchText;
         }
    ImGui::Separator();
    ImGui::Text("Script diagnostics  ·  %zu error(s)",analysis.diagnostics.size());
    ImGui::BeginChild("GoolScriptProblems",ImVec2(0.0f,0.0f),false,
      ImGuiWindowFlags_HorizontalScrollbar);
    if(analysis.diagnostics.empty())ImGui::TextDisabled("No script errors detected.");
    else for(const auto& diagnostic:analysis.diagnostics){
     ImGui::PushID(static_cast<int>(diagnostic.line));
     ImGui::TextColored(ImVec4(1.0f,0.42f,0.36f,1.0f),
       "Error %s  ·  line %zu, column %zu",diagnostic.code.c_str(),
       diagnostic.line,diagnostic.column);
     ImGui::SameLine();ImGui::TextWrapped("%s",diagnostic.message.c_str());
     ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::EndTabItem();
   }
   if(ImGui::BeginTabItem("Documentation",nullptr,documentationTabActive?ImGuiTabItemFlags_SetSelected:0)){
    documentationTabActive=true;
    drawGoolDocumentationPage();
    ImGui::EndTabItem();
   }
   ImGui::EndTabBar();
  }
  ImGui::EndChild();
 }
 ImGui::End();
}

void EditorUI::drawMenu(){
 int& uiScaling=editorPreferences.uiScaling;
 static int appliedScaling=100;
 static ImGuiStyle baseStyle=ImGui::GetStyle();
 auto&io=ImGui::GetIO();
 if(uiScaling!=appliedScaling){
  ImGui::GetStyle()=baseStyle;
  ImGui::GetStyle().ScaleAllSizes(static_cast<float>(uiScaling)/100.0f);
  appliedScaling=uiScaling;
 }
 io.FontGlobalScale=static_cast<float>(uiScaling)/100.0f;
 io.FontDefault=(editorPreferences.useModernFont&&io.Fonts->Fonts.Size>1)?io.Fonts->Fonts[1]:nullptr;
 if(!ImGui::BeginMenuBar())return;
 if(ImGui::BeginMenu("File")){
  if(ImGui::MenuItem("Open NSF...","Ctrl+O")){openDialog_=true;centerOpenDialog_=true;}
  if(ImGui::MenuItem("Save","Ctrl+S",false,nsfValid_&&nsdValid_))saveFiles();
  if(ImGui::MenuItem("Close Workspace",nullptr,false,workspace_.isOpen())){workspace_.close();nsfValid_=nsdValid_=false;resetUndoHistory();status_="Workspace closed.";}
  ImGui::Separator();if(ImGui::MenuItem("Exit")){clearHistoryLog();std::exit(0);}ImGui::EndMenu();
 }
 if(ImGui::BeginMenu("Edit")){if(ImGui::MenuItem("Undo","Ctrl+Z",false,historyCursor_>0U))undo();if(ImGui::MenuItem("Redo","Ctrl+Y",false,historyCursor_+1U<historyLabels_.size()))redo();ImGui::EndMenu();}
 if(ImGui::BeginMenu("Search")){if(ImGui::MenuItem("Find Entry...","Ctrl+F",false,nsfValid_))searchWindow_=true;ImGui::EndMenu();}
 if(ImGui::BeginMenu("View")){ImGui::MenuItem("Properties",nullptr,&editorPreferences.showProperties);ImGui::MenuItem("Console / Diagnostics",nullptr,&editorPreferences.showConsole);ImGui::EndMenu();}
 if(ImGui::BeginMenu("Experimental")){
  if(ImGui::MenuItem("Convert Model/Animation...",nullptr,false,nsfValid_&&gameVersion_==GameVersion::Crash2))convertModelAnimationWindow_=true;
  if(ImGui::IsItemHovered())ImGui::SetTooltip("Inspect Complex Models and every Animation that references the selected Model.");
  if(ImGui::MenuItem("Traditional GOOL Inspection",nullptr,&editorPreferences.traditionalGoolInspection)){activeGoolChunk_=-1;activeGoolEntry_=-1;ImGui::MarkIniSettingsDirty();}
  if(ImGui::IsItemHovered())ImGui::SetTooltip("Use the original GOOL inspection windows instead of the Script Editor and Blueprint workspace.");
  if(ImGui::MenuItem("Create .bak backups during save",nullptr,&editorPreferences.createBakBackup))ImGui::MarkIniSettingsDirty();
  if(ImGui::IsItemHovered())ImGui::SetTooltip("Before saving, copy the previous NSF and NSD to matching .bak files.");
  if(ImGui::MenuItem("Create dated backups during save",nullptr,&editorPreferences.createDatedBackup))ImGui::MarkIniSettingsDirty();
  if(ImGui::IsItemHovered())ImGui::SetTooltip("After preparing the new save, archive the new NSF and NSD using today’s date.");
  bool& useModernFont=editorPreferences.useModernFont;
  if(ImGui::MenuItem("Use modern UI font",nullptr,&useModernFont))io.FontDefault=(useModernFont&&io.Fonts->Fonts.Size>1)?io.Fonts->Fonts[1]:nullptr;
  ImGui::SetNextItemWidth(190.0f*static_cast<float>(uiScaling)/100.0f);
  ImGui::SliderInt("UI Scaling",&uiScaling,100,200,"%d%%");
  ImGui::EndMenu();
 }
 if(ImGui::BeginMenu("Help")){if(ImGui::MenuItem("Extra Tools Installer"))pcsxInstallerWindowOpen=true;if(ImGui::MenuItem("About"))about_=true;ImGui::EndMenu();}
 ImGui::EndMenuBar();
}
bool EditorUI::preparePlayEnvironment(std::filesystem::path& cueFile,
                                         std::filesystem::path& discDirectory,
                                         std::string& error){
 error.clear();
 if(!nsfValid_||!nsdValid_){error="Play requires an opened NSF and its matching NSD.";return false;}
 if(gameVersion_!=GameVersion::Crash2){error="The Play boot prototype currently supports Crash 2 only.";return false;}
 const std::string executableName=editorPreferences.palRegion?"SCES_009.67":"SCUS_941.54";
 std::vector<std::filesystem::path> candidates={
  applicationDirectory_/executableName,
  applicationDirectory_/(executableName+".exe")
 };
 std::filesystem::path sourceExecutable;
 for(const auto&candidate:candidates){
  std::error_code ec;
  if(std::filesystem::is_regular_file(candidate,ec)){sourceExecutable=candidate;break;}
 }
 if(sourceExecutable.empty()){
  error=std::string("Crash 2 ")+(editorPreferences.palRegion?"PAL":"NTSC")+
   " PS-X executable not found beside CrashEdit-VC. Expected "+executableName+
   " (optionally .exe).";;
  return false;
 }
 discDirectory=temporaryDirectory_/"disc";
 std::error_code ec;
 const auto existingStatus=std::filesystem::symlink_status(discDirectory,ec);
 if(!ec&&std::filesystem::is_symlink(existingStatus)){
  error="Refusing to replace temp/disc because it is a symbolic link.";
  return false;
 }
 ec.clear();
 if(std::filesystem::exists(discDirectory,ec)){
  std::filesystem::remove_all(discDirectory,ec);
  if(ec){error="Could not clear the previous temporary disc folder: "+ec.message();return false;}
 }
 ec.clear();
 std::filesystem::create_directories(discDirectory,ec);
 if(ec){error="Could not create temp/disc: "+ec.message();return false;}
 auto fail=[&](const std::string& message){error=message;cleanupPlayEnvironment();return false;};
 const auto stagedExecutable=discDirectory/executableName;
 std::filesystem::copy_file(sourceExecutable,stagedExecutable,std::filesystem::copy_options::overwrite_existing,ec);
 if(ec)return fail("Could not stage the Crash 2 executable: "+ec.message());
 const std::string nsfStem=nsfPath_.stem().string();
 if(nsfStem.size()<8U)return fail("Crash 2 NSF filename must contain its two-digit hexadecimal level ID at characters 7-8 (the original CrashEdit convention).");
 auto hexDigit=[](char ch)->int{
  if(ch>='0'&&ch<='9')return ch-'0';
  if(ch>='a'&&ch<='f')return ch-'a'+10;
  if(ch>='A'&&ch<='F')return ch-'A'+10;
  return -1;
 };
 const int levelHigh=hexDigit(nsfStem[6]),levelLow=hexDigit(nsfStem[7]);
 if(levelHigh<0||levelLow<0)return fail("Could not read the Crash 2 level ID from NSF filename '"+nsfStem+"'. Expected two hexadecimal digits at characters 7-8, matching CrashEdit-RE.");
 const unsigned int bootLevel=static_cast<unsigned int>((levelHigh<<4)|levelLow);
 // Patch the byte in the staged PS-X EXE image. Its 0x800-byte header stores
 // the RAM load address at 0x18 and payload size at 0x1C.
 std::array<std::uint8_t,0x800> exeHeader{};
 {
  std::ifstream input(stagedExecutable,std::ios::binary);
  if(!input)return fail("Could not read the staged Crash 2 PS-X executable.");
  input.read(reinterpret_cast<char*>(exeHeader.data()),static_cast<std::streamsize>(exeHeader.size()));
  if(input.gcount()!=static_cast<std::streamsize>(exeHeader.size())||
     std::memcmp(exeHeader.data(),"PS-X EXE",8U)!=0)
   return fail("The staged Crash 2 executable has an invalid or truncated PS-X EXE header.");
 }
 auto readHeaderU32=[&](std::size_t offset){
  return static_cast<std::uint32_t>(exeHeader[offset])|
         (static_cast<std::uint32_t>(exeHeader[offset+1U])<<8U)|
         (static_cast<std::uint32_t>(exeHeader[offset+2U])<<16U)|
         (static_cast<std::uint32_t>(exeHeader[offset+3U])<<24U);
 };
 constexpr std::uint32_t bootLevelAddress=0x800117E4U;
 const std::uint32_t loadAddress=readHeaderU32(0x18U);
 const std::uint32_t loadSize=readHeaderU32(0x1CU);
 if(bootLevelAddress<loadAddress||
    static_cast<std::uint64_t>(bootLevelAddress-loadAddress)>=loadSize)
  return fail("Crash 2 boot-level address 0x800117E4 is outside the PS-X EXE load range.");
 const std::uint64_t patchOffset=0x800ULL+
  static_cast<std::uint64_t>(bootLevelAddress-loadAddress);
 if(patchOffset>static_cast<std::uint64_t>(std::numeric_limits<std::streamoff>::max()))
  return fail("Crash 2 boot-level patch offset is out of range.");
 const auto executableSize=std::filesystem::file_size(stagedExecutable,ec);
 if(ec||patchOffset>=executableSize)
  return fail("Crash 2 boot-level patch offset exceeds the staged executable file.");
 {
  std::fstream executable(stagedExecutable,std::ios::binary|std::ios::in|std::ios::out);
  if(!executable)return fail("Could not open the staged Crash 2 executable for level patching.");
  executable.seekp(static_cast<std::streamoff>(patchOffset),std::ios::beg);
  const char levelByte=static_cast<char>(bootLevel);
  executable.write(&levelByte,1);
  if(!executable.good())return fail("Could not patch the Crash 2 boot-level byte in the staged executable.");
 }
 const auto bootScript=discDirectory/"CrashEdit-BootLevel.lua";
 {
  std::ofstream output(bootScript,std::ios::binary|std::ios::trunc);
  if(!output)return fail("Could not create the temporary Crash 2 boot-level Lua script.");
  std::string controlPath=(discDirectory/"CrashEdit-Control.txt").string();
  std::string luaControlPath;
  for(char ch:controlPath){if(ch=='\\'||ch=='"')luaControlPath+='\\';luaControlPath+=ch;}
  output<<"-- Generated by CrashEdit-VC. The level byte is patched into the staged PS-X EXE before boot.\n"
        <<"print('[CrashEdit-VC] Crash 2 level byte patched before boot: 0x"
        <<std::uppercase<<std::hex<<std::setw(2)<<std::setfill('0')<<bootLevel<<" at RAM 0x800117E4')\n"
        <<"local controlPath = \""<<luaControlPath<<"\"\n"
        <<"local ackPath = controlPath .. \".ack\"\n"
        <<"local spuSettings = assert(PCSX.settings.spu, 'PCSX SPU settings are unavailable')\n"
        <<"local function setVolume(level)\n"
        <<" level = math.max(0, math.min(1, level))\n"
        <<" spuSettings.Volume = math.floor(level * 3 + 0.5)\n"
        <<" spuSettings.Mute = level <= 0.0001\n"
        <<" return true\n"
        <<"end\n"
        <<"local function pollControl()\n"
        <<" local file = io.open(controlPath, 'r')\n"
        <<" if file then\n"
        <<"  local command = file:read('*l'); file:close(); os.remove(controlPath)\n"
        <<"  if command then\n"
        <<"   local ok, message = pcall(function()\n"
        <<"    if command == 'pause' then PCSX.pauseEmulator()\n"
        <<"    elseif command == 'resume' then PCSX.resumeEmulator()\n"
        <<"    elseif command == 'reset' then PCSX.hardResetEmulator()\n"
        <<"    elseif command:match('^volume=') then\n"
        <<"     local value = tonumber(command:sub(8)); assert(value, 'Invalid volume value')\n"
        <<"     assert(setVolume(value), 'PCSX SPU volume setting could not be updated')\n"
        <<"     print('[CrashEdit-VC] Applied PCSX SPU volume: '..tostring(spuSettings.Volume)..', muted='..tostring(spuSettings.Mute))\n"
        <<"    else error('Unknown control command: '..tostring(command)) end\n"
        <<"   end)\n"
        <<"   local ackTempPath = ackPath .. '.tmp'\n"
        <<"   local ack = io.open(ackTempPath, 'w')\n"
        <<"   if ack then\n"
        <<"    ack:write(command..'\\n'..tostring(ok)..'\\n'..tostring(message or '')..'\\n'); ack:close()\n"
        <<"    os.remove(ackPath); local renamed, renameError = os.rename(ackTempPath, ackPath)\n"
        <<"    if not renamed then printError('[CrashEdit-VC] Could not publish control acknowledgement: '..tostring(renameError)) end\n"
        <<"   else printError('[CrashEdit-VC] Could not create control acknowledgement file.') end\n"
        <<"   if not ok then printError('[CrashEdit-VC] Control command failed: '..tostring(message)) end\n"
        <<"  end\n"
        <<" end\n"
        <<"end\n"
        <<"-- Read-only Crash 2 telemetry for the Play Game Inspector.\n"
        <<"local inspectorSetupOk, inspectorSetupError = pcall(function()\n"
        <<"local ffi = require('ffi')\n"
        <<"local ram = PCSX.getMemPtr()\n"
        <<"assert(ram ~= nil, 'PCSX emulated RAM pointer is unavailable')\n"
        <<"local function readU32(address) return tonumber(ffi.cast('uint32_t*', ram + (address % 0x200000))[0]) end\n"
        <<"local function readS32(address) return tonumber(ffi.cast('int32_t*', ram + (address % 0x200000))[0]) end\n"
        <<"local function readU16(address) return tonumber(ffi.cast('uint16_t*', ram + (address % 0x200000))[0]) end\n"
        <<"local function readS16(address) return tonumber(ffi.cast('int16_t*', ram + (address % 0x200000))[0]) end\n"
        <<"local globalBase = "<<(editorPreferences.palRegion?"0x8006CE08":"0x8006CB70")<<"\n"
        <<"local cameraWriteEvents = {}\nlocal cameraWriteBreakpoints = {}\nlocal cameraWriteIndices = {37, 38, 39, 40, 41, 42, 119}\nfor _, index in ipairs(cameraWriteIndices) do\n local watchedIndex = index\n local target = globalBase + watchedIndex * 4\n local bp = PCSX.addBreakpoint(target, 'Write', 4, 'CrashEdit Camera Write Watch', function(address, width, cause)\n  local registers = PCSX.getRegisters()\n  local pc = tonumber(registers.rawPC)\n  local instruction = tonumber(registers.code)\n  local oldValue = readU32(target)\n  cameraWriteEvents[#cameraWriteEvents + 1] = string.format('%d,%08X,%08X,%08X,%d', watchedIndex, pc, instruction, oldValue, width)\n  if #cameraWriteEvents > 32 then table.remove(cameraWriteEvents, 1) end\n  return true\n end, 'CrashEdit Camera Global ' .. tostring(watchedIndex))\n cameraWriteBreakpoints[#cameraWriteBreakpoints + 1] = bp\nend\n"
        <<"local pageSystem = "<<(editorPreferences.palRegion?"0x80067820":"0x80067588")<<"\n"
        <<"local playerPointerAddress = "<<(editorPreferences.palRegion?"0x8006CDA8":"0x8006CB10")<<"\n"
        <<"local objectLists = "<<(editorPreferences.palRegion?"0x8006CDB0":"0x8006CB18")<<"\n"
        <<"local objectGoolOffset = 0x10\n"
        <<"local objectProcOffset = 0x40\n"
        <<"local function eidToName(value)\n"
        <<" local charset = '0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_!'\n"
        <<" local name = {}\n"
        <<" for shift = 25, 1, -6 do local index = ((value >> shift) & 0x3F) + 1; name[#name+1] = charset:sub(index,index) end\n"
        <<" return table.concat(name)\n"
        <<"end\n"
        <<"local inspectorFfi = ffi\n"
        <<"local inspectorMap = nil\n"
        <<"local inspectorPayload = nil\n"
        <<"local inspectorPid = nil\n"
        <<"local inspectorWriteSequence = nil\n"
        <<"local inspectorWriteIndex = nil\n"
        <<"local inspectorWriteValue = nil\n"
        <<"local inspectorWriteAck = nil\n"
        <<"local inspectorCameraHoldMask = nil\n"
        <<"local inspectorCameraHoldValues = nil\n"
        <<"if ffi.os == 'Windows' then\n"
        <<" inspectorFfi.cdef[[unsigned long __stdcall GetCurrentProcessId(void); void* __stdcall OpenFileMappingA(unsigned long, int, const char*); void* __stdcall MapViewOfFile(void*, unsigned long, unsigned long, unsigned long, unsigned long long); int __stdcall CloseHandle(void*);]]\n"
        <<" inspectorPid = tonumber(inspectorFfi.C.GetCurrentProcessId())\n"
        <<"else\n"
        <<" inspectorFfi.cdef[[int getpid(void); int shm_open(const char*, int, unsigned int); int close(int); void* mmap(void*, unsigned long, int, int, int, long);]]\n"
        <<" inspectorPid = tonumber(inspectorFfi.C.getpid())\n"
        <<"end\n"
        <<"local function connectInspectorChannel()\n"
        <<" if inspectorMap ~= nil then return true end\n"
        <<" local map = nil\n"
        <<" if ffi.os == 'Windows' then\n"
        <<"  local name = 'pcsx-redux-inspector-'..tostring(inspectorPid)\n"
        <<"  local handle = inspectorFfi.C.OpenFileMappingA(0xF001F, 0, name)\n"
        <<"  if handle == nil then return false end\n"
        <<"  map = inspectorFfi.C.MapViewOfFile(handle, 0xF001F, 0, 0, 65584)\n"
        <<"  if map == nil then inspectorFfi.C.CloseHandle(handle); return false end\n"
        <<"  inspectorFfi.C.CloseHandle(handle)\n"
        <<" else\n"
        <<"  local name = '/pcsx-redux-inspector-'..tostring(inspectorPid)\n"
        <<"  local fd = inspectorFfi.C.shm_open(name, 2, 0)\n"
        <<"  if fd < 0 then return false end\n"
        <<"  map = inspectorFfi.C.mmap(nil, 65584, 3, 1, fd, 0)\n"
        <<"  inspectorFfi.C.close(fd)\n"
        <<"  if map == inspectorFfi.cast('void*', -1) then return false end\n"
        <<" end\n"
        <<" inspectorMap = inspectorFfi.cast('uint8_t*', map)\n"
        <<" inspectorPayload = inspectorFfi.cast('char*', inspectorMap + 4)\n"
        <<" inspectorWriteSequence = inspectorFfi.cast('uint32_t*', inspectorMap + 65536)\n"
        <<" inspectorWriteIndex = inspectorWriteSequence + 1\n"
        <<" inspectorWriteValue = inspectorWriteSequence + 2\n"
        <<" inspectorWriteAck = inspectorWriteSequence + 3\n"
        <<" inspectorCameraHoldMask = ffi.cast('uint32_t*', inspectorMap + 65552)\n"
        <<" inspectorCameraHoldValues = inspectorCameraHoldMask + 1\n"
        <<" return true\n"
        <<"end\n"
        <<"local function sampleInspector()\n"
        <<" ram = PCSX.getMemPtr()\n if ram == nil then return end\n"
        <<" if not connectInspectorChannel() then return end\n"
        <<" -- Apply one queued host write before publishing the next live snapshot.\n"
        <<" local writeSeq = tonumber(inspectorWriteSequence[0])\n"
        <<" local writeAck = tonumber(inspectorWriteAck[0])\n"
        <<" if writeSeq ~= writeAck then\n"
        <<"  local writeIndex = tonumber(inspectorWriteIndex[0])\n"
        <<"  local writeValue = tonumber(inspectorWriteValue[0])\n"
        <<"  if writeIndex == 37 or writeIndex == 38 or writeIndex == 39 or writeIndex == 40 or writeIndex == 41 or writeIndex == 42 or writeIndex == 119 then\n"
        <<"   local writeAddress = (globalBase + writeIndex * 4) % 0x200000\n"
        <<"   local writePointer = ffi.cast('uint32_t*', ram + writeAddress)\n"
        <<"   writePointer[0] = writeValue\n"
        <<"   local readBack = tonumber(writePointer[0])\n"
        <<"   if readBack ~= writeValue then printError(string.format('[CrashEdit-VC] RAM write verification failed: global %d requested %08X, read back %08X', writeIndex, writeValue, readBack)) end\n"
        <<"  else printError('[CrashEdit-VC] Rejected unsupported Inspector write index: '..tostring(writeIndex)) end\n"
        <<"  inspectorWriteAck[0] = writeSeq\n"
        <<" end\n"
        <<" local ok, payload = pcall(function()\n"
        <<"  local values = {}\n"
        <<"  for eventIndex, event in ipairs(cameraWriteEvents) do values[#values+1] = 'writewatch'..eventIndex..'='..event end\n  values[#values+1] = 'writewatch_count='..#cameraWriteEvents\n"
        <<"  values[#values+1] = 'ramHostBase='..string.format('%X', tonumber(ffi.cast('uint64_t', ram)))\n"
        <<"  local function global(index) return readU32(globalBase + index * 4) end\n"
        <<"  local function globalSigned(index) return readS32(globalBase + index * 4) end\n"
        <<"  local globalCount = globalBase == 0x8006CE08 and 152 or 150\n"
        <<"  for index = 0, globalCount - 1 do values[#values+1] = 'global'..index..'='..global(index) end\n"
        <<"  values[#values+1] = 'tick='..global(79)\n"
        <<"  -- Crash 2 LEVEL is the level character/index in the high byte; CURRENTLEVEL (20) is a runtime selector, not the display ID.\n"
        <<"  values[#values+1] = 'level='..string.format('%02X', (global(0) >> 8) & 0xFF)\n"
        <<"  -- Match script.lua: Crash 2 number globals are signed 8.8 values.\n"
        <<"  values[#values+1] = 'lives='..globalSigned(24)\n"
        <<"  values[#values+1] = 'health='..globalSigned(25)\n"
        <<"  values[#values+1] = 'fruit='..globalSigned(26)\n"
        <<"  -- BOXCOUNT is displayed as its decoded 8.8 count.\n"
        
        <<"  values[#values+1] = 'boxes='..globalSigned(62)\n"
        <<"  values[#values+1] = 'levelboxes='..globalSigned(148)\n"
        <<"  values[#values+1] = 'gems='..globalSigned(97)\n"
        <<"  local player = readU32(playerPointerAddress)\n"
        <<"  values[#values+1] = 'player='..player\n"
        <<"  if player >= 0x80000000 and player < 0x80200000 and player % 4 == 0 then\n"
        <<"   local gool = readU32(player + objectGoolOffset)\n"
        <<"   local goolEid = gool >= 0x80000000 and gool < 0x80200000 and readU32(gool + 4) or 0\n"
        <<"   values[#values+1] = 'player_eid='..eidToName(goolEid)\n"
        <<"   values[#values+1] = 'player_state='..readU32(player + 0x1C)\n"
                <<"  else values[#values+1] = 'player_eid=unavailable'; values[#values+1] = 'player_state=unavailable' end\n"
        <<"  -- Mirror HDBG Game Objects traversal, bounded to avoid corrupt/cyclic lists.\n"
        <<"  local objectCount, objectIndex, visited = 0, 0, {}\n"
        <<"  local function walkObjects(obj, depth)\n"
        <<"   if obj == 0 or depth > 32 or objectCount >= 97 or visited[obj] then return end\n"
        <<"   if obj < 0x80000000 or obj >= 0x80200000 or obj % 4 ~= 0 then return end\n"
        <<"   visited[obj] = true\n"
        <<"   local gool = readU32(obj + objectGoolOffset)\n"
        <<"   local eid = 'unavailable'\n"
        <<"   if gool >= 0x80000000 and gool < 0x80200000 and gool % 4 == 0 then eid = eidToName(readU32(gool + 4)) end\n"
        <<"   local spawn = readU32(obj + objectProcOffset + 29 * 4)\n"
        <<"   local state = readU32(obj + 0x1C)\n"
        <<"   values[#values+1] = 'object'..objectIndex..'='..obj..','..eid..','..spawn..','..state..','..(obj == player and '1' or '0')\n"
        <<"   objectIndex = objectIndex + 1; objectCount = objectCount + 1\n"
        <<"   walkObjects(readU32(obj + objectProcOffset + 3 * 4), depth + 1)\n"
        <<"   walkObjects(readU32(obj + objectProcOffset + 2 * 4), depth + 1)\n"
        <<"  end\n"
        <<"  for listIndex = 0, 7 do walkObjects(readU32(objectLists + listIndex * 8 + 4), 0) end\n"
        <<"  values[#values+1] = 'object_count='..objectCount\n"
        <<"  -- Crash 2 PAL player object uses objprocoff=0x40; fields 8,9,10 are XYZ.\n"
        <<"  if player >= 0x80000000 and player < 0x80200000 and player % 4 == 0 then\n"
        <<"   values[#values+1] = 'player_x='..readS32(player + 0x40 + 8 * 4)\n"
        <<"   values[#values+1] = 'player_y='..readS32(player + 0x40 + 9 * 4)\n"
        <<"   values[#values+1] = 'player_z='..readS32(player + 0x40 + 10 * 4)\n"
        <<"  else\n"
        <<"   values[#values+1] = 'player_x=unavailable'\n"
        <<"   values[#values+1] = 'player_y=unavailable'\n"
        <<"   values[#values+1] = 'player_z=unavailable'\n"
        <<"  end\n"
        <<"  -- Match script.lua print_chunk_info(): 44-byte slots and signed state at +4.\n"
        <<"  local count = readU32(pageSystem + 40)\n"
        <<"  if count > 64 then count = 0 end\n"
        <<"  values[#values+1] = 'chunk_count='..count\n"
        <<"  for index = 0, count - 1 do\n"
        <<"   local entry = pageSystem + 44 + index * 44\n"
        <<"   local pageIndex = readS16(entry + 8)\n"
        <<"   local pageState = readS16(entry + 4)\n"
        <<"   local pageRw = readU16(entry + 6)\n"
        <<"   local pageReq = readU16(entry + 10)\n"
        <<"   local pageCid = readU32(entry + 20)\n"
         <<"   local pageEid = readU32(entry + 24)\n"
         <<"   local pageUnk3 = readU32(entry + 28)\n"
         <<"   local pageUnk4 = readU32(entry + 32)\n"
        <<"   -- The HDBG chunk-load hook resolves EIDs through the slot's chunk pointer.\n"
        <<"   local chunkPtr = readU32(entry)\n"
        <<"   local chunkType, chunkId = -1, 'unavailable'\n"
        <<"   if chunkPtr >= 0x80000000 and chunkPtr < 0x80200000 and chunkPtr % 4 == 0 then\n"
        <<"    chunkType = readU16(chunkPtr + 2)\n"
        <<"    local rawId = readU32(chunkPtr + 4)\n"
        <<"    if chunkType == 1 then chunkId = eidToName(rawId) elseif pageEid ~= 0 then chunkId = eidToName(pageEid) else chunkId = string.format('%08X', rawId) end\n"
        <<"   end\n"
        <<"   values[#values+1] = 'chunk'..index..'='..pageIndex..','..string.format('%04X', pageState & 0xFFFF)..','..pageRw..','..pageReq..','..pageCid..','..chunkType..','..chunkId\n"
        <<"  end\n"
         <<"  return table.concat(values, '\\n')..'\\n'\n"
        <<" end)\n"
        <<" if not ok then printError('[CrashEdit-VC] Inspector read failed: '..tostring(payload)); return end\n"
        <<" if #payload >= 65532 then printError('[CrashEdit-VC] Inspector payload exceeded shared-memory capacity'); return end\n"
        <<" local sequence = inspectorFfi.cast('uint32_t*', inspectorMap)\n"
        <<" local current = tonumber(sequence[0]); if current % 2 ~= 0 then current = current + 1 end\n"
        <<" sequence[0] = current + 1\n"
        <<" inspectorFfi.copy(inspectorPayload, payload, #payload)\n"
        <<" inspectorPayload[#payload] = 0\n"
        <<" sequence[0] = current + 2\n"
        <<"end\n"
        <<"local inspectorTimer = luv.new_timer()\n"
        <<"-- luv callbacks are not a safe place for emulator memory access; marshal sampling and writes onto PCSX-Redux main loop.\n"
        <<"inspectorTimer:start(0, 100, function() PCSX.nextTick(sampleInspector) end)\n"
        <<"-- Apply camera freezes from PCSX-Redux frame callback, not the 100 ms host-poll timer.\n"
        <<"local cameraGlobalIndices = {37, 38, 39, 40, 41, 42, 119}\n"
        <<"function DrawImguiFrame()\n"
        <<" ram = PCSX.getMemPtr()\n if ram == nil then return end\n"
        <<" if not connectInspectorChannel() then return end\n"
        <<" local ok, message = pcall(function()\n"
        <<"  local holdMask = tonumber(inspectorCameraHoldMask[0])\n"
        <<"  for slot = 0, 6 do\n"
        <<"   if (holdMask & (1 << slot)) ~= 0 then\n"
        <<"    local index = cameraGlobalIndices[slot + 1]\n"
        <<"    local address = (globalBase + index * 4) % 0x200000\n"
        <<"    ffi.cast(\"uint32_t*\", ram + address)[0] = inspectorCameraHoldValues[slot]\n"
        <<"   end\n"
        <<"  end\n"
        <<" end)\n"
        <<" if not ok then printError(\"[CrashEdit-VC] Camera freeze failed: \"..tostring(message)) end\n"
        <<"end\n"
        <<"inspectorQuittingListener = PCSX.Events.createEventListener('Quitting', function() inspectorTimer:stop(); inspectorTimer:close() end)\n"
        <<"end)\n"
        <<"if not inspectorSetupOk then printError('[CrashEdit-VC] Game Inspector disabled: '..tostring(inspectorSetupError)) end\n"
        <<"controlTimer = luv.new_timer()\n"
        <<"controlTimer:start(0, 25, function()\n"
        <<" local ok, message = pcall(pollControl)\n"
        <<" if not ok then printError('[CrashEdit-VC] Control polling failed: '..tostring(message)) end\n"
        <<"end)\n"
        <<"controlQuittingListener = PCSX.Events.createEventListener('Quitting', function()\n"
        <<" controlTimer:stop(); controlTimer:close()\n"
        <<"end)\n"
        <<"print('[CrashEdit-VC] Libuv control timer ready; PCSX SPU volume='..tostring(spuSettings.Volume)..', muted='..tostring(spuSettings.Mute))\n";
  if(!output.good())return fail("Could not finish writing the temporary Crash 2 boot-level Lua script.");
 }
 if(!nsf_.commitAnimationEdits(error))return fail("Could not prepare the edited NSF: "+error);
 std::vector<std::uint8_t> nsfBytes,nsdBytes;
 if(!nsf_.saveUncompressedBytes(nsfBytes,error))return fail("Could not serialize the opened NSF: "+error);
 if(!nsd_.saveBytes(nsdBytes,error))return fail("Could not serialize the opened NSD: "+error);
 const auto dataDirectory=discDirectory/"S0";
 std::filesystem::create_directories(dataDirectory,ec);
 if(ec)return fail("Could not create temp/disc/S0: "+ec.message());
 const auto nsfName=nsfPath_.filename().empty()?std::filesystem::path("LEVEL.NSF"):nsfPath_.filename();
 const auto nsdName=nsdPath_.filename().empty()?std::filesystem::path("LEVEL.NSD"):nsdPath_.filename();
 auto writeBytes=[&](const std::filesystem::path& path,const std::vector<std::uint8_t>& bytes){
  std::ofstream output(path,std::ios::binary|std::ios::trunc);
  if(!output)return false;
  output.write(reinterpret_cast<const char*>(bytes.data()),static_cast<std::streamsize>(bytes.size()));
  return output.good();
 };
 if(!writeBytes(dataDirectory/nsfName,nsfBytes))return fail("Could not write the staged NSF copy into temp/disc/S0.");
 if(!writeBytes(dataDirectory/nsdName,nsdBytes))return fail("Could not write the staged NSD copy into temp/disc/S0.");
 const std::string systemCnf="BOOT=cdrom:\\"+executableName+";1\r\nTCB=4\r\nEVENT=10\r\nSTACK=801FFFF0\r\n";
 {
  std::ofstream output(discDirectory/"SYSTEM.CNF",std::ios::binary|std::ios::trunc);
  if(!output)return fail("Could not generate temp/disc/SYSTEM.CNF.");
  output.write(systemCnf.data(),static_cast<std::streamsize>(systemCnf.size()));
  if(!output.good())return fail("Could not write temp/disc/SYSTEM.CNF.");
 }
 auto xmlEscape=[](const std::string& value){
  std::string out;
  for(char ch:value){
   switch(ch){case '&':out+="&amp;";break;case '<':out+="&lt;";break;case '>':out+="&gt;";break;
    case '"':out+="&quot;";break;case '\'':out+="&apos;";break;default:out+=ch;break;}
  }
  return out;
 };
 const auto executableDiscName=xmlEscape(executableName);
 const auto nsfDiscName=xmlEscape(nsfName.string());
 const auto nsdDiscName=xmlEscape(nsdName.string());
 const std::string project=
  "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
  "<iso_project image_name=\"CrashEdit-Temp.bin\" cue_sheet=\"CrashEdit-Temp.cue\">\n"
  " <track type=\"data\" cdvd_style=\"false\">\n"
  "  <identifiers system=\"PLAYSTATION\" application=\"PLAYSTATION\" volume=\"CRASHEDIT\"/>\n"
  "  <directory_tree>\n"
  "   <file name=\"SYSTEM.CNF\" source=\"SYSTEM.CNF\"/>\n"
  "   <file name=\""+executableDiscName+"\" source=\""+executableDiscName+"\"/>\n"
  "   <dir name=\"S0\">\n"
  "    <file name=\""+nsfDiscName+"\" source=\"S0/"+nsfDiscName+"\"/>\n"
  "    <file name=\""+nsdDiscName+"\" source=\"S0/"+nsdDiscName+"\"/>\n"
  "   </dir>\n"
  "  </directory_tree>\n"
  " </track>\n"
  "</iso_project>\n";
 const auto projectFile=discDirectory/"CrashEdit-Temp.xml";
 {
  std::ofstream output(projectFile,std::ios::binary|std::ios::trunc);
  if(!output)return fail("Could not write the temporary mkpsxiso project.");
  output.write(project.data(),static_cast<std::streamsize>(project.size()));
  if(!output.good())return fail("Could not finish writing the temporary mkpsxiso project.");
 }
#ifdef _WIN32
 const auto builder=applicationDirectory_/"emu"/"mkpsxiso"/"mkpsxiso.exe";
#else
 const auto builder=applicationDirectory_/"emu"/"mkpsxiso"/"mkpsxiso";
#endif
 if(!PcsxRedux::buildDiscImage(builder,projectFile,error))return fail(error);
 cueFile=discDirectory/"CrashEdit-Temp.cue";
 if(!std::filesystem::is_regular_file(cueFile)||!std::filesystem::is_regular_file(discDirectory/"CrashEdit-Temp.bin"))
  return fail("mkpsxiso reported success but the temporary BIN/CUE files are missing.");
 return true;
}
void EditorUI::cleanupPlayEnvironment(){
 const auto discDirectory=temporaryDirectory_/"disc";
 std::error_code ec;
 const auto state=std::filesystem::symlink_status(discDirectory,ec);
 if(!ec&&std::filesystem::is_symlink(state))return;
 ec.clear();
 if(std::filesystem::exists(discDirectory,ec))std::filesystem::remove_all(discDirectory,ec);
}
void EditorUI::sendPcsxCommand(const std::string& command){
 if(pcsxCommandFile_.empty()||!pcsxRedux_.isRunning()){pcsxStatus_="Could not send PCSX-Redux command: emulator is not running.";return;}
 const auto temporary=pcsxCommandFile_.string()+".tmp";
 {std::ofstream output(temporary,std::ios::binary|std::ios::trunc);if(!output){pcsxStatus_="Could not create PCSX-Redux control command file.";return;}output<<command<<"\n";if(!output.good()){pcsxStatus_="Could not write PCSX-Redux control command file.";return;}}
 std::error_code ec;std::filesystem::rename(temporary,pcsxCommandFile_,ec);
 if(ec){std::filesystem::remove(pcsxCommandFile_,ec);ec.clear();std::filesystem::rename(temporary,pcsxCommandFile_,ec);}
 if(ec){pcsxStatus_="Could not queue PCSX-Redux command: "+ec.message();return;}
 pcsxStatus_="Command queued for PCSX-Redux: "+command;
}
void EditorUI::stopPlaySession(){
 pcsxRedux_.stop();
 for(const auto&line:pcsxRedux_.takeOutputLines())Diagnostics::log(DiagnosticLevel::Info,"[PCSX-Redux] "+line);
 pcsxSessionActive_=false;
 pcsxFrameAvailable_=false;
 pcsxCommandFile_.clear();
 pcsxCommandAckFile_.clear();
 cleanupPlayEnvironment();
}

void EditorUI::drawPcsxReduxWindow(){
 for(const auto&line:pcsxRedux_.takeOutputLines())Diagnostics::log(DiagnosticLevel::Info,"[PCSX-Redux] "+line);
 if(!pcsxCommandAckFile_.empty()){
  std::ifstream ack(pcsxCommandAckFile_,std::ios::binary);
  if(ack){
   std::string command,success,detail;
   std::getline(ack,command);std::getline(ack,success);std::getline(ack,detail);ack.close();
   std::error_code ackError;std::filesystem::remove(pcsxCommandAckFile_,ackError);
   if(success=="true"){
    if(command=="pause")pcsxPaused_=true;
    else if(command=="resume"||command=="reset")pcsxPaused_=false;
    pcsxStatus_="PCSX-Redux applied: "+command+".";
   }else if(!command.empty())pcsxStatus_="PCSX-Redux command failed ("+command+"): "+detail;
  }
 }
 if(pcsxPlayRequested_){
  // Keep the Play surface docked beside the 3D Zone Editor.
  if(ImGuiWindow* viewportWindow=ImGui::FindWindowByName("3D Zone Editor")){
   if(viewportWindow->DockNode)
    ImGui::SetNextWindowDockID(viewportWindow->DockNode->ID,ImGuiCond_Always);
  }
  ImGui::SetNextWindowCollapsed(false,ImGuiCond_Always);
  ImGui::SetNextWindowFocus();
  pcsxPlayRequested_=false;
  if(pcsxRedux_.isRunning()){
   pcsxStatus_="PCSX-Redux is already running. Stop it before starting another session.";
  }else{
   std::filesystem::path cueFile,discDirectory;
   std::string error;
   if(preparePlayEnvironment(cueFile,discDirectory,error)){
    if(pcsxRedux_.launch(std::filesystem::u8path(pcsxExecutablePath_),cueFile,discDirectory/"CrashEdit-BootLevel.lua",error)){
     pcsxSessionActive_=true;pcsxFrameAvailable_=false;pcsxTextureFrame_=0;pcsxCommandFile_=discDirectory/"CrashEdit-Control.txt";pcsxCommandAckFile_=discDirectory/"CrashEdit-Control.txt.ack";pcsxInspectorValues_.clear();pcsxPaused_=false;
     pcsxStatus_="PCSX-Redux fast boot enabled. Applying Crash 2 PAL boot-level selection; waiting for the shared display.";
    }else{pcsxStatus_=error;cleanupPlayEnvironment();}
   }else pcsxStatus_=error;
  }
 }

 // Poll and upload the emulator framebuffer every application frame. This
 // must not depend on whether the Play dock tab is selected, collapsed, or
 // even currently open; ImGui::Begin() can return false for inactive tabs.
 const bool running=pcsxRedux_.isRunning();
 if(running){
  if(pcsxRedux_.readDisplayFrame(pcsxDisplayInfo_,pcsxVram_)){
   pcsxFrameAvailable_=pcsxDisplayInfo_.enabled;
   if(pcsxFrameAvailable_&&(!pcsxTexture_||pcsxDisplayInfo_.frame!=pcsxTextureFrame_)&&!pcsxDisplayInfo_.depth24){
    const int x=pcsxDisplayInfo_.x,y=pcsxDisplayInfo_.y;
    const int width=pcsxDisplayInfo_.width,height=pcsxDisplayInfo_.height;
    if(x>=0&&y>=0&&width>0&&height>0&&x+width<=1024&&y+height<=512){
     pcsxRgb_.resize(static_cast<std::size_t>(width)*static_cast<std::size_t>(height)*3U);
     for(int row=0;row<height;++row){
      for(int column=0;column<width;++column){
       const std::uint16_t pixel=pcsxVram_[static_cast<std::size_t>(y+row)*1024U+static_cast<std::size_t>(x+column)];
       const std::size_t out=(static_cast<std::size_t>(row)*static_cast<std::size_t>(width)+static_cast<std::size_t>(column))*3U;
       pcsxRgb_[out]=static_cast<std::uint8_t>(((pixel&0x1fU)*255U)/31U);
       pcsxRgb_[out+1U]=static_cast<std::uint8_t>((((pixel>>5U)&0x1fU)*255U)/31U);
       pcsxRgb_[out+2U]=static_cast<std::uint8_t>((((pixel>>10U)&0x1fU)*255U)/31U);
      }
     }
     if(!pcsxTexture_)GL::GenTextures(1,&pcsxTexture_);
     GL::BindTexture(GL_TEXTURE_2D,pcsxTexture_);
     GL::TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
     GL::TexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
     GL::PixelStorei(GL_UNPACK_ALIGNMENT,1);
     GL::TexImage2D(GL_TEXTURE_2D,0,GL_RGB,width,height,0,GL_RGB,GL_UNSIGNED_BYTE,pcsxRgb_.data());
     pcsxTextureWidth_=width;pcsxTextureHeight_=height;pcsxTextureFrame_=pcsxDisplayInfo_.frame;
    }
   }
   if(pcsxStatus_.rfind("PCSX-Redux:",0)!=0&&pcsxStatus_.rfind("Command queued",0)!=0&&pcsxStatus_.rfind("Could not",0)!=0)pcsxStatus_="Connected to PCSX-Redux shared display.";
  }else if(!pcsxFrameAvailable_){
   pcsxStatus_="PCSX-Redux is running, but no shared-display frame has arrived. Check Console / Diagnostics for emulator output.";
  }
 }else{
  pcsxFrameAvailable_=false;
  if(pcsxSessionActive_){
   pcsxSessionActive_=false;cleanupPlayEnvironment();
   pcsxStatus_="PCSX-Redux closed; temporary disc files deleted.";
  }
 }

 // While the emulator is active, keyboard navigation belongs to the game.
 ImGuiIO& io=ImGui::GetIO();
 if(running&&!pcsxInputFocusActive_){
  pcsxKeyboardNavWasEnabled_=(io.ConfigFlags&ImGuiConfigFlags_NavEnableKeyboard)!=0;
  pcsxInputFocusActive_=true;
 }
 if(running)io.ConfigFlags&=~ImGuiConfigFlags_NavEnableKeyboard;
 else if(pcsxInputFocusActive_){
  if(pcsxKeyboardNavWasEnabled_)io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;
  pcsxInputFocusActive_=false;
 }
 if(running){
  std::uint16_t buttons=0xffffU;
  if(!padBindingsWindowOpen_){
   for(std::size_t i=0;i<editorPreferences.padBindings.size();++i){
    const auto& binding=editorPreferences.padBindings[i];
    bool pressed=false;
    if(binding.device==1&&binding.code>ImGuiKey_None&&binding.code<ImGuiKey_COUNT){
     pressed=ImGui::IsKeyDown(static_cast<ImGuiKey>(binding.code));
    }else if(binding.device==2){
     for(int joystick=GLFW_JOYSTICK_1;joystick<=GLFW_JOYSTICK_LAST;++joystick){
      if(!glfwJoystickIsGamepad(joystick))continue;
      const char* guid=glfwGetJoystickGUID(joystick);
      if(!binding.gamepadGuid.empty()&&(!guid||binding.gamepadGuid!=guid))continue;
      GLFWgamepadstate state{};
      if(!glfwGetGamepadState(joystick,&state))continue;
      if(binding.code>=0&&binding.code<=GLFW_GAMEPAD_BUTTON_LAST)pressed=state.buttons[binding.code]==GLFW_PRESS;
      else if(binding.code==-2)pressed=state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]>-0.5f;
      else if(binding.code==-3)pressed=state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER]>-0.5f;
      break;
     }
    }
    if(pressed)buttons=static_cast<std::uint16_t>(buttons&~(1U<<i));
   }
  }
  pcsxRedux_.setHostInputEnabled(true);
  pcsxRedux_.setPad(0,buttons);
 }
 if(!pcsxWindowOpen_&&!padBindingsWindowOpen_)return;
 if(running){
  std::string liveData;
  if(pcsxRedux_.readInspectorData(liveData)){
   std::map<std::string,std::string> values;std::istringstream input(liveData);std::string line;
   while(std::getline(input,line)){const auto equals=line.find('=');if(equals!=std::string::npos)values[line.substr(0,equals)]=line.substr(equals+1);}
   if(!values.empty())pcsxInspectorValues_=std::move(values);
  }
 }
 ImGui::SetNextWindowSize(ImVec2(760,520),ImGuiCond_FirstUseEver);
 if(pcsxWindowOpen_){if(!ImGui::Begin("Play",&pcsxWindowOpen_)){ImGui::End();}else{
 if(running){
  if(ImGui::Button("Pad bindings"))padBindingsWindowOpen_=true;
  ImGui::SameLine();ImGui::Checkbox("Game Inspector",&gameInspectorOpen_);ImGui::SameLine();
  ImGui::SetNextItemWidth(150.0f);
  if(ImGui::SliderFloat("Audio",&pcsxAudioVolume_,0.0f,100.0f,"%.0f%%",ImGuiSliderFlags_AlwaysClamp))sendPcsxCommand("volume="+std::to_string(pcsxAudioVolume_/100.0f));
  ImGui::SameLine();
  if(ImGui::Button(pcsxPaused_?"Resume":"Pause")){const bool resume=pcsxPaused_;pcsxPaused_=!pcsxPaused_;sendPcsxCommand(resume?"resume":"pause");}
  ImGui::SameLine();if(ImGui::Button("Reset"))sendPcsxCommand("reset");
 }else{ImGui::Checkbox("Game Inspector",&gameInspectorOpen_);ImGui::TextDisabled("Emulator is not running. Use the main Play button to launch the selected Crash 2 level.");}
 ImGui::TextWrapped("%s",pcsxStatus_.c_str());ImGui::Separator();
 const ImVec2 available=ImGui::GetContentRegionAvail();
if(!gameInspectorOpen_){
 if(pcsxFrameAvailable_&&pcsxDisplayInfo_.depth24)ImGui::TextDisabled("The current game output is 24-bit. This first display renderer currently supports 15-bit output only.");
 else if(pcsxFrameAvailable_&&pcsxTexture_&&pcsxTextureWidth_>0&&pcsxTextureHeight_>0){
  constexpr float aspect=4.0f/3.0f;const float width=std::min(available.x,available.y*aspect);const float height=width/aspect;
  if(width>0.0f&&height>0.0f){const ImVec2 size(width,height),cursor=ImGui::GetCursorPos();ImGui::SetCursorPos(ImVec2(cursor.x+std::max(0.0f,(available.x-width)*0.5f),cursor.y+std::max(0.0f,(available.y-height)*0.5f)));ImGui::Image((ImTextureID)(intptr_t)pcsxTexture_,size);}
 }else ImGui::TextDisabled("Waiting for the game display...");
}else{
 const float splitterWidth=std::min(6.0f,available.x*0.02f);
 const float minimumPaneWidth=available.x*0.42f;
 const float maximumInspectorWidth=std::max(minimumPaneWidth,available.x-minimumPaneWidth-splitterWidth);
 const float inspectorWidth=std::clamp(gameInspectorWidth_,minimumPaneWidth,maximumInspectorWidth);
 const float gameWidth=std::max(1.0f,available.x-inspectorWidth-splitterWidth);
 ImGui::BeginChild("PlayGameViewport",ImVec2(gameWidth,available.y),ImGuiChildFlags_None);
 if(pcsxFrameAvailable_&&pcsxDisplayInfo_.depth24)ImGui::TextDisabled("The current game output is 24-bit. This first display renderer currently supports 15-bit output only.");
 else if(pcsxFrameAvailable_&&pcsxTexture_&&pcsxTextureWidth_>0&&pcsxTextureHeight_>0){
  constexpr float aspect=4.0f/3.0f;const ImVec2 space=ImGui::GetContentRegionAvail();const float width=std::min(space.x,space.y*aspect);const float height=width/aspect;
  if(width>0.0f&&height>0.0f){const ImVec2 size(width,height),cursor=ImGui::GetCursorPos();ImGui::SetCursorPos(ImVec2(cursor.x+std::max(0.0f,(space.x-width)*0.5f),cursor.y+std::max(0.0f,(space.y-height)*0.5f)));ImGui::Image((ImTextureID)(intptr_t)pcsxTexture_,size);}
 }else ImGui::TextDisabled("Waiting for the game display...");
 ImGui::EndChild();

  ImGui::SameLine(0.0f,0.0f);ImGui::InvisibleButton("##GameInspectorSplitter",ImVec2(splitterWidth,available.y));
  {const ImVec2 a=ImGui::GetItemRectMin(),b=ImGui::GetItemRectMax();ImGui::GetWindowDrawList()->AddLine(ImVec2((a.x+b.x)*0.5f,a.y),ImVec2((a.x+b.x)*0.5f,b.y),ImGui::GetColorU32(ImGuiCol_Separator),1.0f);}
  if(ImGui::IsItemActive())gameInspectorWidth_=std::clamp(gameInspectorWidth_-ImGui::GetIO().MouseDelta.x,minimumPaneWidth,maximumInspectorWidth);
  if(ImGui::IsItemHovered()||ImGui::IsItemActive())ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
  ImGui::SameLine(0.0f,0.0f);ImGui::BeginChild("GameInspectorPane",ImVec2(0,available.y),ImGuiChildFlags_Borders);
  ImGui::TextUnformatted("Game Inspector");ImGui::Separator();
  static std::map<int,std::uint32_t> globalBaseline;
  static std::map<int,bool> globalChanged;
  static bool globalTracking=false;
  static bool previousInspectorRunning=false;
  const int monitoredGlobalCount=editorPreferences.palRegion?152:150;
  const ImVec4 changedGlobalColor(0.20f,0.95f,0.35f,1.0f);
  if(!running&&previousInspectorRunning){globalBaseline.clear();globalChanged.clear();globalTracking=false;}
  previousInspectorRunning=running;
  if(!running)ImGui::TextWrapped("Start a Play session to inspect live game data.");
  else if(pcsxInspectorValues_.empty())ImGui::TextWrapped("Waiting for live PCSX-Redux RAM data...");
  else{
   auto showValue=[&](const char* key,const char* label,bool fixed=false,bool hexadecimal=false){const auto it=pcsxInspectorValues_.find(key);if(it==pcsxInspectorValues_.end()){ImGui::TextDisabled("%s: —",label);return;}char* parsed=nullptr;const long long raw=std::strtoll(it->second.c_str(),&parsed,0);if(parsed==it->second.c_str()){ImGui::TextWrapped("%s: %s",label,it->second.c_str());return;}if(fixed)ImGui::TextWrapped("%s: %.2f",label,static_cast<double>(static_cast<std::int32_t>(raw))/256.0);else if(hexadecimal)ImGui::TextWrapped("%s: 0x%08llX",label,static_cast<unsigned long long>(raw));else ImGui::TextWrapped("%s: %lld",label,raw);};
   const auto tickIt=pcsxInspectorValues_.find("tick");
   if(tickIt!=pcsxInspectorValues_.end()){
    const long long ticks=std::max(0LL,std::strtoll(tickIt->second.c_str(),nullptr,0));
    const long long totalSeconds=ticks/30;
    const long long hours=totalSeconds/3600,minutes=(totalSeconds/60)%60,seconds=totalSeconds%60;
    ImGui::Text("Game time: %02lld:%02lld:%02lld",hours,minutes,seconds);
    ImGui::TextDisabled("%lld ticks",ticks);
   }else ImGui::TextDisabled("Game time: —");
   ImGui::TextDisabled("Crash 2 %s · live RAM · read-only",editorPreferences.palRegion?"PAL":"NTSC");
   ImGui::Separator();
   struct GlobalDescription { const char* name; const char* type; };
   static const std::map<int,GlobalDescription> knownGlobals={
    {0,{"LEVEL","level"}},{2,{"SHAKEY","number"}},{4,{"GAMEFLAGS","hex"}},{5,{"RESPAWNCOUNT","number"}},
    {6,{"FRUITDISPLAY","hex"}},{7,{"LIFEDISPLAY","hex"}},{9,{"PREVGAMEFLAGS","hex"}},{12,{"PAUSEMENU","hex"}},
    {13,{"LIFEICONTRANSX","number"}},{14,{"PICKUPDISPLAY","hex"}},{15,{"GAMEDIR","angle"}},{16,{"DOCTOR","hex"}},
    {17,{"GAMESTATE","hex"}},{18,{"GAMESCREEN","int"}},{19,{"SAVEDSCREEN","int"}},{20,{"CURRENTLEVEL","hex"}},
    {22,{"BONUSDEATHTIME","int"}},{24,{"LIFECOUNT","number"}},{25,{"HEALTH","number"}},{26,{"FRUITCOUNT","number"}},
    {29,{"BOXCOUNTER","int"}},{30,{"ZONEFLAGS","hex"}},{31,{"STARTLIVES","hex"}},{33,{"MONOSOUND","hex"}},
    {34,{"SFXVOL","byte percent"}},{35,{"MUSVOL","byte percent"}},{36,{"CHECKPOINTCOUNT","hex"}},
    {37,{"CAMTRANSX","hex"}},{38,{"CAMTRANSY","hex"}},{39,{"CAMTRANSZ","hex"}},{40,{"CAMROTX","angle"}},
    {41,{"CAMROTY","angle"}},{42,{"CAMROTZ","angle"}},{43,{"FRAMETIME","int"}},{46,{"SAVEDGEMPOOL1","hex"}},
    {47,{"SAVEDGEMPOOL2","hex"}},{48,{"GEMPOOL1","hex"}},{49,{"GEMPOOL2","hex"}},
    {56,{"CRYSTALPOOL1","hex"}},{57,{"CRYSTALPOOL2","hex"}},{62,{"BOXCOUNT","hex"}},
    {68,{"DEBUG","gool int"}},{69,{"CHECKPOINTID","hex"}},{70,{"PREVBOXCOUNT","hex"}},{71,{"PREVLEVEL","gool hex"}},
    {76,{"DEMOTEXTOBJ","hex"}},{79,{"GAMETICK","time"}},{96,{"TIMER","time"}},{97,{"GEMCOUNT","int"}},
    {98,{"KEYCOUNT","int"}},{99,{"SAVETYPE","int"}},{102,{"SPAWNTRANSX","hex"}},{103,{"SPAWNTRANSY","hex"}},
    {104,{"SPAWNTRANSZ","hex"}},{106,{"FADECONTROL","hex"}},{107,{"FADEAMOUNT","hex"}},
    {108,{"DEATHCOUNT","number"}},{119,{"CAMERAPROPS","hex"}},{124,{"ANALOGAMT","hex"}},
    {125,{"ANALOGDIR","hex"}},{131,{"USEDSPAWNPOINT","int"}},{132,{"BONUSSTATE","hex"}},
    {133,{"BONUSFRUITCOUNTER","hex"}},{134,{"BONUSLIFECOUNTER","hex"}},{135,{"BONUSBOXCOUNTER","int"}},
    {136,{"SCENERYCOLOR","hex"}},{141,{"SAVEDCRYSTALPOOL1","hex"}},{142,{"SAVEDCRYSTALPOOL2","hex"}},
    {145,{"SECTION","hex"}},{146,{"SECTIONDEATHCOUNT","number"}},{148,{"LEVELBOXCOUNT","int"}},
    {151,{"LANGUAGE","hex"}}
   };
   // Sample changes every frame, regardless of which Inspector subtab is selected.
   if(globalTracking&&running){
    for(int index=0;index<monitoredGlobalCount;++index){
     const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
     if(valueIt==pcsxInspectorValues_.end())continue;
     char* parsed=nullptr;const auto parsedValue=std::strtoull(valueIt->second.c_str(),&parsed,10);
     if(parsed==valueIt->second.c_str())continue;
     const auto raw=static_cast<std::uint32_t>(parsedValue);
     const auto baselineIt=globalBaseline.find(index);
     if(baselineIt==globalBaseline.end())globalBaseline.emplace(index,raw);
     else if(baselineIt->second!=raw)globalChanged[index]=true;
    }
   }
   if(ImGui::BeginTabBar("GameInspectorSections")){
    if(ImGui::BeginTabItem("Global Monitor")){
      ImGui::TextWrapped("Choose a baseline at any point. Globals that change afterward stay highlighted green.");
      if(ImGui::Button(globalTracking?"Reset baseline now":"Start tracking from current values")){
       globalBaseline.clear();globalChanged.clear();
       for(int index=0;index<monitoredGlobalCount;++index){
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
        if(valueIt==pcsxInspectorValues_.end())continue;
        char* parsed=nullptr;const auto parsedValue=std::strtoull(valueIt->second.c_str(),&parsed,10);
        if(parsed!=valueIt->second.c_str())globalBaseline[index]=static_cast<std::uint32_t>(parsedValue);
       }
       globalTracking=true;
      }
      ImGui::SameLine();ImGui::TextDisabled(globalTracking?"Tracking changes since baseline":"Not tracking — values remain white");
      std::vector<int> monitorOrder;
      for(int index=0;index<monitoredGlobalCount;++index)if(index!=29)monitorOrder.push_back(index);
      std::stable_sort(monitorOrder.begin(),monitorOrder.end(),[&](int a,int b){return globalChanged[a]&&!globalChanged[b];});
      if(ImGui::BeginTable("GlobalChangeMonitor",2,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingStretchProp)){
       ImGui::TableSetupColumn("Global");ImGui::TableSetupColumn("Current raw value");ImGui::TableHeadersRow();
       for(int index:monitorOrder){
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
        const auto meta=knownGlobals.find(index);const char* name=meta==knownGlobals.end()?"":meta->second.name;
        ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);
        if(name[0])ImGui::Text("%3d) %s",index,name);else ImGui::Text("%3d) GLOBAL_%d",index,index);
        ImGui::TableSetColumnIndex(1);
        if(valueIt==pcsxInspectorValues_.end()){ImGui::TextDisabled("—");continue;}
        char* parsed=nullptr;const auto parsedValue=std::strtoull(valueIt->second.c_str(),&parsed,10);
        if(parsed==valueIt->second.c_str()){ImGui::TextDisabled("%s",valueIt->second.c_str());continue;}
        const auto raw=static_cast<std::uint32_t>(parsedValue);
        if(globalTracking&&globalChanged[index])ImGui::TextColored(changedGlobalColor,"%08X  *",raw);else ImGui::Text("%08X",raw);
       }
       ImGui::EndTable();
      }
      ImGui::EndTabItem();
    }
     if(ImGui::BeginTabItem("Camera Monitor")){
      static constexpr std::array<std::pair<int,const char*>,7> cameraGlobals{{
       {37,"CAMTRANSX"},{38,"CAMTRANSY"},{39,"CAMTRANSZ"},
       {40,"CAMROTX"},{41,"CAMROTY"},{42,"CAMROTZ"},{119,"CAMERAPROPS"}
      }};
      static bool cameraTracking=false;
      static std::map<int,std::uint32_t> cameraBaseline;
      static std::map<int,bool> cameraChanged;
      static std::map<int,std::uint32_t> cameraEditValues;
      static std::map<int,bool> cameraHoldValues;
      static std::string cameraWriteStatus;
      ImGui::TextWrapped("Live Crash 2 camera globals. Apply writes once; Hold freezes the selected value on every emulator frame.");
      if(ImGui::Button(cameraTracking?"Reset camera baseline":"Start camera monitoring")){
       cameraBaseline.clear();cameraChanged.clear();
       for(const auto& item:cameraGlobals){
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(item.first));
        if(valueIt==pcsxInspectorValues_.end())continue;
        char* parsed=nullptr;const auto value=std::strtoull(valueIt->second.c_str(),&parsed,10);
        if(parsed!=valueIt->second.c_str())cameraBaseline[item.first]=static_cast<std::uint32_t>(value);
       }
       cameraTracking=true;
      }
      ImGui::SameLine();
      ImGui::TextDisabled(cameraTracking?"Changes highlighted since camera baseline":"Live values · baseline not set");
      static bool showHxdAddresses=false;
      ImGui::Checkbox("Show HxD process addresses",&showHxdAddresses);
      if(ImGui::BeginTable("CameraGlobalMonitor",7,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingStretchProp)){
       ImGui::TableSetupColumn("Global");ImGui::TableSetupColumn("Index",ImGuiTableColumnFlags_WidthFixed,42.0f);ImGui::TableSetupColumn(showHxdAddresses?"HxD process address":"PS1 RAM address",ImGuiTableColumnFlags_WidthFixed,150.0f);ImGui::TableSetupColumn("Current value",ImGuiTableColumnFlags_WidthFixed,105.0f);ImGui::TableSetupColumn("New value (hex)");ImGui::TableSetupColumn("",ImGuiTableColumnFlags_WidthFixed,62.0f);ImGui::TableSetupColumn("Hold",ImGuiTableColumnFlags_WidthFixed,48.0f);ImGui::TableHeadersRow();
       for(const auto& item:cameraGlobals){
        const int index=item.first;
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
        bool haveValue=false;std::uint32_t raw=0;
        if(valueIt!=pcsxInspectorValues_.end()){
         char* parsed=nullptr;const auto value=std::strtoull(valueIt->second.c_str(),&parsed,10);
         if(parsed!=valueIt->second.c_str()){raw=static_cast<std::uint32_t>(value);haveValue=true;}
        }
        if(cameraTracking&&haveValue){
         const auto baselineIt=cameraBaseline.find(index);
         if(baselineIt==cameraBaseline.end())cameraBaseline[index]=raw;
         else if(baselineIt->second!=raw)cameraChanged[index]=true;
        }
        ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted(item.second);
        ImGui::TableSetColumnIndex(1);ImGui::Text("%d",index);
        ImGui::TableSetColumnIndex(2);
        const std::uint32_t globalBaseOffset=editorPreferences.palRegion?0x0006CE08U:0x0006CB70U;
        const std::uint32_t ps1Address=globalBaseOffset+static_cast<std::uint32_t>(index)*4U;
        if(showHxdAddresses){
         const auto hostIt=pcsxInspectorValues_.find("ramHostBase");
         if(hostIt==pcsxInspectorValues_.end())ImGui::TextDisabled("Waiting for RAM pointer...");
         else{try{const auto hostBase=std::stoull(hostIt->second,nullptr,16);ImGui::Text("%llX",static_cast<unsigned long long>(hostBase+ps1Address));}catch(...){ImGui::TextDisabled("Unavailable");}}
        }else ImGui::Text("%08X",ps1Address);
        ImGui::TableSetColumnIndex(3);
        if(!haveValue)ImGui::TextDisabled("Waiting...");
        else if(cameraTracking&&cameraChanged[index])ImGui::TextColored(changedGlobalColor,"%08X  *",raw);
        else ImGui::Text("%08X",raw);
        ImGui::PushID(index);
        ImGui::TableSetColumnIndex(4);
        auto editIt=cameraEditValues.find(index);
        if(editIt==cameraEditValues.end())editIt=cameraEditValues.emplace(index,haveValue?raw:0U).first;
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputScalar("##camera-global-edit",ImGuiDataType_U32,&editIt->second,nullptr,nullptr,"%08X",ImGuiInputTextFlags_CharsHexadecimal);
        ImGui::TableSetColumnIndex(5);
        if(ImGui::SmallButton("Apply")){
         if(!running)cameraWriteStatus="Start the emulator before writing camera globals.";
         else if(!pcsxRedux_.writeInspectorGlobal(index,editIt->second))cameraWriteStatus="A previous camera write is still pending, or the write channel is unavailable.";
         else cameraWriteStatus=std::string("Queued ")+item.second+" = "+[&](){char value[16]{};std::snprintf(value,sizeof(value),"%08X",editIt->second);return std::string(value);}();
        }
        ImGui::TableSetColumnIndex(6);
        auto holdIt=cameraHoldValues.find(index);
        if(holdIt==cameraHoldValues.end())holdIt=cameraHoldValues.emplace(index,false).first;
        const bool holdChanged=ImGui::Checkbox("##camera-global-hold",&holdIt->second);
        if(holdChanged&&!running){holdIt->second=false;cameraWriteStatus="Start the emulator before enabling a camera freeze.";}
        if(running&&(holdChanged||holdIt->second)){
         if(!pcsxRedux_.setInspectorGlobalHold(index,holdIt->second,editIt->second)){
          cameraWriteStatus="Camera freeze channel is unavailable.";
          if(holdChanged)holdIt->second=false;
         }else if(holdChanged){
          cameraWriteStatus=holdIt->second?std::string("Freezing ")+item.second+".":std::string("Released ")+item.second+"."; 
         }
        }
        ImGui::PopID();
       }
       ImGui::EndTable();
      }
      if(!cameraWriteStatus.empty())ImGui::TextWrapped("%s",cameraWriteStatus.c_str());
      ImGui::Separator();
      ImGui::TextUnformatted("Recent RAM writes (captured before the MIPS store executes)");
      const auto watchCountIt=pcsxInspectorValues_.find("writewatch_count");
      const int watchCount=watchCountIt==pcsxInspectorValues_.end()?0:std::clamp(std::atoi(watchCountIt->second.c_str()),0,32);
      if(watchCount==0)ImGui::TextDisabled(running?"Waiting for writes to camera globals...":"Start the emulator to watch camera writes.");
      else if(ImGui::BeginTable("CameraWriteWatch",5,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingStretchProp)){
       ImGui::TableSetupColumn("Global");ImGui::TableSetupColumn("MIPS PC");ImGui::TableSetupColumn("Instruction");ImGui::TableSetupColumn("Old value");ImGui::TableSetupColumn("Width");ImGui::TableHeadersRow();
       for(int eventIndex=1;eventIndex<=watchCount;++eventIndex){
        const auto eventIt=pcsxInspectorValues_.find("writewatch"+std::to_string(eventIndex));if(eventIt==pcsxInspectorValues_.end())continue;
        std::stringstream event(eventIt->second);std::string fields[5];for(auto& field:fields)std::getline(event,field,',');
        int globalIndex=std::atoi(fields[0].c_str());const char* globalName="Unknown";for(const auto& item:cameraGlobals)if(item.first==globalIndex){globalName=item.second;break;}
        ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%s (%d)",globalName,globalIndex);
        for(int column=1;column<5;++column){ImGui::TableSetColumnIndex(column);ImGui::TextUnformatted(fields[column].c_str());}
       }
       ImGui::EndTable();
      }
      ImGui::TextDisabled("Writes are restricted to globals 37–42 and 119. Hold is applied by the emulator frame callback; disable it to release the global. Values are raw 32-bit words.");
      ImGui::EndTabItem();
     }
     if(ImGui::BeginTabItem("Globals")){
      static constexpr char levelCharset[]="0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_!";
      if(ImGui::CollapsingHeader("Changed Globals",ImGuiTreeNodeFlags_DefaultOpen)){
       std::vector<int> changedOrder;
       for(const auto& entry:globalChanged)if(entry.second&&entry.first!=29)changedOrder.push_back(entry.first);
       std::sort(changedOrder.begin(),changedOrder.end());
       if(changedOrder.empty())ImGui::TextDisabled(globalTracking?"No globals have changed since the baseline.":"Start tracking in the Global Monitor tab.");
       for(int index:changedOrder){
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
        if(valueIt==pcsxInspectorValues_.end())continue;
        char* parsed=nullptr;const auto parsedValue=std::strtoull(valueIt->second.c_str(),&parsed,10);
        if(parsed==valueIt->second.c_str())continue;
        const auto raw=static_cast<std::uint32_t>(parsedValue);
        const auto meta=knownGlobals.find(index);const char* name=meta==knownGlobals.end()?"":meta->second.name;
        if(name[0])ImGui::TextColored(changedGlobalColor,"%3d) %s: %08X",index,name,raw);
        else ImGui::TextColored(changedGlobalColor,"%3d) GLOBAL_%d: %08X",index,index,raw);
       }
      }
      // Provisional semantic groups: names suggest intent, but behavior still needs runtime verification.
      static const char* globalCategoryNames[]={"Player & Survival","Collectibles & Progression","Level & World","Checkpoints & Saves","Camera & Movement","Audio & Presentation","Timing & Game State","Bonus Stages","Unknown / Debug"};
      static const std::map<int,int> globalCategories={
       {2,0},{5,0},{24,0},{25,0},{31,0},{108,0},{146,0},
       {26,1},{46,1},{47,1},{48,1},{49,1},{56,1},{57,1},{62,1},{70,1},{97,1},{98,1},
       {0,2},{20,2},{30,2},{71,2},{131,2},{145,2},{148,2},
       {36,3},{69,3},{99,3},{141,3},{142,3},
       {15,4},{37,4},{38,4},{39,4},{40,4},{41,4},{42,4},{102,4},{103,4},{104,4},{119,4},{124,4},{125,4},
       {6,5},{7,5},{13,5},{14,5},{33,5},{34,5},{35,5},{106,5},{107,5},{136,5},{151,5},
       {12,6},{17,6},{18,6},{19,6},{43,6},{79,6},{96,6},
       {22,7},{132,7},{133,7},{134,7},{135,7}
      };
      const int globalCount=editorPreferences.palRegion?152:150;
      for(int category=0;category<9;++category){
       if(!ImGui::CollapsingHeader(globalCategoryNames[category],ImGuiTreeNodeFlags_DefaultOpen))continue;
       std::vector<int> categoryOrder;
       for(int index=0;index<globalCount;++index){
        if(index==29)continue;
        const auto categoryIt=globalCategories.find(index);
        const int assignedCategory=categoryIt==globalCategories.end()?8:categoryIt->second;
        if(assignedCategory==category)categoryOrder.push_back(index);
       }
       std::stable_sort(categoryOrder.begin(),categoryOrder.end(),[&](int a,int b){return globalChanged[a]&&!globalChanged[b];});
       for(int index:categoryOrder){
        const auto valueIt=pcsxInspectorValues_.find("global"+std::to_string(index));
        if(valueIt==pcsxInspectorValues_.end()){ImGui::TextDisabled("%3d) —",index);continue;}
        char* parsed=nullptr;
        const auto rawUnsigned=std::strtoull(valueIt->second.c_str(),&parsed,10);
        if(parsed==valueIt->second.c_str()){ImGui::TextDisabled("%3d) GLOBAL_%d: %s",index,index,valueIt->second.c_str());continue;}
        const auto raw=static_cast<std::uint32_t>(rawUnsigned);
        const auto signedRaw=static_cast<std::int32_t>(raw);
        const auto meta=knownGlobals.find(index);
        if(meta==knownGlobals.end()){ImGui::Text("%3d) GLOBAL_%d: %X",index,index,raw);continue;}
        const char* name=meta->second.name;
        const char* type=meta->second.type;
        // Preserve verified Crash 2 runtime conversions that differ from HDBG metadata.
        if(index==62||index==148)type="number"; // BOXCOUNT and LEVELBOXCOUNT are 8.8 counts.
        const bool changed=globalChanged[index];
        if(changed)ImGui::PushStyleColor(ImGuiCol_Text,changedGlobalColor);
        if(std::strcmp(type,"number")==0)ImGui::Text("%3d) %s: %g",index,name,static_cast<double>(signedRaw)/256.0);
        else if(std::strcmp(type,"gool int")==0)ImGui::Text("%3d) %s: %d",index,name,signedRaw>>8);
        else if(std::strcmp(type,"gool hex")==0)ImGui::Text("%3d) %s: %X",index,name,raw>>8);
        else if(std::strcmp(type,"hex")==0)ImGui::Text("%3d) %s: %08X",index,name,raw);
        else if(std::strcmp(type,"byte percent")==0)ImGui::Text("%3d) %s: %d%%",index,name,(static_cast<long long>(signedRaw)*100)/255);
        else if(std::strcmp(type,"angle")==0)ImGui::Text("%3d) %s: %gdeg",index,name,static_cast<double>(signedRaw)/4096.0*360.0);
        else if(std::strcmp(type,"time")==0)ImGui::Text("%3d) %s: %u (%.2f sec)",index,name,raw,static_cast<double>(raw)/30.0);
        else if(std::strcmp(type,"level")==0){const unsigned level=raw>>8;ImGui::Text("%3d) %s: level%c (%02X)",index,name,level<64?levelCharset[level]:'?',level);}
        else ImGui::Text("%3d) %s: %d",index,name,signedRaw);
        if(changed)ImGui::PopStyleColor();
       }
      }
      ImGui::EndTabItem();
     }
    if(ImGui::BeginTabItem("Player")){
     showValue("player","Player object pointer",false,true);
     showValue("player_eid","Player EID");
     showValue("player_state","Player state");
     showValue("player_x","Position X",true);
     showValue("player_y","Position Y",true);
     showValue("player_z","Position Z",true);
     ImGui::EndTabItem();
    }
    if(ImGui::BeginTabItem("Game Objects")){
     ImGui::TextWrapped("Game Objects (%s)",pcsxInspectorValues_.count("object_count")?pcsxInspectorValues_["object_count"].c_str():"—");
     if(pcsxInspectorValues_.count("object_count")){
      const int objectCount=std::clamp(std::atoi(pcsxInspectorValues_["object_count"].c_str()),0,97);
      for(int oi=0;oi<objectCount;++oi){
       const auto objectIt=pcsxInspectorValues_.find("object"+std::to_string(oi));if(objectIt==pcsxInspectorValues_.end())continue;
       std::stringstream objectRow(objectIt->second);std::string fields[5];for(auto& field:fields)std::getline(objectRow,field,',');
       ImGui::TextWrapped("%sObj %s | %s-%s | state %s%s",fields[4]=="1"?"PLAYER · ":"",fields[0].c_str(),fields[1].c_str(),fields[2].c_str(),fields[3].c_str(),fields[4]=="1"?" -- PLAYER":"");
      }
     }
     ImGui::EndTabItem();
    }
    if(ImGui::BeginTabItem("Loaded Chunks")){
     const auto countIt=pcsxInspectorValues_.find("chunk_count");
     ImGui::TextWrapped("Loaded chunk slots (%s)",countIt==pcsxInspectorValues_.end()?"—":countIt->second.c_str());
     if(countIt!=pcsxInspectorValues_.end()){
      const int count=std::clamp(std::atoi(countIt->second.c_str()),0,64);
      if(ImGui::BeginTable("LoadedChunkSlots",8,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingStretchProp)){
       ImGui::TableSetupColumn("Slot");ImGui::TableSetupColumn("Page");ImGui::TableSetupColumn("State");ImGui::TableSetupColumn("RW");ImGui::TableSetupColumn("Req");ImGui::TableSetupColumn("CID");ImGui::TableSetupColumn("Type");ImGui::TableSetupColumn("Loaded EID");ImGui::TableHeadersRow();
       for(int index=0;index<count;++index){
        const auto it=pcsxInspectorValues_.find("chunk"+std::to_string(index));if(it==pcsxInspectorValues_.end())continue;
        std::stringstream row(it->second);std::string f[7];for(auto& field:f)std::getline(row,field,',');
        ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%02d",index);
        for(int col=1;col<8;++col){ImGui::TableSetColumnIndex(col);ImGui::TextWrapped("%s",f[col-1].c_str());}
       }
       ImGui::EndTable();
      }
     }
     ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
   }
  }
  ImGui::EndChild();
 }
 ImGui::End();}}
 if(padBindingsWindowOpen_){
  ImGui::SetNextWindowSize(ImVec2(480,520),ImGuiCond_FirstUseEver);
  if(ImGui::Begin("Pad bindings",&padBindingsWindowOpen_)){
   ImGui::TextUnformatted("PlayStation controller — Port 1");
   ImGui::TextDisabled("Each control has one binding. You can mix keyboard and controller inputs.");
   if(ImGui::Button("Auto mapping"))ImGui::OpenPopup("Choose input device");
   if(ImGui::BeginPopupModal("Choose input device",nullptr,ImGuiWindowFlags_AlwaysAutoResize)){
    ImGui::TextUnformatted("Choose a device for the default preset:");
    constexpr int keyboardPreset[16]={ImGuiKey_Backspace,ImGuiKey_LeftShift,ImGuiKey_RightShift,ImGuiKey_Enter,ImGuiKey_UpArrow,ImGuiKey_RightArrow,ImGuiKey_DownArrow,ImGuiKey_LeftArrow,ImGuiKey_Q,ImGuiKey_E,ImGuiKey_A,ImGuiKey_D,ImGuiKey_W,ImGuiKey_S,ImGuiKey_X,ImGuiKey_Z};
    if(ImGui::Button("Keyboard")){
     for(std::size_t i=0;i<editorPreferences.padBindings.size();++i)editorPreferences.padBindings[i]={1,keyboardPreset[i],{}};
     ImGui::CloseCurrentPopup();
    }
    for(int joystick=GLFW_JOYSTICK_1;joystick<=GLFW_JOYSTICK_LAST;++joystick){
     if(!glfwJoystickIsGamepad(joystick))continue;
     const char* name=glfwGetGamepadName(joystick);
     const char* guid=glfwGetJoystickGUID(joystick);
     std::string label="Controller: ";label+=name?name:"Gamepad";label+="##";label+=(guid?std::string(guid):std::to_string(joystick));
     if(ImGui::Button(label.c_str())){
      constexpr int gamepadPreset[16]={GLFW_GAMEPAD_BUTTON_BACK,GLFW_GAMEPAD_BUTTON_LEFT_THUMB,GLFW_GAMEPAD_BUTTON_RIGHT_THUMB,GLFW_GAMEPAD_BUTTON_START,GLFW_GAMEPAD_BUTTON_DPAD_UP,GLFW_GAMEPAD_BUTTON_DPAD_RIGHT,GLFW_GAMEPAD_BUTTON_DPAD_DOWN,GLFW_GAMEPAD_BUTTON_DPAD_LEFT,-2,-3,GLFW_GAMEPAD_BUTTON_LEFT_BUMPER,GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER,GLFW_GAMEPAD_BUTTON_Y,GLFW_GAMEPAD_BUTTON_B,GLFW_GAMEPAD_BUTTON_A,GLFW_GAMEPAD_BUTTON_X};
      for(std::size_t i=0;i<editorPreferences.padBindings.size();++i)editorPreferences.padBindings[i]={2,gamepadPreset[i],guid?guid:""};
      ImGui::CloseCurrentPopup();
     }
    }
    if(ImGui::Button("Cancel"))ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
   }
   ImGui::Separator();
   static const char* names[]={"Select","L3","R3","Start","Up","Right","Down","Left","L2","R2","L1","R1","Triangle","Circle","Cross","Square"};
   for(int i=0;i<16;++i){
    ImGui::PushID(i);
    ImGui::Text("%s",names[i]);ImGui::SameLine(120.0f);
    const auto& binding=editorPreferences.padBindings[static_cast<std::size_t>(i)];
    char label[96]{};
    if(binding.device==1){
     const char* keyName=binding.code>ImGuiKey_None&&binding.code<ImGuiKey_COUNT?ImGui::GetKeyName(static_cast<ImGuiKey>(binding.code)):"Unbound";
     std::snprintf(label,sizeof(label),"Keyboard: %s",keyName?keyName:"Key");
    }else if(binding.device==2){
     if(binding.code==-2)std::snprintf(label,sizeof(label),"Controller: L Trigger");
     else if(binding.code==-3)std::snprintf(label,sizeof(label),"Controller: R Trigger");
     else std::snprintf(label,sizeof(label),"Controller: Button %d",binding.code);
    }else std::snprintf(label,sizeof(label),"Unbound");
    if(ImGui::Button(label))padCaptureIndex_=i;
    ImGui::SameLine();
    if(ImGui::SmallButton("Clear"))editorPreferences.padBindings[static_cast<std::size_t>(i)]={};
    ImGui::PopID();
   }
   if(padCaptureIndex_>=0){
    ImGui::Separator();
    ImGui::TextColored(ImVec4(1.0f,0.8f,0.2f,1.0f),"Press any keyboard key or controller button. Escape cancels.");
    if(ImGui::IsKeyPressed(ImGuiKey_Escape)){padCaptureIndex_=-1;}
    else{
     bool captured=false;
     for(int key=ImGuiKey_NamedKey_BEGIN;key<ImGuiKey_NamedKey_END;++key){
      if(key!=ImGuiKey_Escape&&ImGui::IsKeyPressed(static_cast<ImGuiKey>(key))){
       editorPreferences.padBindings[static_cast<std::size_t>(padCaptureIndex_)]={1,key,{}};
       padCaptureIndex_=-1;captured=true;break;
      }
     }
     if(!captured){
      for(int joystick=GLFW_JOYSTICK_1;joystick<=GLFW_JOYSTICK_LAST&&padCaptureIndex_>=0;++joystick){
       if(!glfwJoystickIsGamepad(joystick))continue;
       GLFWgamepadstate state{};
       if(!glfwGetGamepadState(joystick,&state))continue;
       const char* guid=glfwGetJoystickGUID(joystick);
       for(int button=0;button<=GLFW_GAMEPAD_BUTTON_LAST;++button){
        if(state.buttons[button]==GLFW_PRESS){
         editorPreferences.padBindings[static_cast<std::size_t>(padCaptureIndex_)]={2,button,guid?guid:""};
         padCaptureIndex_=-1;captured=true;break;
        }
       }
       if(!captured&&state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]>0.5f){
        editorPreferences.padBindings[static_cast<std::size_t>(padCaptureIndex_)]={2,-2,guid?guid:""};padCaptureIndex_=-1;captured=true;
       }
       if(!captured&&state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER]>0.5f){
        editorPreferences.padBindings[static_cast<std::size_t>(padCaptureIndex_)]={2,-3,guid?guid:""};padCaptureIndex_=-1;captured=true;
       }
       break;
      }
     }
    }
   }
   if(ImGui::Button("Close")){padBindingsWindowOpen_=false;padCaptureIndex_=-1;}
  }
  ImGui::End();
 }
}
void EditorUI::drawConvertModelAnimationWindow(){
 if(!convertModelAnimationWindow_)return;
 if(!nsfValid_||gameVersion_!=GameVersion::Crash2){convertModelAnimationWindow_=false;return;}
 struct ModelChoice{int chunk=-1,entry=-1;std::uint32_t eid=0;};
 std::vector<ModelChoice>models;
 for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
  const auto&chunk=nsf_.chunks()[ci];if(chunk.type!=0||!chunk.entryTableValid)continue;
  for(std::size_t ei=0;ei<chunk.entries.size();++ei){
   const auto&entry=chunk.entries[ei];
   if(entry.valid&&entry.type==2U&&entry.model.decoded&&entry.model.compressed)
    models.push_back({static_cast<int>(ci),static_cast<int>(ei),entry.eid});
  }
 }
 auto selectedModel=[&]()->const ModelChoice*{
  for(const auto&choice:models)if(choice.chunk==convertModelChunk_&&choice.entry==convertModelEntry_)return &choice;
  return nullptr;
 };
 if(!selectedModel()&&!models.empty()){convertModelChunk_=models.front().chunk;convertModelEntry_=models.front().entry;}
 ImGui::SetNextWindowSize(ImVec2(620,480),ImGuiCond_FirstUseEver);
 if(!ImGui::Begin("Convert Model/Animation",&convertModelAnimationWindow_)){
  ImGui::End();return;
 }
 ImGui::TextWrapped("Choose a Complex Model to inspect every decoded Animation frame that references it. Conversion will replace the existing Model and linked Animation resources while preserving their EIDs.");
 if(models.empty()){
  ImGui::Spacing();ImGui::TextDisabled("No decoded Complex Models are available in this Crash 2 archive.");
 }else{
  const ModelChoice*current=selectedModel();
  std::string preview=current?Crash::eidToEName(current->eid)+"  (chunk "+std::to_string(current->chunk)+", entry "+std::to_string(current->entry)+")":"Select a Model";
  if(ImGui::BeginCombo("Complex Model",preview.c_str())){
   for(const auto&choice:models){
    const std::string label=Crash::eidToEName(choice.eid)+"  (chunk "+std::to_string(choice.chunk)+", entry "+std::to_string(choice.entry)+")";
    const bool isSelected=choice.chunk==convertModelChunk_&&choice.entry==convertModelEntry_;
    if(ImGui::Selectable(label.c_str(),isSelected)){convertModelChunk_=choice.chunk;convertModelEntry_=choice.entry;}
    if(isSelected)ImGui::SetItemDefaultFocus();
   }
   ImGui::EndCombo();
  }
  current=selectedModel();
  if(current){
   const auto&modelEntry=nsf_.chunks()[static_cast<std::size_t>(current->chunk)].entries[static_cast<std::size_t>(current->entry)];
   ImGui::Separator();
   ImGui::Text("Model: %s",Crash::eidToEName(current->eid).c_str());
   ImGui::Text("Vertices: %u  |  Compressed positions: %zu  |  Special vertices: %u",
    modelEntry.model.vertexCount,modelEntry.model.positions.size(),modelEntry.model.specialVertexCount);
   ImGui::Separator();
   ImGui::Text("Linked Animations");
   ImGui::BeginChild("##ConvertModelAnimationReferences",ImVec2(0,220),ImGuiChildFlags_Borders);
   std::size_t linkedEntries=0,linkedFrames=0;
   for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
    const auto&chunk=nsf_.chunks()[ci];if(chunk.type!=0||!chunk.entryTableValid)continue;
    for(std::size_t ei=0;ei<chunk.entries.size();++ei){
     const auto&entry=chunk.entries[ei];
     if(!entry.valid||entry.type!=1U)continue;
     std::size_t matchingFrames=0;
     if(entry.animation.decoded){
      for(const auto&frame:entry.animation.frames)if(frame.modelEid==current->eid)++matchingFrames;
     }
     if(matchingFrames==0)continue;
     ++linkedEntries;linkedFrames+=matchingFrames;
     ImGui::BulletText("%s  (chunk %zu, entry %zu) — %zu / %zu frames",
      Crash::eidToEName(entry.eid).c_str(),ci,ei,matchingFrames,entry.animation.frames.size());
    }
   }
   if(linkedEntries==0)ImGui::TextDisabled("No decoded Animation entries currently reference this Model.");
   ImGui::EndChild();
   ImGui::Text("Found %zu Animation entries and %zu linked frames.",linkedEntries,linkedFrames);
  }
 }
 ImGui::Separator();
 static std::string conversionStatus;
 const ModelChoice*convertTarget=selectedModel();
 ImGui::BeginDisabled(convertTarget==nullptr);
 if(ImGui::Button("Convert Model and All Linked Animations")){
  if(convertTarget){
   const std::uint32_t targetEid=convertTarget->eid;
   if(nsf_.convertComplexModelToNormal(targetEid,conversionStatus))
    conversionStatus="Conversion succeeded for "+Crash::eidToEName(targetEid)+". Use the normal Save button to write the converted archive.";
  }
 }
 ImGui::EndDisabled();
 if(!conversionStatus.empty())ImGui::TextWrapped("%s",conversionStatus.c_str());
 if(ImGui::Button("Close"))convertModelAnimationWindow_=false;
 ImGui::End();
}
void EditorUI::drawToolbar(){const auto&style=ImGui::GetStyle();const float toolbarHeight=ImGui::GetFrameHeight()+style.WindowPadding.y*2.0f+2.0f;ImGui::BeginChild("Toolbar",ImVec2(0,toolbarHeight),ImGuiChildFlags_Borders,ImGuiWindowFlags_NoScrollbar);if(ImGui::Button("Open NSF")){openDialog_=true;centerOpenDialog_=true;}ImGui::SameLine();ImGui::BeginDisabled(!nsfValid_||!nsdValid_);if(ImGui::Button("Save"))saveFiles();ImGui::EndDisabled();ImGui::SameLine();ImGui::SameLine();ImGui::BeginDisabled(!nsfValid_);if(ImGui::Button("Search"))searchWindow_=true;ImGui::EndDisabled();ImGui::SameLine();const bool playRunning=pcsxRedux_.isRunning();if(!playRunning&&pcsxSessionActive_){for(const auto&line:pcsxRedux_.takeOutputLines())Diagnostics::log(DiagnosticLevel::Info,"[PCSX-Redux] "+line);pcsxSessionActive_=false;cleanupPlayEnvironment();pcsxStatus_="PCSX-Redux closed; temporary disc files deleted.";}if(ImGui::Button(playRunning?"Stop":"Play")){if(playRunning){stopPlaySession();pcsxStatus_="PCSX-Redux stopped; temporary disc files deleted.";}else{pcsxWindowOpen_=true;pcsxPlayRequested_=true;}}ImGui::SameLine();ImGui::TextDisabled("| Game: %s",nsfValid_?versionName(gameVersion_):"None");ImGui::SameLine();ImGui::SetNextItemWidth(82.0f);int regionChoice=editorPreferences.palRegion?1:0;const char*regionNames[]={"NTSC","PAL"};if(ImGui::Combo("##NSFRegion",&regionChoice,regionNames,2)){editorPreferences.palRegion=regionChoice==1;animationFrameTimer_=0.0f;}ImGui::EndChild();}
void EditorUI::drawHierarchy(){ImGui::Begin("Resource Hierarchy");
 auto resourceDefaultFilename=[&](int kind,int chunkIndex,int entryIndex,int itemIndex){
  std::string name=kind==0?"chunk_"+std::to_string(chunkIndex):kind==1?"entry_"+std::to_string(chunkIndex)+"_"+std::to_string(entryIndex):"item_"+std::to_string(chunkIndex)+"_"+std::to_string(entryIndex)+"_"+std::to_string(itemIndex);
  if(kind!=0&&chunkIndex>=0&&static_cast<std::size_t>(chunkIndex)<nsf_.chunks().size()){
   const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(chunkIndex)];
   if(entryIndex>=0&&static_cast<std::size_t>(entryIndex)<chunk.entries.size()){
    const auto eid=chunk.entries[static_cast<std::size_t>(entryIndex)].eid;
    name+="_"+(Crash::isValidEid(eid)?Crash::eidToEName(eid):std::string("UnknownEID"));
   }
  }
  return name+".bin";
 };
 auto drawResourceContext=[&](int kind,int chunkIndex,int entryIndex,int itemIndex,const char* title){
  if(ImGui::IsItemClicked(ImGuiMouseButton_Right)){
   selectedChunk_=chunkIndex;selectedEntry_=entryIndex;selectedItem_=itemIndex;selectedEntity_=-1;selectedSpawn_=-1;
   if(kind==0){selectedEntry_=-1;selectedItem_=-1;}
   if(kind==1)selectedItem_=-1;
   resourceTargetKind_=kind;resourceTargetChunk_=chunkIndex;resourceTargetEntry_=entryIndex;resourceTargetItem_=itemIndex;
  }
  char popupId[96];std::snprintf(popupId,sizeof(popupId),"HierarchyResourceContext_%d_%d_%d_%d",kind,chunkIndex,entryIndex,itemIndex);
  if(ImGui::BeginPopupContextItem(popupId)){
   ImGui::TextUnformatted(title);ImGui::Separator();
   if(ImGui::MenuItem("Export raw bytes...")){
    resourceAction_=1;resourceTargetKind_=kind;resourceTargetChunk_=chunkIndex;resourceTargetEntry_=entryIndex;resourceTargetItem_=itemIndex;
    const std::string name=resourceDefaultFilename(kind,chunkIndex,entryIndex,itemIndex);
    std::snprintf(resourceActionPath_,sizeof(resourceActionPath_),"%s",name.c_str());
   }
   if(ImGui::MenuItem("Import / replace raw bytes...")){
    resourceAction_=2;resourceTargetKind_=kind;resourceTargetChunk_=chunkIndex;resourceTargetEntry_=entryIndex;resourceTargetItem_=itemIndex;
    const std::string name=kind==0?"chunk_"+std::to_string(chunkIndex)+".bin":kind==1?"entry_"+std::to_string(chunkIndex)+"_"+std::to_string(entryIndex)+".bin":"item_"+std::to_string(chunkIndex)+"_"+std::to_string(entryIndex)+"_"+std::to_string(itemIndex)+".bin";
    std::snprintf(resourceActionPath_,sizeof(resourceActionPath_),"%s",name.c_str());
   }
   ImGui::EndPopup();
  }
 };
 auto drawEntryItems=[&](const Crash::NsfEntry& entry,int chunkIndex,int entryIndex){
  static const char* goolNames[]={"GOOL Header","GOOL Instructions","GOOL Data Pool","GOOL State Map","GOOL State Descriptors","GOOL Frame Group"};
  for(std::size_t itemIndex=0;itemIndex<entry.items.size();++itemIndex){
   char itemLabel[128];const char* itemName=entry.type==11&&itemIndex<6?goolNames[itemIndex]:"Item";
   std::snprintf(itemLabel,sizeof(itemLabel),"%s %zu | %zu bytes",itemName,itemIndex,entry.items[itemIndex].size);
   ImGui::PushID(static_cast<int>(itemIndex));
   const bool itemSelected=selectedChunk_==chunkIndex&&selectedEntry_==entryIndex&&selectedItem_==static_cast<int>(itemIndex);
   if(hierarchyIconRow(itemLabel,itemSelected,"Arrow")){selectedChunk_=chunkIndex;selectedEntry_=entryIndex;selectedItem_=static_cast<int>(itemIndex);selectedEntity_=-1;selectedSpawn_=-1;}
   drawResourceContext(2,chunkIndex,entryIndex,static_cast<int>(itemIndex),"Entry Item");
   ImGui::PopID();
  }
 };

if(ImGui::Button("Open NSF...")){openDialog_=true;centerOpenDialog_=true;}ImGui::Separator();ImGui::BeginChild("HierarchyScrollRegion",ImVec2(0,0),false,ImGuiWindowFlags_HorizontalScrollbar);if(nsfValid_){char nsdLabel[96];std::snprintf(nsdLabel,sizeof(nsdLabel),"NSD - Level ID : %02X",static_cast<unsigned>(nsd_.id)&0xFFU);if(nsdValid_){if(ImGui::Selectable(nsdLabel,selectedChunk_==-2,ImGuiSelectableFlags_SpanAvailWidth)){selectedChunk_=-2;selectedSpawn_=-1;selectedEntry_=-1;selectedEntity_=-1;spawnPointsEditor_=true;}}else ImGui::TextDisabled("NSD - Level Details (unavailable)");if(openSelectedHierarchy_)ImGui::SetNextItemOpen(true,ImGuiCond_Always);if(ImGui::TreeNode("NSF - Resources##nsf")){if(ImGui::IsItemClicked()){selectedChunk_=-1;selectedEntry_=-1;selectedEntity_=-1;selectedSpawn_=-1;}for(std::size_t i=0;i<nsf_.chunks().size();++i){const auto&c=nsf_.chunks()[i];char label[192];if(c.type==1){const auto textureEid=static_cast<std::uint32_t>(c.chunkId);const auto textureName=Crash::eidToEName(textureEid);std::snprintf(label,sizeof(label),"Chunk %03zu | EID %s | %s",i,textureName.c_str(),chunkTypeName(c.type));}else{std::snprintf(label,sizeof(label),"Chunk %03zu | %s",i,chunkTypeName(c.type));}if(openSelectedHierarchy_&&selectedChunk_==static_cast<int>(i))ImGui::SetNextItemOpen(true,ImGuiCond_Always);bool opened=treeNodeWithIcon(label,ImGuiTreeNodeFlags_SpanAvailWidth,chunkIconName(c.type));if(ImGui::IsItemClicked()){selectedChunk_=static_cast<int>(i);selectedEntry_=-1;selectedItem_=-1;selectedSpawn_=-1;}drawResourceContext(0,static_cast<int>(i),-1,-1,"Chunk");if(opened){if(c.type==0){if(!c.entryTableValid)ImGui::TextDisabled("%s",c.entryTableError.empty()?"Entry table unavailable":c.entryTableError.c_str());else for(std::size_t j=0;j<c.entries.size();++j){const auto&e=c.entries[j];char entryLabel[192];if(e.valid&&e.type==1&&e.animation.decoded)std::snprintf(entryLabel,sizeof(entryLabel),"Animation | %s | Frames : %zu",Crash::eidToEName(e.eid).c_str(),e.animation.frames.size());else if(e.valid&&e.type==11)std::snprintf(entryLabel,sizeof(entryLabel),"Entry %03zu | GOOL | %s",j,Crash::eidToEName(e.eid).c_str());else if(e.valid)std::snprintf(entryLabel,sizeof(entryLabel),"Entry %03zu | %s | Type %u | Items %u",j,Crash::eidToEName(e.eid).c_str(),e.type,e.itemCount);else std::snprintf(entryLabel,sizeof(entryLabel),"Entry %03zu | Invalid",j);if(openSelectedHierarchy_&&selectedChunk_==static_cast<int>(i)&&selectedEntry_==static_cast<int>(j))ImGui::SetNextItemOpen(true,ImGuiCond_Always);bool entryOpen=treeNodeWithIcon(entryLabel,ImGuiTreeNodeFlags_SpanAvailWidth,entryIconName(e.type));if(openSelectedHierarchy_&&selectedChunk_==static_cast<int>(i)&&selectedEntry_==static_cast<int>(j))ImGui::SetScrollHereY(0.5f);if(ImGui::IsItemClicked()){selectedChunk_=static_cast<int>(i);selectedEntry_=static_cast<int>(j);selectedItem_=-1;selectedEntity_=-1;selectedSpawn_=-1;if(e.valid&&((e.type==7&&e.zone.decoded)||(e.type==3&&e.scenery.decoded))){viewerChunk_=static_cast<int>(i);viewerEntry_=static_cast<int>(j);}}drawResourceContext(1,static_cast<int>(i),static_cast<int>(j),-1,e.type==11?"GOOL Entry":"Entry");if(entryOpen){if(e.type==1&&e.animation.decoded){for(std::size_t frameIndex=0;frameIndex<e.animation.frames.size();++frameIndex){char frameLabel[48];std::snprintf(frameLabel,sizeof(frameLabel),"Frame : %zu",frameIndex+1U);ImGui::PushID(static_cast<int>(frameIndex));const bool frameSelected=selectedChunk_==static_cast<int>(i)&&selectedEntry_==static_cast<int>(j)&&selectedItem_==static_cast<int>(frameIndex);if(hierarchyIconRow(frameLabel,frameSelected,"Arrow")){selectedChunk_=static_cast<int>(i);selectedEntry_=static_cast<int>(j);selectedItem_=static_cast<int>(frameIndex);selectedEntity_=-1;selectedSpawn_=-1;animationViewerChunk_=static_cast<int>(i);animationViewerEntry_=static_cast<int>(j);animationFrame_=static_cast<int>(frameIndex);animationPlaybackFrame_=static_cast<double>(frameIndex);animationFrameTimer_=0.0f;animationPlaying_=false;animationHalfSpeed_=false;animationFrameEditorOpen_=true;animationFrameEditorFocus_=true;}drawResourceContext(2,static_cast<int>(i),static_cast<int>(j),static_cast<int>(frameIndex),"Animation Frame");ImGui::PopID();}}else if(e.type==11){if(e.gool.decoded)ImGui::BulletText("GOOL | %zu instructions | %zu data words",e.gool.instructions.size(),e.gool.dataPool.size());else ImGui::TextDisabled("GOOL not decoded: %s",e.gool.error.c_str());drawEntryItems(e,static_cast<int>(i),static_cast<int>(j));}else if(e.type==7){if(e.zone.decoded){ImGui::BulletText("Zone Header | %d entities | %d cameras",e.zone.entityCount,e.zone.cameraCount);ImGui::BulletText("Layout | %d x %d x %d",e.zone.width,e.zone.height,e.zone.depth);for(std::size_t k=0;k<e.zone.entities.size();++k){const auto&ent=e.zone.entities[k];char entLabel[128];if(ent.hasCameraIndex&&ent.hasCameraSubIndex)std::snprintf(entLabel,sizeof(entLabel),"Camera [%d]-%d",ent.cameraIndex,ent.cameraSubIndex);else if(!ent.name.empty()&&ent.hasId)std::snprintf(entLabel,sizeof(entLabel),"%s [ID %d]",ent.name.c_str(),ent.id);else if(ent.hasId)std::snprintf(entLabel,sizeof(entLabel),"Entity [ID %d]",ent.id);else std::snprintf(entLabel,sizeof(entLabel),"Entity %03zu",k);{ImGui::PushID(static_cast<int>(k));const bool entitySelected=selectedChunk_==static_cast<int>(i)&&selectedEntry_==static_cast<int>(j)&&selectedEntity_==static_cast<int>(k);if(hierarchyIconRow(entLabel,entitySelected,"Arrow")){selectedChunk_=static_cast<int>(i);selectedEntry_=static_cast<int>(j);selectedEntity_=static_cast<int>(k);selectedSpawn_=-1;}ImGui::PopID();}}}else ImGui::TextDisabled("Zone not decoded: %s",e.zone.error.c_str());}else{for(std::size_t k=0;k<e.items.size();++k){char itemLabel[96];std::snprintf(itemLabel,sizeof(itemLabel),"Item %zu | %zu bytes",k,e.items[k].size);ImGui::PushID(static_cast<int>(k));const bool itemSelected=selectedChunk_==static_cast<int>(i)&&selectedEntry_==static_cast<int>(j)&&selectedItem_==static_cast<int>(k);if(hierarchyIconRow(itemLabel,itemSelected,"Arrow")){selectedChunk_=static_cast<int>(i);selectedEntry_=static_cast<int>(j);selectedItem_=static_cast<int>(k);selectedEntity_=-1;selectedSpawn_=-1;}drawResourceContext(2,static_cast<int>(i),static_cast<int>(j),static_cast<int>(k),"Entry Item");ImGui::PopID();}}ImGui::TreePop();}}}ImGui::TreePop();}}ImGui::TreePop();}}else if(!workspace_.isOpen())ImGui::TextDisabled("No NSF archive loaded.");else for(const auto&n:workspace_.resources())drawNode(n);openSelectedHierarchy_=false;ImGui::EndChild();ImGui::End();}
void EditorUI::drawResourceActionDialog(){
 if(resourceAction_==0)return;
 const bool importing=resourceAction_==2;
 const char* title=importing?"Import / Replace Resource":"Export Resource";
 const ImGuiWindowFlags flags=ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings;
 ImGui::OpenPopup(title);
 if(ImGui::BeginPopupModal(title,nullptr,flags)){
  ImGui::TextWrapped(importing?"The replacement must have exactly the same byte length as the selected resource.":"Exports the selected resource's original bytes without decoding or rebuilding it.");
  ImGui::SetNextItemWidth(420.0f);ImGui::InputText("File path",resourceActionPath_,sizeof(resourceActionPath_));
  ImGui::SameLine();
  if(ImGui::Button("Browse...")){
#ifdef _WIN32
   char selected[MAX_PATH]{};OPENFILENAMEA ofn{};ofn.lStructSize=sizeof(ofn);ofn.lpstrFile=selected;ofn.nMaxFile=MAX_PATH;
   ofn.lpstrFilter="Binary files (*.bin)\0*.bin\0All files (*.*)\0*.*\0";ofn.Flags=OFN_PATHMUSTEXIST|OFN_EXPLORER|(importing?OFN_FILEMUSTEXIST:0);
   const BOOL ok=importing?GetOpenFileNameA(&ofn):GetSaveFileNameA(&ofn);
   if(ok)std::snprintf(resourceActionPath_,sizeof(resourceActionPath_),"%s",selected);
#else
   status_="Enter the file path manually; native file browsing is not yet available on this platform.";
#endif
  }
  if(ImGui::Button(importing?"Replace":"Export")){
   const auto&chunks=nsf_.chunks();
   if(resourceTargetChunk_<0||static_cast<std::size_t>(resourceTargetChunk_)>=chunks.size()){status_="Resource export/import failed: chunk selection is no longer valid.";resourceAction_=0;}
   else{
    const auto&chunk=chunks[static_cast<std::size_t>(resourceTargetChunk_)];
    std::size_t offset=0,size=0;bool valid=true;
    if(resourceTargetKind_==0){size=chunk.bytes.size();}
    else if(resourceTargetEntry_<0||static_cast<std::size_t>(resourceTargetEntry_)>=chunk.entries.size()){valid=false;}
    else if(resourceTargetKind_==1){const auto&e=chunk.entries[static_cast<std::size_t>(resourceTargetEntry_)];valid=e.valid;offset=e.offset;size=e.size;}
    else{const auto&e=chunk.entries[static_cast<std::size_t>(resourceTargetEntry_)];if(resourceTargetItem_<0||static_cast<std::size_t>(resourceTargetItem_)>=e.items.size())valid=false;else{const auto&item=e.items[static_cast<std::size_t>(resourceTargetItem_)];offset=item.offset;size=item.size;}}
    if(!valid||offset>chunk.bytes.size()||size>chunk.bytes.size()-offset){status_="Resource export/import failed: selected byte range is invalid.";resourceAction_=0;}
    else if(resourceActionPath_[0]=='\0')status_="Enter a file path first.";
    else if(!importing){
     std::ofstream out(std::filesystem::u8path(resourceActionPath_),std::ios::binary|std::ios::trunc);
     if(!out)status_="Could not create export file.";
     else{out.write(reinterpret_cast<const char*>(chunk.bytes.data()+offset),static_cast<std::streamsize>(size));if(!out)status_="Failed writing export file.";else status_="Exported "+std::to_string(size)+" raw bytes to "+resourceActionPath_;}
     if(out)resourceAction_=0;
    }else{
     std::ifstream in(std::filesystem::u8path(resourceActionPath_),std::ios::binary|std::ios::ate);
     if(!in)status_="Could not open import file.";
     else{
      const auto end=in.tellg();
      if(end<0||static_cast<std::uintmax_t>(end)!=size)status_="Import rejected: replacement size must exactly match the selected resource ("+std::to_string(size)+" bytes).";
      else{
       std::vector<std::uint8_t> replacement(size);in.seekg(0);
       if(size&&!in.read(reinterpret_cast<char*>(replacement.data()),static_cast<std::streamsize>(size)))status_="Could not read the complete import file.";
       else{
        std::vector<std::uint8_t> archiveBytes;std::string error;
        if(!nsf_.saveUncompressedBytes(archiveBytes,error))status_="Import failed while preparing NSF: "+error;
        else{
         const std::size_t absolute=static_cast<std::size_t>(resourceTargetChunk_)*Crash::NsfChunkSize+offset;
         if(absolute>archiveBytes.size()||size>archiveBytes.size()-absolute)status_="Import rejected: target range is outside the serialized archive.";
         else{
          std::copy(replacement.begin(),replacement.end(),archiveBytes.begin()+static_cast<std::ptrdiff_t>(absolute));
          if(!nsf_.loadBytes(archiveBytes,error))status_="Import failed while reparsing NSF: "+error;
          else{if(gameVersion_==GameVersion::Crash2||gameVersion_==GameVersion::Crash3BetaMAY14||gameVersion_==GameVersion::Crash3)nsf_.decodeZones(gameVersion_==GameVersion::Crash3);nsf_.decodeGools(nsfGoolVersion(gameVersion_));status_="Replaced resource bytes successfully. Review the entry before saving.";}
         }
        }
       }
      }
      if(status_.find("Import rejected")!=0&&status_.find("Import failed")!=0)resourceAction_=0;
     }
    }
   }
  }
  ImGui::SameLine();if(ImGui::Button("Cancel"))resourceAction_=0;
  ImGui::EndPopup();
 }
}
void EditorUI::drawNode(const ResourceNode&n){std::string label=(n.isDirectory?"[+] ":"    ")+n.name;if(n.isDirectory){bool open=ImGui::TreeNodeEx(label.c_str(),ImGuiTreeNodeFlags_SpanAvailWidth|(n.children.empty()?ImGuiTreeNodeFlags_Leaf:0));if(ImGui::IsItemClicked())workspace_.selectResource(n.path.string());if(open){for(const auto&c:n.children)drawNode(c);ImGui::TreePop();}}else if(ImGui::Selectable(label.c_str(),workspace_.selectedResource()==n.path.string(),ImGuiSelectableFlags_SpanAvailWidth)){workspace_.selectResource(n.path.string());if(n.path.extension()==".nsf"||n.path.extension()==".NSF"){std::snprintf(path_,sizeof(path_),"%s",n.path.string().c_str());openDialog_=true;centerOpenDialog_=true;}else status_="Selected: "+n.name+" ("+n.kind+")";}}
void EditorUI::drawViewport(){
 ImGui::Begin("3D Zone Editor",nullptr,ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoScrollWithMouse);
 animationDockId_=ImGui::GetWindowDockID();
 const ImVec2 canvasMin=ImGui::GetCursorScreenPos();
 ImVec2 canvasSize=ImGui::GetContentRegionAvail();
 // Never make the interaction canvas larger than the space actually available.
 canvasSize.x=std::max(canvasSize.x,1.0f);canvasSize.y=std::max(canvasSize.y,1.0f);
 // Submit the toolbar hit target before the full-canvas input item. The canvas
 // explicitly allows the preceding toolbar item to overlap it, giving the
 // small control priority without changing camera gesture handling.
 const ImVec2 toolbarMin(canvasMin.x+8.0f,canvasMin.y+8.0f);
 ImGui::SetCursorScreenPos(toolbarMin);
 ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,ImVec2(6.0f,4.0f));
 ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,3.0f);
 const bool toolbarButton=ImGui::InvisibleButton("##ViewportToolbarMenu",ImVec2(28.0f,26.0f));
 const ImVec2 toolbarMax=ImGui::GetItemRectMax();
 const bool toolbarHovered=ImGui::IsItemHovered();
 if(toolbarHovered)ImGui::SetTooltip("Viewport settings");
 if(toolbarButton)ImGui::OpenPopup("ViewportOptions");
 if(ImGui::BeginPopup("ViewportOptions")){
  ImGui::TextUnformatted("Renderer");
  ImGui::Checkbox("Software rendering",&editorPreferences.softwareRendering);
  ImGui::BeginDisabled(editorPreferences.softwareRendering);
  ImGui::Checkbox("Enable depth buffer",&editorPreferences.depthBufferEnabled);
  ImGui::EndDisabled();
  ImGui::Checkbox("Show performance diagnostics",&editorPreferences.rendererDiagnosticsVisible);
  ImGui::Separator();
  ImGui::TextUnformatted("Zone rendering");
  ImGui::MenuItem("Disable Zone Textures (T)",nullptr,&zoneTexturesDisabled_);
  ImGui::MenuItem("Disable Object Animations (M)",nullptr,&zoneAnimationsDisabled_);
  if(ImGui::MenuItem(zoneAnimationsPlaying_?"Pause Object Animations (P)":"Play Object Animations (P)")){zoneAnimationsPlaying_=!zoneAnimationsPlaying_;zoneAnimationFrameTimer_=0.0f;}
  ImGui::MenuItem("Interpolate Object Animations (I)",nullptr,&zoneAnimationInterpolate_);
  ImGui::MenuItem("Show Entity Details (L)",nullptr,&zoneEntityDetailsVisible_);
  ImGui::Separator();
  ImGui::TextUnformatted("Camera movement speed");
  ImGui::SetNextItemWidth(180.0f);
  ImGui::SliderInt("##MovementSpeed",&editorPreferences.sceneMoveSpeed,100,300,"%d%%");
  ImGui::EndPopup();
 }
 const bool viewportToolbarOwnsMouse=toolbarHovered||ImGui::IsPopupOpen("ViewportOptions");
 ImGui::PopStyleVar(2);
 ImGui::SetCursorScreenPos(canvasMin);
 ImGui::SetNextItemAllowOverlap();
 ImGui::InvisibleButton("ZoneViewportCanvas",canvasSize,ImGuiButtonFlags_MouseButtonLeft|ImGuiButtonFlags_MouseButtonRight|ImGuiButtonFlags_MouseButtonMiddle);
 const bool canvasHovered=ImGui::IsItemHovered();
 const bool canvasActive=ImGui::IsItemActive();
 ImDrawList*dl=ImGui::GetWindowDrawList();
 const ImVec2 canvasMax(canvasMin.x+canvasSize.x,canvasMin.y+canvasSize.y);
 dl->AddRectFilled(canvasMin,canvasMax,IM_COL32(20,25,33,255));
 // All projected geometry, markers, and labels must stay inside this panel.
 dl->PushClipRect(canvasMin,canvasMax,true);
 const Crash::NsfZone*zone=nullptr;const Crash::NsfEntry*zoneEntry=nullptr;
 const Crash::NsfScenery*standaloneScenery=nullptr;const Crash::NsfEntry*sceneryEntry=nullptr;
 // The 3D preview has its own resource target. Hierarchy selection may move
 // to sounds, textures, or other resources without closing the active preview.
 if(nsfValid_&&viewerChunk_>=0&&static_cast<std::size_t>(viewerChunk_)<nsf_.chunks().size()){
  const auto&ch=nsf_.chunks()[static_cast<std::size_t>(viewerChunk_)];
  if(ch.type==0&&viewerEntry_>=0&&static_cast<std::size_t>(viewerEntry_)<ch.entries.size()){
   const auto&e=ch.entries[static_cast<std::size_t>(viewerEntry_)];
   if(e.valid&&e.type==7&&e.zone.decoded){zone=&e.zone;zoneEntry=&e;}
   else if(e.valid&&e.type==3&&e.scenery.decoded){standaloneScenery=&e.scenery;sceneryEntry=&e;}
  }
 }
 bool cameraEntitySelected=false;
 if(zone&&selectedChunk_==viewerChunk_&&selectedEntry_==viewerEntry_&&selectedEntity_>=0&&
    static_cast<std::size_t>(selectedEntity_)<zone->entities.size()){
  const auto&selectedZoneEntity=zone->entities[static_cast<std::size_t>(selectedEntity_)];
  cameraEntitySelected=selectedZoneEntity.hasCameraIndex&&selectedZoneEntity.hasCameraSubIndex;
 }
 if(!cameraEntitySelected)cameraExtrasOpen_=false;
 const auto sceneBuildStart=std::chrono::steady_clock::now();
 std::vector<const Crash::NsfEntry*> sceneryEntries;
 std::vector<const Crash::NsfEntry*> neighborZoneEntries;
 if(standaloneScenery&&sceneryEntry)sceneryEntries.push_back(sceneryEntry);
 if(zone){
  // The original ZoneEntryViewer renders scenery from linked zones, not from
  // the selected zone's own world list. Each linked zone contributes its worlds.
  const auto&chunks=nsf_.chunks();
  for(std::size_t zi=0;zi<static_cast<std::size_t>(zone->zoneCount)&&zi<zone->zones.size();++zi){
   const std::uint32_t linkedZoneEid=static_cast<std::uint32_t>(zone->zones[zi]);
   for(const auto&zoneChunk:chunks){
    if(zoneChunk.type!=0)continue;
    for(const auto&linkedZoneEntry:zoneChunk.entries){
     if(!linkedZoneEntry.valid||linkedZoneEntry.type!=7||linkedZoneEntry.eid!=linkedZoneEid||!linkedZoneEntry.zone.decoded)continue;
     const auto&linkedZone=linkedZoneEntry.zone;
     if(std::find(neighborZoneEntries.begin(),neighborZoneEntries.end(),&linkedZoneEntry)==neighborZoneEntries.end())
      neighborZoneEntries.push_back(&linkedZoneEntry);
     for(std::size_t wi=0;wi<static_cast<std::size_t>(linkedZone.worldCount)&&wi<linkedZone.worlds.size();++wi){
      const std::uint32_t worldEid=static_cast<std::uint32_t>(linkedZone.worlds[wi]);
      for(const auto&worldChunk:chunks){
       if(worldChunk.type!=0)continue;
       for(const auto&worldEntry:worldChunk.entries)
        if(worldEntry.valid&&worldEntry.type==3&&worldEntry.eid==worldEid&&worldEntry.scenery.decoded&&
           std::find(sceneryEntries.begin(),sceneryEntries.end(),&worldEntry)==sceneryEntries.end())
         sceneryEntries.push_back(&worldEntry);
      }
     }
    }
   }
  }
 }
 struct V3{float x=0,y=0,z=0;};
 struct Projected{float x=0,y=0,depth=0;};
 struct Face{Projected p[3];ImU32 colors[3]{};ImVec2 uv[3]{};const std::vector<std::uint8_t>*page=nullptr;int colorMode=0,blendMode=0,clutX=0,clutY=0;float depth=0;bool sky=false,zoneAnimation=false,animationNoCull=false;};
 std::vector<Face>faces;
 std::size_t sceneryCount=0,vertexCount=0,faceCount=0,texturedFaceCount=0,resolvedTexturePageCount=0,missingTexturePageCount=0;
 V3 boundsMin{FLT_MAX,FLT_MAX,FLT_MAX},boundsMax{-FLT_MAX,-FLT_MAX,-FLT_MAX};
 V3 frameMin{FLT_MAX,FLT_MAX,FLT_MAX},frameMax{-FLT_MAX,-FLT_MAX,-FLT_MAX};
 auto includePoint=[&](V3 p){boundsMin.x=std::min(boundsMin.x,p.x);boundsMin.y=std::min(boundsMin.y,p.y);boundsMin.z=std::min(boundsMin.z,p.z);boundsMax.x=std::max(boundsMax.x,p.x);boundsMax.y=std::max(boundsMax.y,p.y);boundsMax.z=std::max(boundsMax.z,p.z);};
 auto includeFramePoint=[&](V3 p){frameMin.x=std::min(frameMin.x,p.x);frameMin.y=std::min(frameMin.y,p.y);frameMin.z=std::min(frameMin.z,p.z);frameMax.x=std::max(frameMax.x,p.x);frameMax.y=std::max(frameMax.y,p.y);frameMax.z=std::max(frameMax.z,p.z);};
 for(const auto*entry:sceneryEntries){
  const auto&sc=entry->scenery;++sceneryCount;vertexCount+=sc.vertices.size();
  // Scenery offsets are already world-space offsets; do not add zone XYZ.
  if(!sc.isSky)for(const auto&v:sc.vertices)includePoint({(float(v.x)*16.0f+float(sc.xOffset))/400.0f,(float(v.y)*16.0f+float(sc.yOffset))/400.0f,(float(v.z)*16.0f+float(sc.zOffset))/400.0f});
 }
 if(zone){
  // Match ZoneEntryViewer.CorePositions: frame the selected zone, its cameras,
  // and its entities. Linked scenery can span neighboring worlds and must not
  // pull the camera target away from the selected zone.
  const V3 origin{float(zone->x)/400.0f,float(zone->y)/400.0f,float(zone->z)/400.0f};
  includeFramePoint(origin);
  includeFramePoint({origin.x+float(zone->width)/400.0f,origin.y+float(zone->height)/400.0f,origin.z+float(zone->depth)/400.0f});
  for(std::size_t i=0;i<zone->entities.size();++i){
   const auto&entity=zone->entities[i];
   if(i<static_cast<std::size_t>(zone->cameraCount)&&i%3!=0)continue;
   const float scale=i<static_cast<std::size_t>(zone->cameraCount)?400.0f:100.0f;
   for(const auto&p:entity.positions)includeFramePoint({origin.x+float(p.x)/scale,origin.y+float(p.y)/scale,origin.z+float(p.z)/scale});
  }
 }else{
  frameMin=boundsMin;frameMax=boundsMax;
 }
 const bool cameraTargetChanged=viewerChunk_!=sceneCameraChunk_||viewerEntry_!=sceneCameraEntry_;
 if(!sceneryEntries.empty()&&sceneryCount>0){
  if(cameraTargetChanged){sceneCameraInitialized_=false;sceneYaw_=0.0f;scenePitch_=0.261799f;}
  if(!sceneCameraInitialized_&&frameMin.x!=FLT_MAX){
   sceneTargetX_=(frameMin.x+frameMax.x)*0.5f;sceneTargetY_=(frameMin.y+frameMax.y)*0.5f;sceneTargetZ_=(frameMin.z+frameMax.z)*0.5f;
   const float dx=frameMax.x-frameMin.x,dy=frameMax.y-frameMin.y,dz=frameMax.z-frameMin.z;
   const float radius=std::sqrt(dx*dx+dy*dy+dz*dz)*0.5f;
   sceneDistance_=std::clamp(radius*1.65f+0.75f,2.0f,80.0f);sceneCameraChunk_=viewerChunk_;sceneCameraEntry_=viewerEntry_;sceneCameraInitialized_=true;
  }
 }
 const ImGuiIO&io=ImGui::GetIO();
 if(canvasActive&&!viewportToolbarOwnsMouse&&ImGui::IsMouseDragging(ImGuiMouseButton_Left)){
  sceneYaw_-=io.MouseDelta.x*0.005f;
  scenePitch_=std::clamp(scenePitch_+io.MouseDelta.y*0.005f,-1.45f,1.45f);
 }
 if(canvasActive&&!viewportToolbarOwnsMouse&&!boneRigWindowOpen_&&ImGui::IsMouseDragging(ImGuiMouseButton_Right)){
  const float pan=sceneDistance_*0.0018f;
  const float cy=std::cos(sceneYaw_),sy=std::sin(sceneYaw_);
  sceneTargetX_-=(-cy*io.MouseDelta.x+sy*io.MouseDelta.y)*pan;
  sceneTargetZ_-=(-sy*io.MouseDelta.x-cy*io.MouseDelta.y)*pan;
 }
 if(canvasHovered&&!viewportToolbarOwnsMouse&&io.MouseWheel!=0.0f){
  const float delta=io.MouseWheel*(0.3f+1.7f*(sceneDistance_/100.0f));
  sceneDistance_=std::clamp(sceneDistance_-delta,0.2f,200.0f);
 }
 if(cameraEntitySelected&&ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows)&&
    !io.WantTextInput&&!io.KeyCtrl&&!io.KeyAlt&&!io.KeySuper&&
    ImGui::IsKeyPressed(ImGuiKey_H,false))
  cameraExtrasOpen_=!cameraExtrasOpen_;
 if(canvasHovered&&!viewportToolbarOwnsMouse&&ImGui::IsKeyDown(ImGuiKey_R)){sceneCameraInitialized_=false;}
 if(canvasHovered&&!viewportToolbarOwnsMouse){
  if(!io.WantTextInput&&!io.KeyCtrl&&!io.KeyAlt&&!io.KeySuper){
   if(ImGui::IsKeyPressed(ImGuiKey_T,false))zoneTexturesDisabled_=!zoneTexturesDisabled_;
   if(ImGui::IsKeyPressed(ImGuiKey_M,false))zoneAnimationsDisabled_=!zoneAnimationsDisabled_;
   if(ImGui::IsKeyPressed(ImGuiKey_P,false)){zoneAnimationsPlaying_=!zoneAnimationsPlaying_;zoneAnimationFrameTimer_=0.0f;}
   if(ImGui::IsKeyPressed(ImGuiKey_I,false))zoneAnimationInterpolate_=!zoneAnimationInterpolate_;
   if(ImGui::IsKeyPressed(ImGuiKey_L,false))zoneEntityDetailsVisible_=!zoneEntityDetailsVisible_;
  }
  const float moveSpeed=(2.0f*float(editorPreferences.sceneMoveSpeed)/100.0f)*(0.2f+0.8f*(sceneDistance_/20.0f))*io.DeltaTime;
  const bool shift=ImGui::IsKeyDown(ImGuiKey_LeftShift)||ImGui::IsKeyDown(ImGuiKey_RightShift);
  const float cy=std::cos(sceneYaw_),sy=std::sin(sceneYaw_);
  if(shift){
   if(ImGui::IsKeyDown(ImGuiKey_W))sceneTargetZ_+=moveSpeed;
   if(ImGui::IsKeyDown(ImGuiKey_S))sceneTargetZ_-=moveSpeed;
   if(ImGui::IsKeyDown(ImGuiKey_A))sceneTargetX_+=moveSpeed;
   if(ImGui::IsKeyDown(ImGuiKey_D))sceneTargetX_-=moveSpeed;
  }else{
   if(ImGui::IsKeyDown(ImGuiKey_W)){sceneTargetX_-=sy*moveSpeed;sceneTargetZ_-=cy*moveSpeed;}
   if(ImGui::IsKeyDown(ImGuiKey_S)){sceneTargetX_+=sy*moveSpeed;sceneTargetZ_+=cy*moveSpeed;}
   if(ImGui::IsKeyDown(ImGuiKey_A)){sceneTargetX_-=cy*moveSpeed;sceneTargetZ_+=sy*moveSpeed;}
   if(ImGui::IsKeyDown(ImGuiKey_D)){sceneTargetX_+=cy*moveSpeed;sceneTargetZ_-=sy*moveSpeed;}
  }
  if(ImGui::IsKeyDown(ImGuiKey_E))sceneTargetY_+=moveSpeed;
  if(ImGui::IsKeyDown(ImGuiKey_Q))sceneTargetY_-=moveSpeed;
 }
 auto project=[&](V3 p){
  const float x=p.x-sceneTargetX_,y=p.y-sceneTargetY_,z=p.z-sceneTargetZ_;
  const float cy=std::cos(sceneYaw_),sy=std::sin(sceneYaw_),cp=std::cos(scenePitch_),sp=std::sin(scenePitch_);
  const float rx=x*cy-z*sy,rz=x*sy+z*cy;
  const float py=y*cp-rz*sp,pz=y*sp+rz*cp;
  const float depth=sceneDistance_-pz;
  const float focal=canvasSize.y*0.5f/std::tan(0.785398163f*0.5f);
  if(depth<=0.05f)return Projected{-100000.0f,-100000.0f,depth};
  return Projected{canvasMin.x+canvasSize.x*0.5f+rx*focal/depth,canvasMin.y+canvasSize.y*0.5f-py*focal/depth,depth};
 };
 if(!sceneryEntries.empty()||zone){
  for(const auto*entry:sceneryEntries){
     const auto&sc=entry->scenery;
     auto vertexPosition=[&](std::uint16_t index)->V3{const auto&v=sc.vertices[index];if(sc.isSky){const float cp=std::cos(scenePitch_),sp=std::sin(scenePitch_),cy=std::cos(sceneYaw_),sy=std::sin(sceneYaw_);const float cameraX=sceneDistance_*cp*sy,cameraY=sceneDistance_*sp,cameraZ=sceneDistance_*cp*cy;return {float(v.x)*16.0f/400.0f+sceneTargetX_+cameraX,float(v.y)*16.0f/400.0f+sceneTargetY_+cameraY,float(v.z)*16.0f/400.0f+sceneTargetZ_+cameraZ};}return {(float(v.x)*16.0f+float(sc.xOffset))/400.0f,(float(v.y)*16.0f+float(sc.yOffset))/400.0f,(float(v.z)*16.0f+float(sc.zOffset))/400.0f};};
     auto vertexColor=[&](std::uint16_t index)->ImU32{
      const auto&v=sc.vertices[index];
      if(v.colorIndex<sc.colors.size()){const auto&c=sc.colors[v.colorIndex];return IM_COL32(c.r,c.g,c.b,255);}
      return IM_COL32(180,0,180,255);
     };
     auto addFace=[&](std::uint16_t ia,std::uint16_t ib,std::uint16_t ic,const Crash::NsfSceneryTexture*tex,int uvA,int uvB,int uvC){
      if(ia>=sc.vertices.size()||ib>=sc.vertices.size()||ic>=sc.vertices.size())return;
      const auto pa=project(vertexPosition(ia)),pb=project(vertexPosition(ib)),pc=project(vertexPosition(ic));
      if(pa.depth<=0.05f||pb.depth<=0.05f||pc.depth<=0.05f)return;
      const float minX=std::min({pa.x,pb.x,pc.x}),maxX=std::max({pa.x,pb.x,pc.x});
      const float minY=std::min({pa.y,pb.y,pc.y}),maxY=std::max({pa.y,pb.y,pc.y});
      if(maxX<canvasMin.x||minX>canvasMax.x||maxY<canvasMin.y||minY>canvasMax.y)return;
      Face f{};f.sky=sc.isSky;f.p[0]=pa;f.p[1]=pb;f.p[2]=pc;f.colors[0]=vertexColor(ia);f.colors[1]=vertexColor(ib);f.colors[2]=vertexColor(ic);f.depth=(pa.depth+pb.depth+pc.depth)/3.0f;
      if(tex){f.colorMode=tex->colorMode;f.blendMode=tex->blendMode;f.clutX=tex->clutX;f.clutY=(tex->clutY2<<2)|((tex->clutY1>>2)&3);const std::uint32_t pageEid=tex->page<sc.texturePageEids.size()?sc.texturePageEids[tex->page]:0U;for(const auto&chunk:nsf_.chunks())if(chunk.type==1&&chunk.bytes.size()>=65536&&chunk.bytes.size()>=8){const std::uint32_t pageId=std::uint32_t(chunk.bytes[4])|(std::uint32_t(chunk.bytes[5])<<8)|(std::uint32_t(chunk.bytes[6])<<16)|(std::uint32_t(chunk.bytes[7])<<24);if(pageId==pageEid){f.page=&chunk.bytes;break;}}const int xoff=(1<<(2-std::min<int>(tex->colorMode,2)))*64*tex->segment;float us[4]={float(tex->u1)+xoff,float(tex->u2)+xoff,float(tex->u3)+xoff,float(tex->u4)+xoff};float vs[4]={float(tex->v1),float(tex->v2),float(tex->v3),float(tex->v4)};auto adjustCoordinates=[](float* values){if(values[0]>values[1]||values[0]>values[2])values[0]+=1.0f;if(values[1]>values[0]||values[1]>values[2])values[1]+=1.0f;if(values[2]>values[1]||values[2]>values[0])values[2]+=1.0f;if(values[3]>values[1]||values[3]>values[2]||values[3]>values[0])values[3]+=1.0f;};adjustCoordinates(us);adjustCoordinates(vs);f.uv[0]=ImVec2(us[uvA],vs[uvA]);f.uv[1]=ImVec2(us[uvB],vs[uvB]);f.uv[2]=ImVec2(us[uvC],vs[uvC]);}
      faces.push_back(f);
     };
     // Resolve the polygon's texture index exactly as ProcessTextureInfoC2 does
     // in the original CrashEdit. Animated indices address the extended-texture
     // table first; that record then selects the actual texture-info entry.
     const int textureFrame=static_cast<int>(ImGui::GetTime()*30.0);
     auto resolveTexture=[&](std::uint16_t textureIndex,bool animated)->const Crash::NsfSceneryTexture*{
      int textureId=static_cast<int>(textureIndex)-1;
      if(animated){
       if(++textureId<0||static_cast<std::size_t>(textureId)>=sc.animatedTextures.size())return nullptr;
       std::uint32_t anim=sc.animatedTextures[static_cast<std::size_t>(textureId)];
       const bool isLod=(anim&0x80000000U)!=0;
       const int offset=static_cast<int>(anim&0x7ffU);
       if(offset==0)return nullptr;
       textureId=offset-1;
       if(isLod){
        textureId+=static_cast<int>((anim>>29U)&3U);
       }else{
        const int latency=static_cast<int>((anim>>26U)&0x1fU);
        const int delay=static_cast<int>((anim>>19U)&0x7fU);
        const int mask=static_cast<int>((anim>>12U)&0x7fU);
        textureId+=(textureFrame/(1+latency)+delay)&mask;
        if((anim&(1U<<11U))!=0){
         ++textureId;
         if(textureId<0||static_cast<std::size_t>(textureId)>=sc.animatedTextures.size())return nullptr;
         anim=sc.animatedTextures[static_cast<std::size_t>(textureId)];
         textureId=static_cast<int>(anim&0x7ffU)-1+static_cast<int>((anim>>29U)&3U);
        }
       }
      }else if(textureIndex==0){
       return nullptr;
      }
      if(textureId<0||static_cast<std::size_t>(textureId)>=sc.textures.size())return nullptr;
      return &sc.textures[static_cast<std::size_t>(textureId)];
     };
     for(const auto&t:sc.triangles){const auto*tex=resolveTexture(t.textureIndex,t.animated);if(tex)++texturedFaceCount;const auto before=faces.size();addFace(t.a,t.b,t.c,tex,1,0,2);if(tex&&faces.size()>before){if(faces.back().page)++resolvedTexturePageCount;else ++missingTexturePageCount;}}
     for(const auto&q:sc.quads){const auto*tex=resolveTexture(q.textureIndex,q.animated);if(tex)texturedFaceCount+=2;auto before=faces.size();addFace(q.a,q.b,q.c,tex,1,0,2);if(tex&&faces.size()>before){if(faces.back().page)++resolvedTexturePageCount;else ++missingTexturePageCount;}before=faces.size();addFace(q.a,q.d,q.c,tex,1,3,2);if(tex&&faces.size()>before){if(faces.back().page)++resolvedTexturePageCount;else ++missingTexturePageCount;}}
  }
  // Render each zone object's own GOOL-selected animation through the same
  // projected Face pipeline used by scenery. Neighbor-zone objects are included.
  if(zone&&!zoneAnimationsDisabled_){
   if(zoneAnimationsPlaying_){
    const double gameFps=editorPreferences.palRegion?25.0:30.0;
    const double fullSpeedFps=editorPreferences.palRegion?50.0:60.0;
    const double frameRate=editorPreferences.animationRefreshRateMode?fullSpeedFps:gameFps;
    const double frameInterval=1.0/frameRate;
    zoneAnimationFrameTimer_+=std::max(0.0f,ImGui::GetIO().DeltaTime);
    const auto elapsedTicks=static_cast<std::size_t>(zoneAnimationFrameTimer_/frameInterval);
    if(elapsedTicks>0U){
     zoneAnimationFrameTimer_-=static_cast<float>(static_cast<double>(elapsedTicks)*frameInterval);
     zoneAnimationPlaybackFrame_+=static_cast<double>(elapsedTicks);
    }
   }
   std::vector<const Crash::NsfEntry*> entityZones;
   if(zoneEntry)entityZones.push_back(zoneEntry);
   for(const auto*neighbor:neighborZoneEntries)
    if(neighbor&&neighbor!=zoneEntry&&std::find(entityZones.begin(),entityZones.end(),neighbor)==entityZones.end())entityZones.push_back(neighbor);
   const std::uint32_t textureClock=static_cast<std::uint32_t>(std::floor(zoneAnimationPlaybackFrame_));
   for(const auto*zoneResource:entityZones){
    if(!zoneResource||!zoneResource->zone.decoded)continue;
    const auto&renderZone=zoneResource->zone;
    const V3 zoneOrigin{float(renderZone.x)/400.0f,float(renderZone.y)/400.0f,float(renderZone.z)/400.0f};
    for(std::size_t ei=static_cast<std::size_t>(renderZone.cameraCount);ei<renderZone.entities.size();++ei){
     const auto&entity=renderZone.entities[ei];
     if(!entity.hasGoolType||!entity.hasSubtype||entity.positions.empty())continue;
     const char*visualName=zoneEntityVisualNameForEntity(entity);
     if(!visualName)continue;
     const std::uint32_t animationEid=Crash::eNameToEid(visualName);
     const Crash::NsfEntry*animationEntry=nullptr;
     for(const auto&chunk:nsf_.chunks()){
      if(chunk.type!=0||!chunk.entryTableValid)continue;
      for(const auto&entry:chunk.entries)
       if(entry.valid&&entry.type==1&&entry.eid==animationEid&&entry.animation.decoded&&!entry.animation.frames.empty()){animationEntry=&entry;break;}
      if(animationEntry)break;
     }
     if(!animationEntry)continue;
     const std::string actualAnimationName=Crash::eidToEName(animationEntry->eid);
     const bool animationExcluded=std::find(zoneExcludedAnimationEids_.begin(),zoneExcludedAnimationEids_.end(),animationEntry->eid)!=zoneExcludedAnimationEids_.end()||std::find(zoneExcludedAnimationNames_.begin(),zoneExcludedAnimationNames_.end(),visualName)!=zoneExcludedAnimationNames_.end()||std::find(zoneExcludedAnimationNames_.begin(),zoneExcludedAnimationNames_.end(),actualAnimationName)!=zoneExcludedAnimationNames_.end();
     if(animationExcluded)continue;
     const auto&animation=animationEntry->animation;
     bool animationHalfSpeed=false;
     for(const auto&goolChunk:nsf_.chunks()){
      if(!goolChunk.entryTableValid)continue;
      for(const auto&goolEntry:goolChunk.entries){
       if(!goolEntry.valid||!goolEntry.gool.frameGroupsDecoded)continue;
       for(const auto&group:goolEntry.gool.frameGroups)
        if(group.type==1U&&group.eid==animationEntry->eid){animationHalfSpeed=group.interpolated;break;}
       if(animationHalfSpeed)break;
      }
      if(animationHalfSpeed)break;
     }
     const bool fixedEntityAnimationFrame=entity.goolType==9;
     const std::size_t fixedEntityFrame=entity.subtype==33?0U:6U;
     const double entityPlaybackFrame=zoneAnimationPlaybackFrame_*(animationHalfSpeed?0.5:1.0);
     const bool animationPaused=std::find(zonePausedAnimationEids_.begin(),zonePausedAnimationEids_.end(),animationEntry->eid)!=zonePausedAnimationEids_.end()||std::find(zonePausedAnimationNames_.begin(),zonePausedAnimationNames_.end(),visualName)!=zonePausedAnimationNames_.end()||std::find(zonePausedAnimationNames_.begin(),zonePausedAnimationNames_.end(),actualAnimationName)!=zonePausedAnimationNames_.end();
     const double poseFramePosition=(animationExcluded||animationPaused)?0.0:(fixedEntityAnimationFrame?double(fixedEntityFrame):entityPlaybackFrame+(zoneAnimationInterpolate_&&zoneAnimationsPlaying_&&!animationHalfSpeed?0.5:0.0));
     const std::size_t frameIndex=(animationExcluded||animationPaused)?0U:(fixedEntityAnimationFrame?std::min<std::size_t>(fixedEntityFrame,animation.frames.size()-1U):static_cast<std::size_t>(std::max(0.0,std::floor(poseFramePosition)))%animation.frames.size());
     const auto&frame=animation.frames[frameIndex];
     const double interpolationFraction=poseFramePosition-std::floor(poseFramePosition);
     const Crash::NsfAnimationFrame*nextFrame=nullptr;
     if(!animationExcluded&&!animationPaused&&!fixedEntityAnimationFrame&&zoneAnimationInterpolate_&&zoneAnimationsPlaying_&&interpolationFraction>0.0&&animation.frames.size()>1U){
      const auto&candidate=animation.frames[(frameIndex+1U)%animation.frames.size()];
      const std::uint32_t candidateModelEid=animation.isCrash3?candidate.linkedModelEid:candidate.modelEid;
      const std::uint32_t frameModelEid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
      if(candidate.verticesDecoded&&candidate.vertices.size()==frame.vertices.size()&&candidateModelEid==frameModelEid)
       nextFrame=&candidate;
     }
     if(!frame.verticesDecoded||frame.vertices.empty())continue;
     const std::uint32_t frameModelEid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
     const Crash::NsfEntry*modelEntry=nullptr;
     for(const auto&chunk:nsf_.chunks()){
      if(chunk.type!=0||!chunk.entryTableValid)continue;
      for(const auto&entry:chunk.entries)
       if(entry.valid&&entry.type==2&&entry.eid==frameModelEid&&entry.model.decoded&&entry.model.polygonsDecoded){modelEntry=&entry;break;}
      if(modelEntry)break;
     }
     if(!modelEntry)continue;
     const auto&model=modelEntry->model;
     const auto&position=entity.positions.front();
     const V3 entityOrigin{zoneOrigin.x+float(position.x)/100.0f,zoneOrigin.y+float(position.y)/100.0f,zoneOrigin.z+float(position.z)/100.0f};
     float modelScaleX=float(model.scaleX)/(3200.0f*128.0f),modelScaleY=float(model.scaleY)/(3200.0f*128.0f),modelScaleZ=float(model.scaleZ)/(3200.0f*128.0f);
     // CrashEdit-RE applies PartC bonus-guard scale from setting 1.
     if(entity.goolType==9&&entity.subtype==39&&entity.settings.size()==4U){const float entityScale=float(entity.settings[1].raw)/4096.0f;modelScaleX*=entityScale;modelScaleY*=entityScale;modelScaleZ*=entityScale;}
     auto vertexAtFrame=[&](const Crash::NsfAnimationFrame&sourceFrame,std::int32_t modelVertex)->V3{
      const std::int64_t index=static_cast<std::int64_t>(modelVertex)+static_cast<std::int64_t>(sourceFrame.specialVertexCount);
      if(index<0||static_cast<std::size_t>(index)>=sourceFrame.vertices.size())return {FLT_MAX,FLT_MAX,FLT_MAX};
      const auto&v=sourceFrame.vertices[static_cast<std::size_t>(index)];
      return {entityOrigin.x+(float(v.x)+float(sourceFrame.xOffset)/4.0f)*modelScaleX,
              entityOrigin.y+(float(v.z)+float(sourceFrame.yOffset)/4.0f)*modelScaleY,
              entityOrigin.z+(float(v.y)+float(sourceFrame.zOffset)/4.0f)*modelScaleZ};
     };
     auto vertexAt=[&](std::int32_t modelVertex)->V3{
      V3 current=vertexAtFrame(frame,modelVertex);
      if(nextFrame&&current.x!=FLT_MAX){
       const V3 next=vertexAtFrame(*nextFrame,modelVertex);
       if(next.x!=FLT_MAX){
        current.x+=float((next.x-current.x)*interpolationFraction);
        current.y+=float((next.y-current.y)*interpolationFraction);
        current.z+=float((next.z-current.z)*interpolationFraction);
       }
      }
      return current;
     };
     for(const auto&triangle:model.triangles){
      const bool noCull=triangle.triangleSubtype==0||triangle.triangleSubtype==2;
      const bool flip=((triangle.triangleType==2)^(triangle.triangleSubtype==3))&&!noCull;
      const int order[3]={flip?2:0,1,flip?0:2};
      const int baseVertices[3]={triangle.a,triangle.b,triangle.c};
      const int baseColors[3]={triangle.colorA,triangle.colorB,triangle.colorC};
      const V3 va=vertexAt(baseVertices[order[0]]),vb=vertexAt(baseVertices[order[1]]),vc=vertexAt(baseVertices[order[2]]);
      if(va.x==FLT_MAX||vb.x==FLT_MAX||vc.x==FLT_MAX)continue;
      const Projected pa=project(va),pb=project(vb),pc=project(vc);
      // Do not reject a face because one vertex is behind the near plane.
      // The Animation Viewer submits complete triangles and lets GL clip them;
      // the Zone CPU projection clips the polygon below before rasterizing.
      Face face{};face.zoneAnimation=true;face.animationNoCull=noCull;face.p[0]=pa;face.p[1]=pb;face.p[2]=pc;face.depth=(pa.depth+pb.depth+pc.depth)/3.0f;
      const std::uint8_t colorIndices[3]={static_cast<std::uint8_t>(baseColors[order[0]]),static_cast<std::uint8_t>(baseColors[order[1]]),static_cast<std::uint8_t>(baseColors[order[2]])};
      for(int ci=0;ci<3;++ci){
       if(colorIndices[ci]<model.colors.size()){const auto&c=model.colors[colorIndices[ci]];face.colors[ci]=IM_COL32(c.r,c.g,c.b,255);}
       else face.colors[ci]=IM_COL32(180,180,180,255);
      }
      bool textureValid=false;
      const int textureIndex=Crash::resolveNsfModelTextureIndex(model,triangle.textureIndex,triangle.animated,textureClock,textureValid);
      if(textureValid&&textureIndex>=0&&static_cast<std::size_t>(textureIndex)<model.textures.size()){
       const auto&tex=model.textures[static_cast<std::size_t>(textureIndex)];
       face.colorMode=tex.colorMode;face.blendMode=tex.blendMode;face.clutX=tex.clutX;
       face.clutY=(tex.clutY2<<2)|((tex.clutY1>>2)&3);
       const std::uint32_t pageEid=tex.page<model.texturePageEids.size()?model.texturePageEids[tex.page]:0U;
       for(const auto&chunk:nsf_.chunks())if(chunk.type==1&&chunk.bytes.size()>=65536U){
        const std::uint32_t pageId=std::uint32_t(chunk.bytes[4])|(std::uint32_t(chunk.bytes[5])<<8)|(std::uint32_t(chunk.bytes[6])<<16)|(std::uint32_t(chunk.bytes[7])<<24);
        if(pageId==pageEid){face.page=&chunk.bytes;break;}
       }
       const int mode=std::clamp<int>(tex.colorMode,0,2);
       const int xoff=(1<<(2-mode))*64*tex.segment;
       int x1=int(tex.u1)+xoff,x2=int(tex.u2)+xoff,x3=int(tex.u3)+xoff;
       int y1=tex.v1,y2=tex.v2,y3=tex.v3;
       if(x1>x2||x1>x3)++x1;if(x2>x1||x2>x3)++x2;if(x3>x2||x3>x1)++x3;
       if(y1>y2||y1>y3)++y1;if(y2>y1||y2>y3)++y2;if(y3>y2||y3>y1)++y3;
       const int uvOrder=(((triangle.triangleType!=2&&!flip)||(triangle.triangleType==2&&triangle.triangleSubtype==1))?2:0);
       const int uv[3]={uvOrder,1,uvOrder==2?0:2};
       const float us[3]={float(x1),float(x2),float(x3)},vs[3]={float(y1),float(y2),float(y3)};
       for(int k=0;k<3;++k)face.uv[k]=ImVec2(us[uv[k]],vs[uv[k]]);
       ++texturedFaceCount;if(face.page)++resolvedTexturePageCount;else ++missingTexturePageCount;
      }
      struct ClipVertex{V3 world;ImU32 color;ImVec2 uv;};
      std::vector<ClipVertex> clippedPolygon;
      clippedPolygon.reserve(4U);
      clippedPolygon.push_back({va,face.colors[0],face.uv[0]});
      clippedPolygon.push_back({vb,face.colors[1],face.uv[1]});
      clippedPolygon.push_back({vc,face.colors[2],face.uv[2]});
      std::vector<ClipVertex> nearClipped;
      nearClipped.reserve(4U);
      constexpr float nearDepth=0.06f;
      auto mixChannel=[](ImU32 a,ImU32 b,int shift,float t){return static_cast<unsigned char>(std::clamp(float((a>>shift)&255U)+(float((b>>shift)&255U)-float((a>>shift)&255U))*t,0.0f,255.0f));};
      for(std::size_t ci=0;ci<clippedPolygon.size();++ci){
       const auto&current=clippedPolygon[ci];const auto&previous=clippedPolygon[(ci+clippedPolygon.size()-1U)%clippedPolygon.size()];
       const float currentDepth=project(current.world).depth,previousDepth=project(previous.world).depth;
       const bool currentInside=currentDepth>nearDepth,previousInside=previousDepth>nearDepth;
       if(currentInside!=previousInside){
        const float denominator=currentDepth-previousDepth;
        const float t=std::fabs(denominator)>1.0e-8f?std::clamp((nearDepth-previousDepth)/denominator,0.0f,1.0f):0.0f;
        ClipVertex intersection{};
        intersection.world={previous.world.x+(current.world.x-previous.world.x)*t,previous.world.y+(current.world.y-previous.world.y)*t,previous.world.z+(current.world.z-previous.world.z)*t};
        intersection.color=IM_COL32(mixChannel(previous.color,current.color,IM_COL32_R_SHIFT,t),mixChannel(previous.color,current.color,IM_COL32_G_SHIFT,t),mixChannel(previous.color,current.color,IM_COL32_B_SHIFT,t),mixChannel(previous.color,current.color,IM_COL32_A_SHIFT,t));
        intersection.uv=ImVec2(previous.uv.x+(current.uv.x-previous.uv.x)*t,previous.uv.y+(current.uv.y-previous.uv.y)*t);
        nearClipped.push_back(intersection);
       }
       if(currentInside)nearClipped.push_back(current);
      }
      if(nearClipped.size()>=3U){
       struct ScreenClipVertex{Projected p;ImU32 color;ImVec2 uv;};
       std::vector<ScreenClipVertex> screenPolygon;
       screenPolygon.reserve(8U);
       bool projectionValid=true;
       for(const auto&cv:nearClipped){
        const Projected projected=project(cv.world);
        if(!std::isfinite(projected.x)||!std::isfinite(projected.y)||!std::isfinite(projected.depth)||projected.depth<=0.0f){projectionValid=false;break;}
        screenPolygon.push_back({projected,cv.color,cv.uv});
       }
       auto interpolateScreenVertex=[&](const ScreenClipVertex&a,const ScreenClipVertex&b,float t){
        ScreenClipVertex out{};
        out.p={a.p.x+(b.p.x-a.p.x)*t,a.p.y+(b.p.y-a.p.y)*t,a.p.depth+(b.p.depth-a.p.depth)*t};
        out.color=IM_COL32(mixChannel(a.color,b.color,IM_COL32_R_SHIFT,t),mixChannel(a.color,b.color,IM_COL32_G_SHIFT,t),mixChannel(a.color,b.color,IM_COL32_B_SHIFT,t),mixChannel(a.color,b.color,IM_COL32_A_SHIFT,t));
        out.uv=ImVec2(a.uv.x+(b.uv.x-a.uv.x)*t,a.uv.y+(b.uv.y-a.uv.y)*t);
        return out;
       };
       // Clip projected entity-animation polygons to the viewport before
       // triangulating. This prevents very large near-camera coordinates from
       // reaching the CPU rasterizer when the camera moves across a face.
       auto clipScreenEdge=[&](int axis,float boundary,bool keepGreater){
        if(screenPolygon.empty())return;
        std::vector<ScreenClipVertex> output;
        output.reserve(screenPolygon.size()+1U);
        auto coordinate=[&](const ScreenClipVertex&v){return axis==0?v.p.x:v.p.y;};
        for(std::size_t ci=0;ci<screenPolygon.size();++ci){
         const auto&current=screenPolygon[ci];
         const auto&previous=screenPolygon[(ci+screenPolygon.size()-1U)%screenPolygon.size()];
         const float currentValue=coordinate(current),previousValue=coordinate(previous);
         const bool currentInside=keepGreater?currentValue>=boundary:currentValue<=boundary;
         const bool previousInside=keepGreater?previousValue>=boundary:previousValue<=boundary;
         if(currentInside!=previousInside){
          const float denominator=currentValue-previousValue;
          const float t=std::fabs(denominator)>1.0e-20f?std::clamp((boundary-previousValue)/denominator,0.0f,1.0f):0.0f;
          auto intersection=interpolateScreenVertex(previous,current,t);
          if(axis==0)intersection.p.x=boundary;else intersection.p.y=boundary;
          output.push_back(intersection);
         }
         if(currentInside)output.push_back(current);
        }
        screenPolygon.swap(output);
       };
       if(projectionValid){
        clipScreenEdge(0,canvasMin.x,true);
        clipScreenEdge(0,canvasMax.x,false);
        clipScreenEdge(1,canvasMin.y,true);
        clipScreenEdge(1,canvasMax.y,false);
       }
       if(projectionValid&&screenPolygon.size()>=3U){
        for(std::size_t fan=1;fan+1U<screenPolygon.size();++fan){
         const ScreenClipVertex*cv[3]={&screenPolygon[0],&screenPolygon[fan],&screenPolygon[fan+1U]};
         Face clippedFace=face;
         for(int k=0;k<3;++k){clippedFace.p[k]=cv[k]->p;clippedFace.colors[k]=cv[k]->color;clippedFace.uv[k]=cv[k]->uv;}
         clippedFace.depth=(clippedFace.p[0].depth+clippedFace.p[1].depth+clippedFace.p[2].depth)/3.0f;
         // Match Animation Viewer back-face handling for entity animation faces only.
         // Scenery remains two-sided and uses its existing renderer unchanged.
         if(clippedFace.zoneAnimation&&!clippedFace.animationNoCull){
          const float screenArea=(clippedFace.p[1].x-clippedFace.p[0].x)*(clippedFace.p[2].y-clippedFace.p[0].y)-(clippedFace.p[1].y-clippedFace.p[0].y)*(clippedFace.p[2].x-clippedFace.p[0].x);
          if(screenArea>=0.0f)continue;
         }
         faces.push_back(clippedFace);++faceCount;vertexCount+=3U;
        }
       }
      }
     }
    }
   }
  }
  if(zoneTexturesDisabled_)for(auto&face:faces)face.page=nullptr;
  rendererDiagnostics.sceneBuildMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-sceneBuildStart).count();
  if(editorPreferences.softwareRendering)std::stable_sort(faces.begin(),faces.end(),[](const Face&a,const Face&b){if(a.sky!=b.sky)return a.sky;return a.depth>b.depth;});
  else std::stable_partition(faces.begin(),faces.end(),[](const Face&f){return f.sky;});
  auto channel=[](ImU32 c,int shift){return float((c>>shift)&255U);};
  // OpenGL's smooth vertex shading is perspective-correct. The CPU fallback
  // approximates it with a finer screen-space mesh and perspective-correct
  // barycentric color weights at each small triangle's centroid.
  auto sampleTexture=[&](const Face&f,float u,float v)->ImU32{if(!f.page)return IM_COL32(255,255,255,255);const auto&bytes=*f.page;const int pixelWidth=1024>>std::clamp(f.colorMode,0,2);const int x=std::clamp(static_cast<int>(std::floor(u)),0,pixelWidth-1),y=std::clamp(static_cast<int>(std::floor(v)),0,127);auto read16=[&](std::size_t off){return std::uint16_t(bytes[off])|(std::uint16_t(bytes[off+1])<<8);};auto expand=[](unsigned n){return (n*255U+15U)/31U;};std::uint16_t raw=0;if(f.colorMode==0){const unsigned packed=bytes[static_cast<std::size_t>(y)*512U+static_cast<std::size_t>(x/2)];const unsigned index=(packed>>((x&1)?4:0))&15U;const std::size_t off=static_cast<std::size_t>(f.clutY)*512U+static_cast<std::size_t>(f.clutX*16+index)*2U;if(off+1>=bytes.size())return IM_COL32(255,0,255,255);raw=read16(off);}else if(f.colorMode==1){const unsigned index=bytes[static_cast<std::size_t>(y)*512U+static_cast<std::size_t>(x)];const std::size_t off=static_cast<std::size_t>(f.clutY)*512U+static_cast<std::size_t>(f.clutX*16+index)*2U;if(off+1>=bytes.size())return IM_COL32(255,0,255,255);raw=read16(off);}else{const std::size_t off=static_cast<std::size_t>(y)*512U+static_cast<std::size_t>(x)*2U;if(off+1>=bytes.size())return IM_COL32(255,0,255,255);raw=read16(off);}const unsigned r=expand(raw&31U),g=expand((raw>>5)&31U),b=expand((raw>>10)&31U);if((raw&0x7fffU)==0&&(raw&0x8000U)==0)return IM_COL32(0,0,0,0);return IM_COL32(r,g,b,(raw&0x8000U)&&f.blendMode==0?128:255);};
  auto lerpColor=[&](const Face&f,float wa,float wb,float wc){
   const float qa=wa/f.p[0].depth,qb=wb/f.p[1].depth,qc=wc/f.p[2].depth;
   const float sum=qa+qb+qc;
   if(sum>0.0f){wa=qa/sum;wb=qb/sum;wc=qc/sum;}
   const auto mix=[&](int shift){return static_cast<unsigned char>(std::clamp(channel(f.colors[0],shift)*wa+channel(f.colors[1],shift)*wb+channel(f.colors[2],shift)*wc,0.0f,255.0f));};
   ImU32 base=IM_COL32(mix(IM_COL32_R_SHIFT),mix(IM_COL32_G_SHIFT),mix(IM_COL32_B_SHIFT),255);if(!f.page)return base;const ImU32 tex=sampleTexture(f,f.uv[0].x*wa+f.uv[1].x*wb+f.uv[2].x*wc,f.uv[0].y*wa+f.uv[1].y*wb+f.uv[2].y*wc);if((tex>>24)==0)return IM_COL32(0,0,0,0);const auto mul=[&](int sh){return static_cast<unsigned char>(std::min(255U,(((base>>sh)&255U)*((tex>>sh)&255U)*2U)/255U));};return IM_COL32(mul(IM_COL32_R_SHIFT),mul(IM_COL32_G_SHIFT),mul(IM_COL32_B_SHIFT),(tex>>24)&255U);
  };
  // Zone guides are collected in camera space and submitted to the same
  // depth buffer as scenery. ImGui draw-list primitives are screen-space
  // overlays and therefore cannot be occluded by walls.
  struct OverlaySegment{Projected a,b;ImU32 color;float width;};
  struct OverlayMarker{Projected p;ImU32 color;float radius;};
  std::vector<OverlaySegment> overlaySegments;
  std::vector<OverlayMarker> overlayMarkers;
  struct PickupMarker{Projected p;int subtype=16;};
  std::vector<PickupMarker> wumpaFruitMarkers;
  // Pickups are independent of object-animation playback and include every
  // linked neighbor zone, just like CrashEdit-RE's zone view.
  if(zone){
   std::vector<const Crash::NsfEntry*> pickupZones;
   if(zoneEntry)pickupZones.push_back(zoneEntry);
   for(const auto*neighbor:neighborZoneEntries)if(neighbor&&neighbor!=zoneEntry&&std::find(pickupZones.begin(),pickupZones.end(),neighbor)==pickupZones.end())pickupZones.push_back(neighbor);
   for(const auto*pickupZone:pickupZones){
    if(!pickupZone||!pickupZone->zone.decoded)continue;
    const auto&pickupData=pickupZone->zone;const V3 pickupZoneOrigin{float(pickupData.x)/400.0f,float(pickupData.y)/400.0f,float(pickupData.z)/400.0f};
    for(std::size_t pi=static_cast<std::size_t>(pickupData.cameraCount);pi<pickupData.entities.size();++pi){
     const auto&pickupEntity=pickupData.entities[pi];
     if(!pickupEntity.hasGoolType||!pickupEntity.hasSubtype||pickupEntity.goolType!=3||pickupEntity.positions.empty()||(pickupEntity.subtype!=5&&pickupEntity.subtype!=6&&pickupEntity.subtype!=16))continue;
     const auto&pickupPosition=pickupEntity.positions.front();
     const V3 pickupWorld{pickupZoneOrigin.x+float(pickupPosition.x)/100.0f,pickupZoneOrigin.y+float(pickupPosition.y)/100.0f,pickupZoneOrigin.z+float(pickupPosition.z)/100.0f};
     wumpaFruitMarkers.push_back({project(pickupWorld),pickupEntity.subtype});
    }
   }
  }
  std::vector<std::pair<Projected,std::string>> entityLabels;
  bool gpuOverlayRendered=false;
  auto addOverlaySegment=[&](Projected a,Projected b,ImU32 color,float width){
   if(a.depth>0.05f&&b.depth>0.05f)overlaySegments.push_back({a,b,color,width});
  };
  auto addOverlayMarker=[&](Projected p,ImU32 color,float radius){
   if(p.depth>0.05f)overlayMarkers.push_back({p,color,radius});
  };
  if(zone){
   const V3 origin{float(zone->x)/400.0f,float(zone->y)/400.0f,float(zone->z)/400.0f};
   const V3 corners[8]={{origin.x,origin.y,origin.z},{origin.x+float(zone->width)/400.0f,origin.y,origin.z},{origin.x,origin.y,origin.z+float(zone->depth)/400.0f},{origin.x+float(zone->width)/400.0f,origin.y,origin.z+float(zone->depth)/400.0f},{origin.x,origin.y+float(zone->height)/400.0f,origin.z},{origin.x+float(zone->width)/400.0f,origin.y+float(zone->height)/400.0f,origin.z},{origin.x,origin.y+float(zone->height)/400.0f,origin.z+float(zone->depth)/400.0f},{origin.x+float(zone->width)/400.0f,origin.y+float(zone->height)/400.0f,origin.z+float(zone->depth)/400.0f}};
   const int edges[12][2]={{0,1},{0,2},{1,3},{2,3},{4,5},{4,6},{5,7},{6,7},{0,4},{1,5},{2,6},{3,7}};
   for(const auto&e:edges)addOverlaySegment(project(corners[e[0]]),project(corners[e[1]]),IM_COL32(110,155,190,180),1.2f);
   for(std::size_t i=static_cast<std::size_t>(zone->cameraCount);i<zone->entities.size();++i){
    const auto&entity=zone->entities[i];if(entity.positions.empty())continue;
    std::vector<Projected> path;path.reserve(entity.positions.size());
    for(const auto&p:entity.positions)path.push_back(project({origin.x+float(p.x)/100.0f,origin.y+float(p.y)/100.0f,origin.z+float(p.z)/100.0f}));
    for(std::size_t pi=1;pi<path.size();++pi)addOverlaySegment(path[pi-1],path[pi],IM_COL32(245,190,75,220),1.8f);
    for(const auto&q:path)addOverlayMarker(q,IM_COL32(245,190,75,255),4.0f);
    if(!path.empty()){
     const ImU32 entityColor=IM_COL32(80,220,245,255);
     addOverlayMarker(path.front(),entityColor,6.0f);
     if(zoneEntityDetailsVisible_){
      const char*visualName=zoneEntityVisualNameForEntity(entity);
      std::string goolName="Unknown GOOL";
      // Resolve the GOOL EName directly from the entity's GOOL ID first.
      // Frame-group membership is only a fallback: fruit and bonus-return
      // helpers may not have an animation frame group at all.
      if(entity.hasGoolType){
       for(const auto&goolChunk:nsf_.chunks())if(goolChunk.type==0){
        for(const auto&goolEntry:goolChunk.entries)if(goolEntry.valid&&goolEntry.type==11&&goolEntry.gool.decoded&&goolEntry.gool.id==entity.goolType&&Crash::isValidEid(goolEntry.eid)){goolName=Crash::eidToEName(goolEntry.eid);break;}
        if(goolName!="Unknown GOOL")break;
       }
      }
      if(goolName=="Unknown GOOL"&&visualName&&*visualName){
       const std::uint32_t animationEid=Crash::eNameToEid(visualName);
       for(const auto&goolChunk:nsf_.chunks())if(goolChunk.type==0){
        for(const auto&goolEntry:goolChunk.entries)if(goolEntry.valid&&goolEntry.type==11&&goolEntry.gool.decoded&&goolEntry.gool.frameGroupsDecoded){
         const bool usesAnimation=std::any_of(goolEntry.gool.frameGroups.begin(),goolEntry.gool.frameGroups.end(),[&](const auto&group){return group.eid==animationEid;});
         if(usesAnimation&&Crash::isValidEid(goolEntry.eid)){goolName=Crash::eidToEName(goolEntry.eid);break;}
        }
        if(goolName!="Unknown GOOL")break;
       }
      }
      std::string label=goolName;
      if(visualName&&*visualName)label+=" - "+std::string(visualName);
      if(entity.hasSubtype)label+=" - Subtype : "+std::to_string(entity.subtype);
      entityLabels.emplace_back(path.front(),std::move(label));
     }
    }
   }
   for(int i=0;i+2<zone->cameraCount&&static_cast<std::size_t>(i+2)<zone->entities.size();i+=3){
    const auto&camera=zone->entities[static_cast<std::size_t>(i)];std::vector<Projected> path;path.reserve(camera.positions.size());
    for(const auto&p:camera.positions)path.push_back(project({origin.x+float(p.x)/400.0f,origin.y+float(p.y)/400.0f,origin.z+float(p.z)/400.0f}));
    for(std::size_t pi=1;pi<path.size();++pi)addOverlaySegment(path[pi-1],path[pi],IM_COL32(80,210,130,255),2.0f);
    for(const auto&q:path)addOverlayMarker(q,IM_COL32(235,85,85,255),3.5f);
   }
   for(const auto*neighborEntry:neighborZoneEntries){
    const auto&neighbor=neighborEntry->zone;
    const V3 neighborOrigin{float(neighbor.x)/400.0f,float(neighbor.y)/400.0f,float(neighbor.z)/400.0f};
    const V3 neighborCorners[8]={{neighborOrigin.x,neighborOrigin.y,neighborOrigin.z},{neighborOrigin.x+float(neighbor.width)/400.0f,neighborOrigin.y,neighborOrigin.z},{neighborOrigin.x,neighborOrigin.y,neighborOrigin.z+float(neighbor.depth)/400.0f},{neighborOrigin.x+float(neighbor.width)/400.0f,neighborOrigin.y,neighborOrigin.z+float(neighbor.depth)/400.0f},{neighborOrigin.x,neighborOrigin.y+float(neighbor.height)/400.0f,neighborOrigin.z},{neighborOrigin.x+float(neighbor.width)/400.0f,neighborOrigin.y+float(neighbor.height)/400.0f,neighborOrigin.z},{neighborOrigin.x,neighborOrigin.y+float(neighbor.height)/400.0f,neighborOrigin.z+float(neighbor.depth)/400.0f},{neighborOrigin.x+float(neighbor.width)/400.0f,neighborOrigin.y+float(neighbor.height)/400.0f,neighborOrigin.z+float(neighbor.depth)/400.0f}};
    for(const auto&e:edges)addOverlaySegment(project(neighborCorners[e[0]]),project(neighborCorners[e[1]]),IM_COL32(110,155,190,128),1.0f);
    for(std::size_t i=static_cast<std::size_t>(neighbor.cameraCount);i<neighbor.entities.size();++i){
     const auto&entity=neighbor.entities[i];if(entity.positions.empty())continue;
     std::vector<Projected> path;path.reserve(entity.positions.size());
     for(const auto&p:entity.positions)path.push_back(project({neighborOrigin.x+float(p.x)/100.0f,neighborOrigin.y+float(p.y)/100.0f,neighborOrigin.z+float(p.z)/100.0f}));
     for(std::size_t pi=1;pi<path.size();++pi)addOverlaySegment(path[pi-1],path[pi],IM_COL32(245,190,75,128),1.2f);
     for(const auto&q:path)addOverlayMarker(q,IM_COL32(245,190,75,128),3.0f);
    }
    for(int i=0;i+2<neighbor.cameraCount&&static_cast<std::size_t>(i+2)<neighbor.entities.size();i+=3){
     const auto&camera=neighbor.entities[static_cast<std::size_t>(i)];std::vector<Projected> path;path.reserve(camera.positions.size());
     for(const auto&p:camera.positions)path.push_back(project({neighborOrigin.x+float(p.x)/400.0f,neighborOrigin.y+float(p.y)/400.0f,neighborOrigin.z+float(p.z)/400.0f}));
     for(std::size_t pi=1;pi<path.size();++pi)addOverlaySegment(path[pi-1],path[pi],IM_COL32(80,210,130,128),1.4f);
     for(const auto&q:path)addOverlayMarker(q,IM_COL32(235,85,85,128),2.5f);
    }
   }
  }
  if(editorPreferences.softwareRendering){
   for(const auto&f:faces){
    const int subdivisions=2;
    auto point=[&](float a,float b,float c){return ImVec2(f.p[0].x*a+f.p[1].x*b+f.p[2].x*c,f.p[0].y*a+f.p[1].y*b+f.p[2].y*c);};
    for(int i=0;i<subdivisions;++i)for(int j=0;j<subdivisions-i;++j){
     const float n=float(subdivisions),a=float(i)/n,b=float(j)/n,c=1.0f-a-b;
     const float a1=float(i+1)/n,b1=float(j)/n,c1=1.0f-a1-b1;
     const float a2=float(i)/n,b2=float(j+1)/n,c2=1.0f-a2-b2;
     {const float wa=(c+c1+c2)/3.0f,wb=(a+a1+a2)/3.0f,wc=(b+b1+b2)/3.0f;const ImU32 color=lerpColor(f,wa,wb,wc);if((color>>24)!=0)dl->AddTriangleFilled(point(c,a,b),point(c1,a1,b1),point(c2,a2,b2),color);}
     if(i+j<subdivisions-1){const float a3=float(i+1)/n,b3=float(j+1)/n,c3=1.0f-a3-b3;{const float wa=(c1+c3+c2)/3.0f,wb=(a1+a3+a2)/3.0f,wc=(b1+b3+b2)/3.0f;const ImU32 color=lerpColor(f,wa,wb,wc);if((color>>24)!=0)dl->AddTriangleFilled(point(c1,a1,b1),point(c3,a3,b3),point(c2,a2,b2),color);}}
    }
    ++faceCount;
   }
  }else{
   const auto gpuCpuStart=std::chrono::steady_clock::now();
   std::size_t gpuDrawCalls=0,gpuUploadBytes=0;
   struct GpuVertex{float x,y,z,w,r,g,b,a,u,v;};
   using TextureKey=std::tuple<const std::vector<std::uint8_t>*,int,int,int,int>;
   using BatchKey=std::tuple<bool,TextureKey>;
   struct GpuState{unsigned int program=0,vao=0,vbo=0,framebuffer=0,colorTexture=0,depthBuffer=0;int width=0,height=0;bool ready=false;std::map<TextureKey,unsigned int> textureCache;std::string textureCachePath;};
   static GpuState gpu;
   auto compileShader=[](unsigned int type,const char*source)->unsigned int{
    const unsigned int shader=GL::CreateShader(type);if(!shader)return 0;
    GL::ShaderSource(shader,1,&source,nullptr);GL::CompileShader(shader);int ok=0;GL::GetShaderiv(shader,0x8B81U,&ok);
    if(!ok){GL::DeleteShader(shader);return 0;}return shader;
   };
   if(!gpu.ready){
    static constexpr const char* vertexSource=
     "#version 150\n"
     "in vec4 aPosition;\n"
     "in vec4 aColor;\n"
     "in vec2 aUV;\n"
     "out vec4 vColor;\n"
     "out vec2 vUV;\n"
     "void main(){gl_Position=aPosition;vColor=aColor;vUV=aUV;}\n";
    static constexpr const char* fragmentSource=
     "#version 150\n"
     "in vec4 vColor;in vec2 vUV;out vec4 fragColor;\n"
     "uniform sampler2D uTexture;uniform int uHasTexture;uniform int uBlendMask;uniform int uBlendMode;\n"
     "void main(){if(uHasTexture==0){if(uBlendMask!=3)discard;fragColor=vColor;return;}vec4 texel=texture(uTexture,vUV);if(texel.a<=0.0)discard;bool stp=texel.a<0.999;if(uBlendMask==3){if(stp&&uBlendMode!=3)discard;}else if(uBlendMode!=uBlendMask)discard;float alpha=(uBlendMask==0&&uBlendMode==0&&stp)?0.5:1.0;fragColor=vec4(min(vColor.rgb*texel.rgb*2.0,vec3(1.0)),alpha);}\n";
    const unsigned int vs=compileShader(0x8B31U,vertexSource),fs=compileShader(0x8B30U,fragmentSource);
    if(vs&&fs){
     gpu.program=GL::CreateProgram();GL::AttachShader(gpu.program,vs);GL::AttachShader(gpu.program,fs);GL::BindAttribLocation(gpu.program,0,"aPosition");GL::BindAttribLocation(gpu.program,1,"aColor");GL::BindAttribLocation(gpu.program,2,"aUV");GL::LinkProgram(gpu.program);
     int linked=0;GL::GetProgramiv(gpu.program,0x8B82U,&linked);gpu.ready=linked!=0;
    }
    if(vs)GL::DeleteShader(vs);if(fs)GL::DeleteShader(fs);
    if(gpu.ready){
     GL::GenVertexArrays(1,&gpu.vao);GL::GenBuffers(1,&gpu.vbo);
     GL::BindVertexArray(gpu.vao);GL::BindBuffer(0x8892U,gpu.vbo);
     GL::EnableVertexAttribArray(0);GL::VertexAttribPointer(0,4,0x1406U,0,sizeof(GpuVertex),reinterpret_cast<const void*>(0));
     GL::EnableVertexAttribArray(1);GL::VertexAttribPointer(1,4,0x1406U,0,sizeof(GpuVertex),reinterpret_cast<const void*>(4*sizeof(float)));
     GL::EnableVertexAttribArray(2);GL::VertexAttribPointer(2,2,0x1406U,0,sizeof(GpuVertex),reinterpret_cast<const void*>(8*sizeof(float)));
     GL::BindVertexArray(0);GL::BindBuffer(0x8892U,0);
    }
   }
   bool gpuRendered=false;
   if(gpu.ready){
    const ImGuiIO&renderIo=ImGui::GetIO();
    const int targetWidth=std::max(1,static_cast<int>(std::round(canvasSize.x*renderIo.DisplayFramebufferScale.x)));
    const int targetHeight=std::max(1,static_cast<int>(std::round(canvasSize.y*renderIo.DisplayFramebufferScale.y)));
    int previousFramebuffer=0,previousViewport[4]{},previousTexture=0,previousRenderbuffer=0,previousActiveTexture=0,previousDepthMask=1;
    GL::GetIntegerv(0x8CA6U,&previousFramebuffer);GL::GetIntegerv(0x0BA2U,previousViewport);GL::GetIntegerv(0x0B72U,&previousDepthMask);
    GL::GetIntegerv(0x84E0U,&previousActiveTexture);GL::ActiveTexture(0x84C0U);GL::GetIntegerv(0x8069U,&previousTexture);
    GL::GetIntegerv(0x8CA7U,&previousRenderbuffer);
    const std::string currentTextureSource=nsfPath_.string();
    if(gpu.textureCachePath!=currentTextureSource){
     for(const auto&entry:gpu.textureCache)GL::DeleteTextures(1,&entry.second);
     gpu.textureCache.clear();gpu.textureCachePath=currentTextureSource;
    }
    if(!gpu.framebuffer){GL::GenFramebuffers(1,&gpu.framebuffer);GL::GenTextures(1,&gpu.colorTexture);GL::GenRenderbuffers(1,&gpu.depthBuffer);}
    if(gpu.width!=targetWidth||gpu.height!=targetHeight){
     gpu.width=targetWidth;gpu.height=targetHeight;
     GL::BindTexture(0x0DE1U,gpu.colorTexture);
     GL::TexParameteri(0x0DE1U,0x2801U,0x2601);GL::TexParameteri(0x0DE1U,0x2800U,0x2601);
     GL::TexParameteri(0x0DE1U,0x2802U,0x812F);GL::TexParameteri(0x0DE1U,0x2803U,0x812F);
     GL::TexImage2D(0x0DE1U,0,0x8058,targetWidth,targetHeight,0,0x1908U,0x1401U,nullptr);
     GL::BindRenderbuffer(0x8D41U,gpu.depthBuffer);GL::RenderbufferStorage(0x8D41U,0x81A6U,targetWidth,targetHeight);
     GL::BindFramebuffer(0x8D40U,gpu.framebuffer);
     GL::FramebufferTexture2D(0x8D40U,0x8CE0U,0x0DE1U,gpu.colorTexture,0);
     GL::FramebufferRenderbuffer(0x8D40U,0x8D00U,0x8D41U,gpu.depthBuffer);
    }
    GL::BindFramebuffer(0x8D40U,gpu.framebuffer);
    const bool framebufferReady=GL::CheckFramebufferStatus(0x8D40U)==0x8CD5U;
    if(framebufferReady){
     std::map<BatchKey,std::vector<GpuVertex>> batches;
     auto makeVertices=[&](const Face&face){
      std::vector<GpuVertex> vertices;vertices.reserve(3);
      auto colorChannel=[](ImU32 color,int shift){return float((color>>shift)&255U)/255.0f;};
      for(int i=0;i<3;++i){
       const float x=2.0f*(face.p[i].x-canvasMin.x)/canvasSize.x-1.0f;
       const float y=1.0f-2.0f*(face.p[i].y-canvasMin.y)/canvasSize.y;
       constexpr float nearPlane=0.05f,farPlane=200.0f;
       const float depth=face.p[i].depth;
       const float clipZ=((farPlane+nearPlane)/(farPlane-nearPlane))*depth-(2.0f*farPlane*nearPlane)/(farPlane-nearPlane);
       const ImU32 color=face.colors[i];
       const int textureWidth=1024>>std::clamp(face.colorMode,0,2);
       const float u=face.page?face.uv[i].x/float(textureWidth):0.0f;
       const float v=face.page?face.uv[i].y/128.0f:0.0f;
       vertices.push_back({x*depth,y*depth,clipZ,depth,colorChannel(color,IM_COL32_R_SHIFT),colorChannel(color,IM_COL32_G_SHIFT),colorChannel(color,IM_COL32_B_SHIFT),1.0f,u,v});
      }
      return vertices;
     };
     for(const auto&face:faces){
      const TextureKey textureKey{face.page,face.colorMode,face.clutX,face.clutY,face.blendMode};
      auto&batch=batches[BatchKey{face.sky,textureKey}];auto vertices=makeVertices(face);
      batch.insert(batch.end(),vertices.begin(),vertices.end());
      ++faceCount;
     }
     GL::Viewport(0,0,targetWidth,targetHeight);if(editorPreferences.depthBufferEnabled)GL::Enable(0x0B71U);else GL::Disable(0x0B71U);GL::DepthFunc(0x0201U);
     GL::Enable(0x0BE2U);GL::BlendFuncSeparate(0x0302U,0x0303U,0U,1U);
     GL::ClearColor(0.0f,0.0f,0.0f,1.0f);GL::Clear(0x00004000U|0x00000100U);
     GL::UseProgram(gpu.program);GL::BindVertexArray(gpu.vao);GL::BindBuffer(0x8892U,gpu.vbo);
     GL::Uniform1i(GL::GetUniformLocation(gpu.program,"uTexture"),0);
     const int hasTextureLocation=GL::GetUniformLocation(gpu.program,"uHasTexture");
     const int blendMaskLocation=GL::GetUniformLocation(gpu.program,"uBlendMask");
     const int blendModeLocation=GL::GetUniformLocation(gpu.program,"uBlendMode");
     auto getTexture=[&](const TextureKey&key)->unsigned int{
      const auto*page=std::get<0>(key);if(!page)return 0;
      auto found=gpu.textureCache.find(key);
      if(found!=gpu.textureCache.end())return found->second;
      const int mode=std::clamp(std::get<1>(key),0,2);
      const int clutX=std::clamp(std::get<2>(key),0,15);
      const int clutY=std::clamp(std::get<3>(key),0,127);
      const int blendMode=std::get<4>(key);
      const int width=1024>>mode;
      std::vector<std::uint8_t> rgba(static_cast<std::size_t>(width)*128U*4U,0);
      const auto&bytes=*page;
      auto expand5=[](unsigned value){return (value*255U+15U)/31U;};
      for(int py=0;py<128;++py)for(int px=0;px<width;++px){
       const std::size_t row=static_cast<std::size_t>(py)*512U;
       std::uint16_t raw=0;bool valid=true;
       if(mode==0||mode==1){
        const unsigned index=mode==0?((bytes[row+static_cast<std::size_t>(px/2)]>>((px&1)?4:0))&15U):bytes[row+static_cast<std::size_t>(px)];
        const std::size_t offset=static_cast<std::size_t>(clutY)*512U+static_cast<std::size_t>(clutX*16+static_cast<int>(index))*2U;
        if(offset+1U>=bytes.size())valid=false;else raw=std::uint16_t(bytes[offset])|(std::uint16_t(bytes[offset+1U])<<8);
       }else{
        const std::size_t offset=row+static_cast<std::size_t>(px)*2U;
        if(offset+1U>=bytes.size())valid=false;else raw=std::uint16_t(bytes[offset])|(std::uint16_t(bytes[offset+1U])<<8);
       }
       const std::size_t out=(static_cast<std::size_t>(py)*static_cast<std::size_t>(width)+static_cast<std::size_t>(px))*4U;
       if(!valid){rgba[out]=255;rgba[out+1U]=0;rgba[out+2U]=255;rgba[out+3U]=255;continue;}
       const unsigned red=expand5(raw&31U),green=expand5((raw>>5U)&31U),blue=expand5((raw>>10U)&31U);
       rgba[out]=static_cast<std::uint8_t>(red);rgba[out+1U]=static_cast<std::uint8_t>(green);rgba[out+2U]=static_cast<std::uint8_t>(blue);
       rgba[out+3U]=static_cast<std::uint8_t>((raw&0x7fffU)==0&&(raw&0x8000U)==0?0U:((raw&0x8000U)?128U:255U));
      }
      unsigned int texture=0;GL::GenTextures(1,&texture);GL::BindTexture(0x0DE1U,texture);
      GL::TexParameteri(0x0DE1U,0x2801U,0x2600);GL::TexParameteri(0x0DE1U,0x2800U,0x2600);
      GL::TexParameteri(0x0DE1U,0x2802U,0x812F);GL::TexParameteri(0x0DE1U,0x2803U,0x812F);
      GL::TexImage2D(0x0DE1U,0,0x8058,width,128,0,0x1908U,0x1401U,rgba.data());
      gpu.textureCache.emplace(key,texture);return texture;
     };
     // Match CrashEdit's four PS1 scenery blend passes: solid, trans,
     // subtractive, then additive. Non-solid passes preserve source polygon order.
     GL::BlendEquation(0x8006U);
     GL::BlendFuncSeparate(0x0302U,0x0303U,0U,1U);
     GL::Uniform1i(blendMaskLocation,3);
     for(bool skyPass:{true,false}){
      GL::DepthMask(skyPass?0:1);
      for(const auto&batch:batches){
      if(std::get<0>(batch.first)!=skyPass)continue;
      const auto&textureKey=std::get<1>(batch.first);
      const auto&page=std::get<0>(textureKey);
      const int mode=std::get<4>(textureKey);
      GL::BindTexture(0x0DE1U,getTexture(textureKey));
      GL::Uniform1i(hasTextureLocation,page?1:0);
      GL::Uniform1i(blendModeLocation,mode);
      const auto&vertices=batch.second;
      const std::size_t uploadSize=vertices.size()*sizeof(GpuVertex);gpuUploadBytes+=uploadSize;
      GL::BufferData(0x8892U,static_cast<GL::SizePtr>(uploadSize),vertices.empty()?nullptr:vertices.data(),0x88E8U);
      if(!vertices.empty()){GL::DrawArrays(0x0004U,0,static_cast<int>(vertices.size()));++gpuDrawCalls;}
      }
     }
     auto drawBlendPass=[&](int blendMode,unsigned int equation,unsigned int sourceFactor,unsigned int destinationFactor){
      GL::DepthMask(0);
      GL::BlendEquation(equation);
      GL::BlendFuncSeparate(sourceFactor,destinationFactor,0U,1U);
      GL::Uniform1i(blendMaskLocation,blendMode);
      for(bool skyPass:{true,false})for(const auto&face:faces){
       if(face.sky!=skyPass||!face.page||face.blendMode!=blendMode)continue;
       const TextureKey key{face.page,face.colorMode,face.clutX,face.clutY,face.blendMode};
       GL::BindTexture(0x0DE1U,getTexture(key));
       GL::Uniform1i(hasTextureLocation,1);
       GL::Uniform1i(blendModeLocation,face.blendMode);
       const auto vertices=makeVertices(face);
       const std::size_t uploadSize=vertices.size()*sizeof(GpuVertex);gpuUploadBytes+=uploadSize;
       GL::BufferData(0x8892U,static_cast<GL::SizePtr>(uploadSize),vertices.data(),0x88E8U);
       GL::DrawArrays(0x0004U,0,static_cast<int>(vertices.size()));++gpuDrawCalls;
      }
     };
     drawBlendPass(0,0x8006U,0x0302U,0x0303U); // standard alpha
     drawBlendPass(2,0x800BU,1U,1U);           // reverse subtract
     drawBlendPass(1,0x8006U,1U,1U);           // additive
     // Submit zone guides as camera-space billboards into the existing
     // scenery framebuffer. Their clip-space depth is tested against scenery.
     std::vector<GpuVertex> guideVertices;
     guideVertices.reserve(overlaySegments.size()*6U+overlayMarkers.size()*36U);
     auto guideVertex=[&](float sx,float sy,float depth,ImU32 color){
      const float x=2.0f*(sx-canvasMin.x)/canvasSize.x-1.0f;
      const float y=1.0f-2.0f*(sy-canvasMin.y)/canvasSize.y;
      constexpr float nearPlane=0.05f,farPlane=200.0f;
      const float clipZ=((farPlane+nearPlane)/(farPlane-nearPlane))*depth-(2.0f*farPlane*nearPlane)/(farPlane-nearPlane);
      auto channel=[](ImU32 c,int shift){return float((c>>shift)&255U)/255.0f;};
      return GpuVertex{x*depth,y*depth,clipZ,depth,channel(color,IM_COL32_R_SHIFT),channel(color,IM_COL32_G_SHIFT),channel(color,IM_COL32_B_SHIFT),channel(color,IM_COL32_A_SHIFT),0.0f,0.0f};
     };
     auto addGuideTriangle=[&](const GpuVertex&a,const GpuVertex&b,const GpuVertex&c){guideVertices.push_back(a);guideVertices.push_back(b);guideVertices.push_back(c);};
     for(const auto&line:overlaySegments){
      const float dx=line.b.x-line.a.x,dy=line.b.y-line.a.y,length=std::sqrt(dx*dx+dy*dy);
      if(length<=0.001f)continue;
      const float ox=-dy/length*(line.width*0.5f),oy=dx/length*(line.width*0.5f);
      const auto a=guideVertex(line.a.x+ox,line.a.y+oy,line.a.depth,line.color);
      const auto b=guideVertex(line.a.x-ox,line.a.y-oy,line.a.depth,line.color);
      const auto c=guideVertex(line.b.x+ox,line.b.y+oy,line.b.depth,line.color);
      const auto d=guideVertex(line.b.x-ox,line.b.y-oy,line.b.depth,line.color);
      addGuideTriangle(a,b,c);addGuideTriangle(c,b,d);
     }
     constexpr int markerSteps=12;
     for(const auto&marker:overlayMarkers){
      const auto center=guideVertex(marker.p.x,marker.p.y,marker.p.depth,marker.color);
      for(int step=0;step<markerSteps;++step){
       const float a=float(step)*6.28318530718f/float(markerSteps);
       const float b=float(step+1)*6.28318530718f/float(markerSteps);
       const auto va=guideVertex(marker.p.x+std::cos(a)*marker.radius,marker.p.y+std::sin(a)*marker.radius,marker.p.depth,marker.color);
       const auto vb=guideVertex(marker.p.x+std::cos(b)*marker.radius,marker.p.y+std::sin(b)*marker.radius,marker.p.depth,marker.color);
       addGuideTriangle(center,va,vb);
      }
     }
     if(!guideVertices.empty()){
      GL::DepthFunc(0x0203U);
      GL::DepthMask(0);
      GL::BlendEquation(0x8006U);
      GL::BlendFuncSeparate(0x0302U,0x0303U,0U,1U);
      GL::Uniform1i(blendMaskLocation,3);GL::Uniform1i(hasTextureLocation,0);GL::Uniform1i(blendModeLocation,3);
      const std::size_t guideBytes=guideVertices.size()*sizeof(GpuVertex);gpuUploadBytes+=guideBytes;
      GL::BufferData(0x8892U,static_cast<GL::SizePtr>(guideBytes),guideVertices.data(),0x88E8U);
      GL::DrawArrays(0x0004U,0,static_cast<int>(guideVertices.size()));++gpuDrawCalls;
      GL::DepthMask(1);GL::DepthFunc(0x0201U);
      gpuOverlayRendered=true;
     }
     GL::DepthMask(1);
     GL::BindTexture(0x0DE1U,0);
     GL::BindVertexArray(0);GL::UseProgram(0);GL::Disable(0x0B71U);GL::Enable(0x0BE2U);
     gpuRendered=true;
    }
    GL::DepthMask(static_cast<unsigned char>(previousDepthMask!=0));
    GL::BindFramebuffer(0x8D40U,static_cast<unsigned int>(previousFramebuffer));
    GL::Viewport(previousViewport[0],previousViewport[1],previousViewport[2],previousViewport[3]);
    GL::ActiveTexture(0x84C0U);GL::BindTexture(0x0DE1U,static_cast<unsigned int>(previousTexture));GL::ActiveTexture(static_cast<unsigned int>(previousActiveTexture));
    GL::BindRenderbuffer(0x8D41U,static_cast<unsigned int>(previousRenderbuffer));
    if(gpuRendered)dl->AddImage((ImTextureID)(std::intptr_t)gpu.colorTexture,canvasMin,canvasMax,ImVec2(0,1),ImVec2(1,0));
   }
   if(!gpuRendered){
    for(const auto&f:faces){
     const ImU32 color=lerpColor(f,1.0f/3.0f,1.0f/3.0f,1.0f/3.0f);
     if((color>>24)!=0)dl->AddTriangleFilled(ImVec2(f.p[0].x,f.p[0].y),ImVec2(f.p[1].x,f.p[1].y),ImVec2(f.p[2].x,f.p[2].y),color);
     ++faceCount;
    }
   }
   rendererDiagnostics.gpuSubmitCpuMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-gpuCpuStart).count();
   rendererDiagnostics.gpuDrawCalls=gpuDrawCalls;rendererDiagnostics.gpuUploadBytes=gpuUploadBytes;
   rendererDiagnostics.cachedTextureCount=gpu.textureCache.size();rendererDiagnostics.cachedTextureBytes=0;
   for(const auto&entry:gpu.textureCache){const int mode=std::clamp(std::get<1>(entry.first),0,2);rendererDiagnostics.cachedTextureBytes+=static_cast<std::size_t>(1024>>mode)*128U*4U;}
  }
  // The software renderer (or a failed GPU setup) has no usable depth
  // attachment, so retain a visible 2D guide fallback in those cases.
  if(editorPreferences.softwareRendering||!gpuOverlayRendered){
   for(const auto&line:overlaySegments)dl->AddLine(ImVec2(line.a.x,line.a.y),ImVec2(line.b.x,line.b.y),line.color,line.width);
   for(const auto&marker:overlayMarkers)dl->AddCircleFilled(ImVec2(marker.p.x,marker.p.y),marker.radius,marker.color);
  }
  // CrashEdit-RE uses the original Apple, Life and Mask pickup sprites.
  // Store their exact 32x32 pixel art as palette RLE and upload as nearest-filtered
  // GL textures, matching its distinct world-space pickup scales.
  static unsigned int appleTexture=0,lifeTexture=0,maskTexture=0;
  if(appleTexture==0||lifeTexture==0||maskTexture==0){
   auto decodeBase64=[](const char*encoded){
    std::vector<std::uint8_t> bytes;std::uint32_t accumulator=0;int bits=0;
    auto digit=[](unsigned char c)->int{if(c>='A'&&c<='Z')return int(c-'A');if(c>='a'&&c<='z')return int(c-'a')+26;if(c>='0'&&c<='9')return int(c-'0')+52;if(c=='+')return 62;if(c=='/')return 63;return -1;};
    for(const unsigned char c:std::string_view(encoded)){if(c=='=')break;const int d=digit(c);if(d<0)continue;accumulator=(accumulator<<6U)|static_cast<std::uint32_t>(d);bits+=6;if(bits>=8){bits-=8;bytes.push_back(static_cast<std::uint8_t>((accumulator>>bits)&255U));accumulator&=(bits==0?0U:((1U<<bits)-1U));}}
    return bytes;
   };
   auto uploadPickupTexture=[&](const auto&palette,const char*encoded){
    const auto runs=decodeBase64(encoded);std::array<std::uint8_t,32U*32U*4U>pixels{};std::size_t pixel=0;
    for(std::size_t ri=0;ri+1U<runs.size();ri+=2U){const std::size_t count=runs[ri],colorIndex=runs[ri+1U];if(colorIndex>=palette.size())continue;const auto&color=palette[colorIndex];for(std::size_t n=0;n<count&&pixel<1024U;++n,++pixel)for(std::size_t ch=0;ch<4U;++ch)pixels[pixel*4U+ch]=color[ch];}
    unsigned int texture=0;GL::GenTextures(1,&texture);GL::BindTexture(0x0DE1U,texture);GL::TexParameteri(0x0DE1U,0x2801U,0x2600);GL::TexParameteri(0x0DE1U,0x2800U,0x2600);GL::TexParameteri(0x0DE1U,0x2802U,0x812F);GL::TexParameteri(0x0DE1U,0x2803U,0x812F);GL::PixelStorei(0x0CF5U,1);GL::TexImage2D(0x0DE1U,0,0x1908,32,32,0,0x1908U,0x1401U,pixels.data());return texture;
   };
   static constexpr std::array<std::array<std::uint8_t,4>,6> applePalette{{{{64,64,255,0}},{{0,192,0,255}},{{192,0,0,255}},{{255,64,64,255}},{{255,255,64,255}},{{64,255,64,255}}}};
   static constexpr std::array<std::array<std::uint8_t,4>,3> lifePalette{{{{255,64,255,0}},{{64,64,255,255}},{{255,255,255,255}}}};
   static constexpr std::array<std::array<std::uint8_t,4>,11> maskPalette{{{{255,64,255,0}},{{128,0,0,255}},{{128,128,0,255}},{{0,128,0,255}},{{0,0,128,255}},{{255,64,64,255}},{{255,255,64,255}},{{64,255,64,255}},{{64,64,255,255}},{{189,151,0,255}},{{126,68,0,255}}}};
   int previousActiveTexture=0,previousTexture=0;GL::GetIntegerv(0x84E0U,&previousActiveTexture);GL::ActiveTexture(0x84C0U);GL::GetIntegerv(0x8069U,&previousTexture);
   appleTexture=uploadPickupTexture(applePalette,"jAACAQQAAgEXAAQBAgAEARcAAgEBAAIBAQACARsAAgEcAAYCFwADAgYDAwISAAICDAMCAg8AAQIQAwECDQABAhIDAQIMAAECEgMBAgsAAQITAwEEAQIKAAECEgMCBAECCgABAhEDAwQBAgkAAQIRAwUEAQIIAAECEAMGBAECCAABAg8DBwQBAggAAQIOAwcEAQUBAggAAQINAwcEAgUBAggAAQIMAwcEAwUBAgkAAQIKAwcEAwUBAgoAAQIJAwcEBAUBAgoAAQIIAwcEBQUBAgsAAQIGAwcEBQUBAgwAAQIFAwcEBgUBAg0AAQIDAwcEBgUBAg8AAgIHBAUFAgISAAMCAwQDBQMCFwAGAg0A");
   lifeTexture=uploadPickupTexture(lifePalette,"bgAEARsAAgECAgEBGgACAQMCAQEZAAIBBAIBARkAAQEFAgEBGQABAQICAQECAgEBGQAEAQICAQEcAAEBAgIBARgABQECAgUBFAABAQoCAQEUAAEBCgIBARQADAEuAAQBBAAQAQgAAQECAgEBBAABAQICAgEKAgEBCAABAQICAQEEAAEBAgICAQoCAQEIAAEBAgIBAQQAAQECAgIBAgIGAQICAQEIAAEBAgIBAQQAAQECAgIBAgIBAQQAAQECAgEBCAABAQICAQEEAAEBAgICAQICBgECAgEBCAABAQICAQEEAAEBAgICAQoCAQEIAAEBAgIBAQQAAQECAgIBCgIBAQgAAQECAgEBBAABAQICAgECAgkBCAABAQICBgECAgIBAgIBARAAAQEKAgIBAgIBARAAAQEKAgIBAgIBARAAEAFsAA==");
   maskTexture=uploadPickupTexture(maskPalette,"6QACAQIAAgICAAIDAgACBBEAAQECBQEBAQICBgECAQMCBwEDAQQCCAEEEAABAQIFAQEBAgIGAQIBAwIHAQMBBAIIAQQQAAEBAgUBAQECAgYBAgEDAgcBAwEEAggBBBEAAgECCQICAgkCAwIJAgQSAAEKDAkBChIAAQoCCQIKBAkCCgIJAQoSAAEKAgkCCgQJAgoCCQEKEgABCgwJAQoTAAEKBAkBCgUJAQoUAAEKAwkBCgYJAQoUAAEKAwkDCgQJAQoUAAEKCgkBChUAAQoICQEKFgABCgEJBgoBCQEKFgABCggJAQoWAAEKCAkBChcACArsAA==");
   GL::BindTexture(0x0DE1U,static_cast<unsigned int>(previousTexture));GL::ActiveTexture(static_cast<unsigned int>(previousActiveTexture));
  }
  for(const auto&pickup:wumpaFruitMarkers){
   const auto&p=pickup.p;if(p.depth<=0.05f||p.x<canvasMin.x||p.x>canvasMax.x||p.y<canvasMin.y||p.y>canvasMax.y)continue;
   const bool apple=pickup.subtype==16;
   const float pickupFocal=canvasSize.y*0.5f/std::tan(0.785398163f*0.5f);
   const float width=(apple?0.675f:1.8f)*pickupFocal/p.depth;
   const float height=(apple?0.84375f:1.125f)*pickupFocal/p.depth;const unsigned int texture=apple?appleTexture:(pickup.subtype==5?lifeTexture:maskTexture);
   const ImVec2 imageMin(p.x-width*0.5f,p.y-height*0.5f),imageMax(p.x+width*0.5f,p.y+height*0.5f);
   dl->AddImage((ImTextureID)(std::intptr_t)texture,imageMin,imageMax,ImVec2(0,0),ImVec2(1,1));
  }
  for(const auto&entityLabel:entityLabels){
   const auto&p=entityLabel.first;
   if(p.depth<=0.05f||p.x<canvasMin.x||p.x>canvasMax.x||p.y<canvasMin.y||p.y>canvasMax.y)continue;
   const float labelFontSize=ImGui::GetFontSize()*1.15f;
   const ImVec2 textPos(p.x+8.0f,p.y-10.0f);
   float wrapWidth=std::max(24.0f,canvasMax.x-textPos.x-8.0f);
   float clipBottom=canvasMax.y;
   for(const auto&otherLabel:entityLabels){
    const auto&other=otherLabel.first;
    if(&otherLabel==&entityLabel||other.depth<=0.05f)continue;
    if(other.x>p.x&&std::abs(other.y-p.y)<=labelFontSize*2.0f)
     wrapWidth=std::min(wrapWidth,std::max(24.0f,other.x-textPos.x-12.0f));
    // Keep a label from extending down across the next entity marker in its
    // immediate column. The text is clipped, not allowed to cover that entity.
    if(other.y>textPos.y+labelFontSize&&other.x>=p.x-24.0f&&other.x<=textPos.x+wrapWidth+24.0f)
     clipBottom=std::min(clipBottom,other.y-7.0f);
   }
   wrapWidth=std::max(24.0f,wrapWidth);
   const ImVec2 textSize=ImGui::GetFont()->CalcTextSizeA(labelFontSize,wrapWidth,wrapWidth,entityLabel.second.c_str());
   const float visibleHeight=std::max(0.0f,std::min(textSize.y,clipBottom-textPos.y));
   if(visibleHeight<=0.0f)continue;
   const ImVec2 clipMin(textPos.x-4.0f,textPos.y-3.0f),clipMax(textPos.x+wrapWidth+4.0f,textPos.y+visibleHeight+3.0f);
   dl->PushClipRect(clipMin,clipMax,true);
   const float backgroundRight=std::min(clipMax.x,textPos.x+std::min(textSize.x,wrapWidth)+4.0f);
   dl->AddRectFilled(clipMin,ImVec2(backgroundRight,std::min(clipMax.y,textPos.y+visibleHeight+3.0f)),IM_COL32(0,0,0,230));
   dl->AddText(ImGui::GetFont(),labelFontSize,textPos,IM_COL32(80,255,110,255),entityLabel.second.c_str(),nullptr,wrapWidth);
   dl->PopClipRect();
  }
  char stats[384];std::snprintf(stats,sizeof(stats),"Scenery: %zu | Vertices: %zu | Faces: %zu | Textured: %zu | TPAG OK: %zu | Missing: %zu | Distance: %.2f",sceneryCount,vertexCount,faceCount,texturedFaceCount,resolvedTexturePageCount,missingTexturePageCount,sceneDistance_);
  char performanceStats[384];std::snprintf(performanceStats,sizeof(performanceStats),"CPU scene build: %.2f ms | GPU submit (CPU): %.2f ms | Draw calls: %zu | Upload: %.1f KiB | Texture cache: %zu (%.2f MiB)",rendererDiagnostics.sceneBuildMs,rendererDiagnostics.gpuSubmitCpuMs,rendererDiagnostics.gpuDrawCalls,double(rendererDiagnostics.gpuUploadBytes)/1024.0,rendererDiagnostics.cachedTextureCount,double(rendererDiagnostics.cachedTextureBytes)/(1024.0*1024.0));
  const char* resourceLabel=zoneEntry?Crash::eidToEName(zoneEntry->eid).c_str():(sceneryEntry?Crash::eidToEName(sceneryEntry->eid).c_str():"No scenery selected");
  dl->AddText(ImVec2(canvasMin.x+44,canvasMin.y+14),IM_COL32(230,235,242,255),resourceLabel);
  dl->AddText(ImVec2(canvasMin.x+12,canvasMax.y-(editorPreferences.rendererDiagnosticsVisible?40.0f:22.0f)),IM_COL32(180,194,210,255),stats);
  if(editorPreferences.rendererDiagnosticsVisible)dl->AddText(ImVec2(canvasMin.x+12,canvasMax.y-22),IM_COL32(145,190,210,255),performanceStats);
  if(faceCount==0)dl->AddText(ImVec2(canvasMin.x+16,canvasMin.y+34),IM_COL32(245,190,105,255),"No visible scenery faces at this camera position");
 }
 dl->PopClipRect();
 // Keep the zone viewer legend inside the canvas, with each control on its
 // own right-aligned line. Use ASCII separators for font compatibility.
 const char*viewerHelpLines[]={
  "Left Mouse - Orbit camera",
  "Right Mouse - Pan camera",
  "Mouse Wheel - Zoom camera",
  "W / A / S / D - Move camera relative to view",
  "Shift + W / A / S / D - Move camera along world axes",
  "R - Reset camera",
  "T - Toggle Zone textures",
  "M - Toggle object animations",
  "P - Play / pause object animations",
  "I - Toggle animation interpolation",
  "L - Toggle entity details",
  "Top-left button - Viewport settings"
 };
 ImDrawList*toolbarDraw=ImGui::GetWindowDrawList();
 const float helpRight=canvasMax.x-12.0f;
 float helpY=canvasMin.y+10.0f;
 const float helpLineHeight=ImGui::GetTextLineHeightWithSpacing();
 const ImU32 helpColor=IM_COL32(220,226,236,225);
 for(const char*line:viewerHelpLines){
  const ImVec2 lineSize=ImGui::CalcTextSize(line);
  toolbarDraw->AddText(ImVec2(helpRight-lineSize.x,helpY),helpColor,line);
  helpY+=helpLineHeight;
 }
 // Draw the toolbar last so scene geometry and status labels cannot cover it.
 toolbarDraw->AddRectFilled(toolbarMin,toolbarMax,ImGui::GetColorU32(toolbarHovered?ImGuiCol_ButtonHovered:ImGuiCol_Button),4.0f);
 const ImVec2 iconCenter((toolbarMin.x+toolbarMax.x)*0.5f,(toolbarMin.y+toolbarMax.y)*0.5f);
 const ImU32 iconColor=ImGui::GetColorU32(ImGuiCol_Text);
 for(int dot=-1;dot<=1;++dot)toolbarDraw->AddCircleFilled(ImVec2(iconCenter.x+float(dot)*5.0f,iconCenter.y),1.6f,iconColor);
 drawCameraExtrasSelector();
 ImGui::End();
}
void EditorUI::drawTextureViewer(){
 if(!textureViewer_)return;
 const float uiScale=ImGui::GetIO().FontGlobalScale;
 ImGui::Begin("Texture Viewer",&textureViewer_);
 const Crash::NsfChunk* page=nullptr;
 if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&candidate=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(candidate.type==1&&candidate.bytes.size()>=65536)page=&candidate;
 }
 if(!page){ImGui::TextDisabled("Select a type-1 Texture Chunk in Resource Hierarchy to inspect its 512 x 128 texture page.");ImGui::End();return;}
 const std::uint32_t eid=page->bytes.size()>=8?std::uint32_t(page->bytes[4])|(std::uint32_t(page->bytes[5])<<8)|(std::uint32_t(page->bytes[6])<<16)|(std::uint32_t(page->bytes[7])<<24):0U;
 ImGui::Text("Texture Page %s | Chunk %d | 64 KiB",Crash::eidToEName(eid).c_str(),selectedChunk_);
 if(ImGui::BeginTabBar("TextureFormatTabs")){
  if(ImGui::BeginTabItem("Crash 1")){textureFormat_=0;ImGui::EndTabItem();}
  if(ImGui::BeginTabItem("Crash 2 / 3")){textureFormat_=1;ImGui::EndTabItem();}
  ImGui::EndTabBar();
 }
 const char*modeNames[]={"4-bit indexed","8-bit indexed","16-bit direct"};
 ImGui::TextUnformatted("Color mode");ImGui::SameLine();ImGui::SetNextItemWidth(150.0f*uiScale);ImGui::Combo("##ColorMode",&textureColorMode_,modeNames,3);
 const char*blendNames[]={"Semi-transparent bit","Opaque"};
 ImGui::SameLine();ImGui::TextUnformatted("Blend mode");ImGui::SameLine();ImGui::SetNextItemWidth(150.0f*uiScale);ImGui::Combo("##BlendMode",&textureBlendMode_,blendNames,2);
 auto labeledInt=[uiScale](const char*label,const char*id,int*value){ImGui::TextUnformatted(label);ImGui::SameLine();ImGui::SetNextItemWidth(80.0f*uiScale);ImGui::InputInt(id,value);};
 labeledInt("X","##TextureX",&textureX_);ImGui::SameLine();labeledInt("Y","##TextureY",&textureY_);ImGui::SameLine();labeledInt("Width","##TextureWidth",&textureW_);ImGui::SameLine();labeledInt("Height","##TextureHeight",&textureH_);
 labeledInt("CLUT X","##ClutX",&textureClutX_);ImGui::SameLine();labeledInt("CLUT Y","##ClutY",&textureClutY_);ImGui::SameLine();ImGui::TextUnformatted("Zoom");ImGui::SameLine();ImGui::SetNextItemWidth(120.0f*uiScale);ImGui::SliderFloat("##TextureZoom",&textureZoom_,0.5f,3.0f,"%.1fx");
 const int imageWidth=textureColorMode_==0?1024:(textureColorMode_==1?512:256);
 constexpr int imageHeight=128;
 textureX_=std::clamp(textureX_,0,textureFormat_==0?127:imageWidth-1);
 textureY_=std::clamp(textureY_,0,textureFormat_==0?31:imageHeight-1);
 textureClutX_=std::clamp(textureClutX_,0,15);textureClutY_=std::clamp(textureClutY_,0,127);
 const int scaleX=textureFormat_==0?(8>>textureColorMode_):1;
 // Size is independent of position. Moving the rectangle must never
 // silently reduce its dimensions near a page edge.
 textureW_=std::clamp(textureW_,1,imageWidth);
 textureH_=std::clamp(textureH_,1,imageHeight);
 ImGui::BeginChild("TexturePageCanvas",ImVec2(0,0),true,ImGuiWindowFlags_HorizontalScrollbar);
 const ImVec2 origin=ImGui::GetCursorScreenPos();
 const ImVec2 imageSize(float(imageWidth)*textureZoom_,float(imageHeight)*textureZoom_);
 // The invisible item owns mouse capture and reserves the full image area.
 // Render the image and selection after it so later widgets cannot cover the overlay.
 ImGui::InvisibleButton("TextureSelection",imageSize,ImGuiButtonFlags_MouseButtonLeft);
 const bool imageHovered=ImGui::IsItemHovered();
 auto expand5=[](unsigned v){return static_cast<unsigned char>((v*255U+15U)/31U);};
 auto read16=[&](std::size_t offset){return std::uint16_t(page->bytes[offset])|(std::uint16_t(page->bytes[offset+1])<<8);};
 auto convert5551=[&](std::uint16_t raw){const unsigned r=expand5(raw&31U),g=expand5((raw>>5)&31U),b=expand5((raw>>10)&31U);const bool bit=(raw&0x8000U)!=0;unsigned a=255U;if(textureBlendMode_==0&&bit)a=127U;else if(textureBlendMode_==0&&r+g+b==0)a=0U;return IM_COL32(r,g,b,a);};
 std::vector<ImU32> palette;
 if(textureColorMode_==0||textureColorMode_==1){
  const int count=textureColorMode_==0?16:256;palette.resize(static_cast<std::size_t>(count));
  for(int i=0;i<count;++i){const std::size_t offset=static_cast<std::size_t>(textureClutY_)*512U+static_cast<std::size_t>((textureColorMode_==0?textureClutX_*16:0)+i)*2U;if(offset+1U<page->bytes.size())palette[static_cast<std::size_t>(i)]=convert5551(read16(offset));}
 }
 ImDrawList*draw=ImGui::GetWindowDrawList();
 draw->PushClipRect(origin,ImVec2(origin.x+imageSize.x,origin.y+imageSize.y),true);
 for(int y=0;y<imageHeight;++y){
  for(int x=0;x<imageWidth;++x){
   ImU32 color=IM_COL32(255,0,255,255);const std::size_t row=static_cast<std::size_t>(y)*512U;
   if(textureColorMode_==0){const unsigned packed=page->bytes[row+static_cast<std::size_t>(x/2)];const unsigned index=(packed>>((x&1)?4:0))&15U;color=palette[index];}
   else if(textureColorMode_==1){const unsigned index=page->bytes[row+static_cast<std::size_t>(x)];color=palette[index];}
   else{const std::size_t offset=row+static_cast<std::size_t>(x)*2U;if(offset+1U<page->bytes.size())color=convert5551(read16(offset));}
   const ImVec2 p0(origin.x+float(x)*textureZoom_,origin.y+float(y)*textureZoom_);
   draw->AddRectFilled(p0,ImVec2(p0.x+textureZoom_,p0.y+textureZoom_),color);
  }
 }
 // A single click moves the existing selection rectangle. Width and height
 // remain controlled by the numeric fields; dragging does not resize it.
 if(imageHovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)){
  const ImVec2 mouse=ImGui::GetIO().MousePos;
  const int px=std::clamp(static_cast<int>((mouse.x-origin.x)/textureZoom_),0,imageWidth-1);
  const int py=std::clamp(static_cast<int>((mouse.y-origin.y)/textureZoom_),0,imageHeight-1);
  // Place the selection center under the cursor, then constrain its
  // top-left corner so the full rectangle stays within the texture page.
  const int left=std::clamp(px-textureW_/2,0,imageWidth-textureW_);
  const int top=std::clamp(py-textureH_/2,0,imageHeight-textureH_);
  if(textureFormat_==0){textureX_=left/scaleX;textureY_=top/4;}
  else{textureX_=left;textureY_=top;}
 }
 // Recalculate from the final controls every frame. This keeps the dim mask
 // and border persistent after any unrelated UI interaction.
 const int finalX=textureFormat_==0?textureX_*scaleX:textureX_;
 const int finalY=textureFormat_==0?textureY_*4:textureY_;
 const int finalW=textureW_;
 const int finalH=textureH_;
 const ImVec2 r0(origin.x+float(finalX)*textureZoom_,origin.y+float(finalY)*textureZoom_);
 const ImVec2 r1(r0.x+float(finalW)*textureZoom_,r0.y+float(finalH)*textureZoom_);
 const ImU32 dim=IM_COL32(0,0,0,127);
 draw->AddRectFilled(origin,ImVec2(origin.x+imageSize.x,r0.y),dim);
 draw->AddRectFilled(ImVec2(origin.x,r0.y),ImVec2(r0.x,r1.y),dim);
 draw->AddRectFilled(ImVec2(r1.x,r0.y),ImVec2(origin.x+imageSize.x,r1.y),dim);
 draw->AddRectFilled(ImVec2(origin.x,r1.y),ImVec2(origin.x+imageSize.x,origin.y+imageSize.y),dim);
 draw->AddRect(r0,r1,IM_COL32(0,0,0,255),0.0f,0,3.0f);
 draw->AddRect(ImVec2(r0.x+2,r0.y+2),ImVec2(r1.x-2,r1.y-2),IM_COL32(255,255,255,255),0.0f,0,1.0f);
 draw->PopClipRect();
 ImGui::EndChild();ImGui::End();
}
void EditorUI::drawClutEditor(){
 if(!clutEditor_)return;
 const float uiScale=ImGui::GetIO().FontGlobalScale;
 ImGui::Begin("CLUT",&clutEditor_);
 const Crash::NsfChunk* page=nullptr;
 if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&candidate=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(candidate.type==1&&candidate.bytes.size()>=65536)page=&candidate;
 }
 if(!page){ImGui::TextDisabled("Select a type-1 Texture Chunk to inspect its CLUT palette.");ImGui::End();return;}
 ImGui::Text("Palette from texture page chunk %d",selectedChunk_);
 ImGui::TextUnformatted("CLUT Y");ImGui::SameLine();ImGui::SetNextItemWidth(120.0f*uiScale);ImGui::SliderInt("##ClutEditorY",&textureClutY_,0,127);
 const int count=textureColorMode_==0?16:(textureColorMode_==1?256:0);
 if(count==0){ImGui::TextDisabled("16-bit direct color has no CLUT.");ImGui::End();return;}
 textureClutY_=std::clamp(textureClutY_,0,127);
 auto expand5=[](unsigned v){return static_cast<unsigned char>((v*255U+15U)/31U);};
 ImGui::TextDisabled(textureColorMode_==0?"4-bit: each column is a separate CLUT X (16 colors per CLUT).":"8-bit: CLUT X is unused; the 256-entry palette is shown as a 16 x 16 grid.");
 if(ImGui::BeginTable("ClutPaletteGrid",16,ImGuiTableFlags_Borders|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,0),1200.0f)){
  for(int x=0;x<16;++x){ImGui::TableSetupColumn(("X "+std::to_string(x)).c_str(),ImGuiTableColumnFlags_WidthFixed,22.0f*uiScale);}
  ImGui::TableHeadersRow();
  for(int row=0;row<16;++row){
   ImGui::TableNextRow();
   for(int col=0;col<16;++col){
    ImGui::TableSetColumnIndex(col);
    const int paletteIndex=textureColorMode_==0?row:(row*16+col);
    const int clutX=textureColorMode_==0?col:0;
    const int entry=textureColorMode_==0?(clutX*16+row):paletteIndex;
    const std::size_t offset=static_cast<std::size_t>(textureClutY_)*512U+static_cast<std::size_t>(entry*2);
    if(offset+1U>=page->bytes.size())continue;
    const std::uint16_t raw=std::uint16_t(page->bytes[offset])|(std::uint16_t(page->bytes[offset+1])<<8);
    const ImU32 color=IM_COL32(expand5(raw&31U),expand5((raw>>5)&31U),expand5((raw>>10)&31U),255);
    ImGui::PushID(row*16+col);
    ImGui::ColorButton("##Color",ImGui::ColorConvertU32ToFloat4(color),ImGuiColorEditFlags_NoTooltip|ImGuiColorEditFlags_NoDragDrop,ImVec2(20.0f*uiScale,20.0f*uiScale));
    ImGui::PopID();
   }
  }
  ImGui::EndTable();
 }
 ImGui::TextDisabled("Palette entries are displayed read-only.");
 ImGui::End();
}

void EditorUI::drawSpawnPointsEditor(){
 if(!spawnPointsEditor_||!nsdValid_)return;
 // Do not force a dock ID here: users must be free to move this tab anywhere.
 ImGui::Begin("Spawn Points",&spawnPointsEditor_);
 ImGui::Text("Level ID");
 ImGui::SameLine();
 ImGui::SetNextItemWidth(90.0f);
 ImGui::InputScalar("##SpawnLevelID",ImGuiDataType_S32,&nsd_.id,nullptr,nullptr,"%02X",ImGuiInputTextFlags_CharsHexadecimal);
 ImGui::SameLine();ImGui::Text("Entity Count: %d",nsd_.entityCount);
 ImGui::Separator();
 const bool hasSelection=selectedSpawn_>=0&&static_cast<std::size_t>(selectedSpawn_)<nsd_.spawns.size();
 if(ImGui::Button("Append")){
  nsd_.spawns.push_back(Crash::NsdSpawnPoint{});
  selectedSpawn_=static_cast<int>(nsd_.spawns.size()-1);
 }
 ImGui::SameLine();
 ImGui::BeginDisabled(!hasSelection);
 if(ImGui::Button("Delete")){
  if(nsd_.spawns.size()<=1){status_="At least one spawn point must remain.";Diagnostics::log(DiagnosticLevel::Warning,status_);}else{
  nsd_.spawns.erase(nsd_.spawns.begin()+selectedSpawn_);
  selectedSpawn_=nsd_.spawns.empty()?-1:std::min(selectedSpawn_,static_cast<int>(nsd_.spawns.size())-1);
  }
 }
 ImGui::SameLine();
 if(ImGui::Button("Copy")){
  const auto&p=nsd_.spawns[static_cast<std::size_t>(selectedSpawn_)];char hex[49];
  std::snprintf(hex,sizeof(hex),"%08X%08X%08X%08X%08X%08X",static_cast<std::uint32_t>(p.zoneEid),static_cast<std::uint32_t>(p.camera),static_cast<std::uint32_t>(p.point),static_cast<std::uint32_t>(p.x),static_cast<std::uint32_t>(p.y),static_cast<std::uint32_t>(p.z));
  ImGui::SetClipboardText(hex);
 }
 ImGui::SameLine();
 if(ImGui::Button("Paste")){
  const char*clip=ImGui::GetClipboardText();unsigned z=0,cam=0,pt=0,x=0,y=0,zz=0;
  if(clip&&std::sscanf(clip,"%8x%8x%8x%8x%8x%8x",&z,&cam,&pt,&x,&y,&zz)==6){
   auto&p=nsd_.spawns[static_cast<std::size_t>(selectedSpawn_)];
   p={static_cast<std::int32_t>(z),static_cast<std::int32_t>(cam),static_cast<std::int32_t>(pt),static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),static_cast<std::int32_t>(zz)};
  }else status_="Clipboard does not contain a 24-byte spawn-point structure.";
 }
 ImGui::EndDisabled();
 ImGui::SameLine();
 static int targetSpawnEntityId=0;
 ImGui::TextUnformatted("Object ID");ImGui::SameLine();ImGui::SetNextItemWidth(100.0f);ImGui::InputInt("##SpawnEntityID",&targetSpawnEntityId);
 ImGui::SameLine();
 ImGui::BeginDisabled(!hasSelection);
 if(ImGui::Button("Get Spawn")){
  bool found=false;
  for(const auto&chunk:nsf_.chunks())for(const auto&entry:chunk.entries)if(entry.valid&&entry.type==7&&entry.zone.decoded)for(const auto&entity:entry.zone.entities)if(entity.hasId&&entity.id==targetSpawnEntityId&&!entity.positions.empty()){
   auto&p=nsd_.spawns[static_cast<std::size_t>(selectedSpawn_)];p.zoneEid=static_cast<std::int32_t>(entry.eid);p.point=0;p.x=(entry.zone.x+4*entity.positions[0].x)<<8;p.y=(entry.zone.y+4*entity.positions[0].y)<<8;p.z=(entry.zone.z+4*entity.positions[0].z)<<8;found=true;break;
  }
  if(!found)status_="Entity ID was not found in a decoded NSF zone.";
 }
 ImGui::EndDisabled();
 ImGui::SameLine();
 ImGui::BeginDisabled(nsd_.goolMap.empty());if(ImGui::Button("GOOL Map"))nsdGoolMapWindow_=true;ImGui::EndDisabled();ImGui::SameLine();
 if(ImGui::Button("Reload")){
  Crash::NsdFile reloaded;std::string error;
  if(reloaded.load(nsdPath_,nsdVariant(gameVersion_),error)){nsd_=std::move(reloaded);selectedSpawn_=-1;status_="NSD reloaded from disk.";}
  else status_="NSD reload failed: "+error;
 }
 if(ImGui::BeginTable("SpawnPointTableV2",6,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,0))){
  ImGui::TableSetupColumn("Zone EID",ImGuiTableColumnFlags_WidthFixed,190.0f);ImGui::TableSetupColumn("Camera",ImGuiTableColumnFlags_WidthFixed,75.0f);ImGui::TableSetupColumn("Point",ImGuiTableColumnFlags_WidthFixed,75.0f);ImGui::TableSetupColumn("X",ImGuiTableColumnFlags_WidthFixed,130.0f);ImGui::TableSetupColumn("Y",ImGuiTableColumnFlags_WidthFixed,130.0f);ImGui::TableSetupColumn("Z",ImGuiTableColumnFlags_WidthFixed,130.0f);ImGui::TableHeadersRow();
  for(std::size_t i=0;i<nsd_.spawns.size();++i){
   auto&p=nsd_.spawns[i];ImGui::PushID(static_cast<int>(i));ImGui::TableNextRow();
   ImGui::TableSetColumnIndex(0);
    const auto currentZoneEid=static_cast<std::uint32_t>(p.zoneEid);
   const auto eidName=Crash::eidToEName(currentZoneEid);
   std::string zonePreview=Crash::isValidEid(currentZoneEid)?eidName:"Unknown EID";
   if(!Crash::isValidEid(currentZoneEid)){char unknown[16];std::snprintf(unknown,sizeof(unknown)," (%08X)",currentZoneEid);zonePreview+=unknown;}
   ImGui::SetNextItemWidth(-FLT_MIN);
   if(ImGui::BeginCombo("##ZoneEID",zonePreview.c_str())){
    selectedSpawn_=static_cast<int>(i);
    for(const auto&zoneChunk:nsf_.chunks())if(zoneChunk.type==0)for(const auto&zoneEntry:zoneChunk.entries)if(zoneEntry.valid&&zoneEntry.type==7){
     char zoneHex[9];std::snprintf(zoneHex,sizeof(zoneHex),"%08X",zoneEntry.eid);
     const std::string option=Crash::eidToEName(zoneEntry.eid)+" ("+zoneHex+")";
     const bool isCurrent=currentZoneEid==zoneEntry.eid;
     if(ImGui::Selectable(option.c_str(),isCurrent))p.zoneEid=static_cast<std::int32_t>(zoneEntry.eid);
     if(isCurrent)ImGui::SetItemDefaultFocus();
    }
    ImGui::EndCombo();
   }
   if(ImGui::BeginDragDropSource()){
    const int from=static_cast<int>(i);ImGui::SetDragDropPayload("NSD_SPAWN_ROW",&from,sizeof(from));ImGui::Text("Move spawn point %zu",i);ImGui::EndDragDropSource();
   }
   if(ImGui::BeginDragDropTarget()){
    if(const ImGuiPayload*payload=ImGui::AcceptDragDropPayload("NSD_SPAWN_ROW")){
     const int from=*static_cast<const int*>(payload->Data);
     if(from>=0&&static_cast<std::size_t>(from)<nsd_.spawns.size()&&from!=static_cast<int>(i)){
      auto first=nsd_.spawns.begin();
      if(from<static_cast<int>(i))std::rotate(first+from,first+from+1,first+static_cast<std::ptrdiff_t>(i+1));
      else std::rotate(first+static_cast<std::ptrdiff_t>(i),first+from,first+from+1);
      selectedSpawn_=static_cast<int>(i);
     }
    }
    ImGui::EndDragDropTarget();
   }
   ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-FLT_MIN);ImGui::InputInt("##Camera",&p.camera);
   ImGui::TableSetColumnIndex(2);ImGui::SetNextItemWidth(-FLT_MIN);ImGui::InputInt("##Point",&p.point);
   std::int32_t*coords[]={&p.x,&p.y,&p.z};
   for(int col=0;col<3;++col){ImGui::TableSetColumnIndex(3+col);ImGui::SetNextItemWidth(-FLT_MIN);char id[16];std::snprintf(id,sizeof(id),"##Coord%d",col);ImGui::InputScalar(id,ImGuiDataType_S32,coords[col],nullptr,nullptr,"%08X",ImGuiInputTextFlags_CharsHexadecimal);}
   ImGui::PopID();
  }
  ImGui::EndTable();
 }
 ImGui::TextDisabled("Spawn point changes are included when you save the level (Ctrl+S).");
 ImGui::End();
}


void EditorUI::drawNsdGoolMap(){
 if(!nsdGoolMapWindow_||!nsdValid_)return;
 const ImGuiViewport*viewport=ImGui::GetMainViewport();
 const ImVec2 maxWindowSize(viewport->WorkSize.x*0.95f,viewport->WorkSize.y*0.90f);
 ImGui::SetNextWindowSize(ImVec2(900.0f,560.0f),ImGuiCond_FirstUseEver);
 ImGui::SetNextWindowSizeConstraints(ImVec2(480.0f,280.0f),maxWindowSize);
 if(!ImGui::Begin("NSD GOOL Map",&nsdGoolMapWindow_)){ImGui::End();return;}
 ImGui::Text("GOOL map entries: %zu",nsd_.goolMap.size());
 ImGui::Separator();
 if(ImGui::BeginTable("NsdGoolMapTableV2",3,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,0),900.0f)){
  ImGui::TableSetupColumn("Index",ImGuiTableColumnFlags_WidthFixed,55.0f);
  ImGui::TableSetupColumn("GOOL EID",ImGuiTableColumnFlags_WidthFixed,230.0f);
  ImGui::TableSetupColumn("NSF entry",ImGuiTableColumnFlags_WidthFixed,115.0f);
  ImGui::TableHeadersRow();
  for(std::size_t i=0;i<nsd_.goolMap.size();++i){
   const auto eid=static_cast<std::uint32_t>(nsd_.goolMap[i]);
   const auto name=Crash::eidToEName(eid);
   int matchChunk=-1,matchEntry=-1;
   for(std::size_t ci=0;ci<nsf_.chunks().size()&&matchChunk<0;++ci){
    const auto&chunk=nsf_.chunks()[ci];if(chunk.type!=0)continue;
    for(std::size_t ei=0;ei<chunk.entries.size();++ei){const auto&entry=chunk.entries[ei];if(entry.valid&&entry.type==11&&entry.eid==eid){matchChunk=static_cast<int>(ci);matchEntry=static_cast<int>(ei);break;}}
   }
   ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%02zu",i);
   ImGui::TableSetColumnIndex(1);ImGui::Text("%s (%08X)",name.c_str(),eid);
   ImGui::TableSetColumnIndex(2);
   if(matchChunk>=0){
    ImGui::PushID(static_cast<int>(i));
    if(ImGui::SmallButton("Open GOOL")){
     selectedChunk_=matchChunk;selectedEntry_=matchEntry;selectedEntity_=-1;selectedSpawn_=-1;openSelectedHierarchy_=true;
     status_="Opened GOOL map entry "+name+".";
    }
    ImGui::PopID();
   }else ImGui::TextDisabled("Not in NSF");
  }
  ImGui::EndTable();
 }
 ImGui::End();
}


void EditorUI::drawSearchWindow(){
 if(!searchWindow_)return;
 if(!nsfValid_){searchWindow_=false;return;}
 ImGui::SetNextWindowSize(ImVec2(680.0f,520.0f),ImGuiCond_FirstUseEver);
 if(!ImGui::Begin("Search Entries",&searchWindow_)){ImGui::End();return;}
 ImGui::TextDisabled("Find an NSF entry and jump directly to it in the Resource Hierarchy.");
 auto entryTypeLabel=[](std::uint32_t type){
  if(type==1)return std::string("Animation (1)");
  if(type==2)return std::string("Model (2)");
  if(type==7)return std::string("Zone (7)");
  if(type==3)return std::string("Scenery (3)");
  if(type==11)return std::string("GOOL (11)");
  return std::string("Entry type ")+std::to_string(type);
 };
 std::vector<std::uint32_t> availableTypes;
 for(const auto&chunk:nsf_.chunks())if(chunk.type==0&&chunk.entryTableValid)
  for(const auto&entry:chunk.entries)if(entry.valid&&std::find(availableTypes.begin(),availableTypes.end(),entry.type)==availableTypes.end())availableTypes.push_back(entry.type);
 std::sort(availableTypes.begin(),availableTypes.end());
 bool hasTextureChunks=false;
 for(const auto&chunk:nsf_.chunks())if(chunk.type==1){hasTextureChunks=true;break;}
 const std::string currentType=searchTypeFilter_==-2?"Texture chunks (chunk type 1)":searchTypeFilter_<0?"All resource categories":entryTypeLabel(static_cast<std::uint32_t>(searchTypeFilter_));
 ImGui::SetNextItemWidth(230.0f);
 if(ImGui::BeginCombo("Entry type",currentType.c_str())){
  if(ImGui::Selectable("All resource categories",searchTypeFilter_==-1))searchTypeFilter_=-1;
  if(hasTextureChunks&&ImGui::Selectable("Texture chunks (chunk type 1)",searchTypeFilter_==-2))searchTypeFilter_=-2;
  for(const auto type:availableTypes){
   const std::string label=entryTypeLabel(type);
   if(ImGui::Selectable(label.c_str(),searchTypeFilter_==static_cast<int>(type)))searchTypeFilter_=static_cast<int>(type);
  }
  ImGui::EndCombo();
 }
 ImGui::SameLine();
 ImGui::SetNextItemWidth(-1.0f);
 ImGui::InputTextWithHint("##EntrySearchQuery","Search by EID, entry name, type, or index...",searchQuery_,sizeof(searchQuery_));
 ImGui::Separator();
 std::size_t matchCount=0,totalCount=0;
 const std::string query=searchQuery_;
 auto containsInsensitive=[](const std::string&value,const std::string&needle){
  if(needle.empty())return true;
  return std::search(value.begin(),value.end(),needle.begin(),needle.end(),[](unsigned char a,unsigned char b){return std::tolower(a)==std::tolower(b);})!=value.end();
 };
 if(ImGui::BeginTable("EntrySearchResults",5,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,-ImGui::GetFrameHeightWithSpacing()*1.8f),1000.0f)){
  ImGui::TableSetupColumn("Chunk",ImGuiTableColumnFlags_WidthFixed,62.0f);
  ImGui::TableSetupColumn("Entry",ImGuiTableColumnFlags_WidthFixed,62.0f);
  ImGui::TableSetupColumn("Name / EID");
  ImGui::TableSetupColumn("Type",ImGuiTableColumnFlags_WidthFixed,105.0f);
  ImGui::TableSetupColumn("Items",ImGuiTableColumnFlags_WidthFixed,55.0f);
  ImGui::TableHeadersRow();
  for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
   const auto&chunk=nsf_.chunks()[ci];
   if(chunk.type!=0||!chunk.entryTableValid)continue;
   for(std::size_t ei=0;ei<chunk.entries.size();++ei){
    const auto&entry=chunk.entries[ei];
    ++totalCount;
    if(!entry.valid)continue;
    const bool typeMatch=searchTypeFilter_!=-2&&(searchTypeFilter_<0||entry.type==static_cast<std::uint32_t>(searchTypeFilter_));
    if(!typeMatch)continue;
    const std::string eidName=Crash::eidToEName(entry.eid);
    const std::string typeName=entry.type==1?"Animation":entry.type==2?"Model":entry.type==7?"Zone":entry.type==3?"Scenery":entry.type==11?"GOOL":"Type "+std::to_string(entry.type);
    char eidHex[16];std::snprintf(eidHex,sizeof(eidHex),"%08X",entry.eid);
    const std::string searchable=eidName+" "+eidHex+" 0x"+eidHex+" "+typeName+" "+std::to_string(entry.type)+" "+std::to_string(ei)+" "+std::to_string(ci);
    if(!containsInsensitive(searchable,query))continue;
    ++matchCount;
    ImGui::TableNextRow();
    ImGui::PushID(static_cast<int>(ci));ImGui::PushID(static_cast<int>(ei));
    ImGui::TableSetColumnIndex(0);ImGui::Text("%03zu",ci);
    ImGui::TableSetColumnIndex(1);ImGui::Text("%03zu",ei);
    ImGui::TableSetColumnIndex(2);
    const bool selected=selectedChunk_==static_cast<int>(ci)&&selectedEntry_==static_cast<int>(ei);
    const std::string label=typeName+" ("+eidName+") ["+eidHex+"]";
    if(ImGui::Selectable(label.c_str(),selected,ImGuiSelectableFlags_SpanAllColumns)){
     selectedChunk_=static_cast<int>(ci);selectedEntry_=static_cast<int>(ei);selectedEntity_=-1;selectedSpawn_=-1;
     openSelectedHierarchy_=true;
     if((entry.type==7&&entry.zone.decoded)||(entry.type==3&&entry.scenery.decoded)){viewerChunk_=static_cast<int>(ci);viewerEntry_=static_cast<int>(ei);}
     status_="Located "+typeName+" entry "+eidName+" in chunk "+std::to_string(ci)+".";
    }
    ImGui::TableSetColumnIndex(3);ImGui::TextUnformatted(typeName.c_str());
    ImGui::TableSetColumnIndex(4);ImGui::Text("%u",entry.itemCount);
    ImGui::PopID();ImGui::PopID();
   }
  }
  for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
   const auto&chunk=nsf_.chunks()[ci];
   if(chunk.type!=1||(searchTypeFilter_!=-1&&searchTypeFilter_!=-2))continue;
   ++totalCount;
   char chunkHex[16];std::snprintf(chunkHex,sizeof(chunkHex),"%08X",static_cast<unsigned>(chunk.chunkId));
   const std::string searchable="Texture chunk "+std::string(chunkHex)+" "+std::to_string(ci);
   if(!containsInsensitive(searchable,query))continue;
   ++matchCount;
   ImGui::TableNextRow();
   ImGui::PushID(static_cast<int>(ci));ImGui::PushID(-2);
   ImGui::TableSetColumnIndex(0);ImGui::Text("%03zu",ci);
   ImGui::TableSetColumnIndex(1);ImGui::TextUnformatted("—");
   ImGui::TableSetColumnIndex(2);
   const bool selected=selectedChunk_==static_cast<int>(ci)&&selectedEntry_==-1;
   const std::string label="Texture chunk ("+std::string(chunkHex)+")";
   if(ImGui::Selectable(label.c_str(),selected,ImGuiSelectableFlags_SpanAllColumns)){
    selectedChunk_=static_cast<int>(ci);selectedEntry_=-1;selectedEntity_=-1;selectedSpawn_=-1;
    openSelectedHierarchy_=true;
    status_="Located texture chunk "+std::string(chunkHex)+".";
   }
   ImGui::TableSetColumnIndex(3);ImGui::TextUnformatted("Texture");
   ImGui::TableSetColumnIndex(4);ImGui::TextUnformatted("Chunk");
   ImGui::PopID();ImGui::PopID();
  }
  ImGui::EndTable();
 }
 ImGui::Text("%zu matching entries | %zu total entries",matchCount,totalCount);
 ImGui::SameLine();
 if(ImGui::Button("Close"))searchWindow_=false;
 ImGui::End();
}
void EditorUI::drawGoolInspector(){
 if(!nsfValid_||selectedChunk_<0||selectedEntry_<0||static_cast<std::size_t>(selectedChunk_)>=nsf_.chunks().size())return;
 const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
 if(chunk.type!=0||static_cast<std::size_t>(selectedEntry_)>=chunk.entries.size())return;
 const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
 if(!entry.valid||entry.type!=11)return;
 ImGui::Begin("GOOL Inspector",nullptr,ImGuiWindowFlags_HorizontalScrollbar);
 const auto&g=entry.gool;
 if(!g.decoded){
  ImGui::TextDisabled("GOOL entry could not be decoded.");
  if(!g.error.empty())ImGui::TextWrapped("%s",g.error.c_str());
  ImGui::End();return;
 }
 const char*version=g.version==Crash::NsfGoolVersion::Version0?"Prototype":g.version==Crash::NsfGoolVersion::Version1?"Crash 1":g.version==Crash::NsfGoolVersion::Version2?"Crash 2":"Crash 3";
 ImGui::Text("%s GOOL | %s",version,Crash::eidToEName(entry.eid).c_str());
 ImGui::Text("EID: %08X | ID: %d | Class: %d",entry.eid,g.id,g.classId);
 ImGui::Text("Format: %d | Heap Base: 0x%X | Events: %d | Entries: %d",g.format,static_cast<unsigned>(g.heapBase),g.eventCount,g.entryCount);
 ImGui::Text("Instructions: %zu | Data words: %zu | State map: %zu | State descriptors: %zu | Frame-group bytes: %zu",g.instructions.size(),g.dataPool.size(),g.stateMap.size(),g.stateDescriptors.size(),g.frameGroupBytes);
 ImGui::Separator();
 if(ImGui::BeginTabBar("GOOLInspectorTabs")){
  if(ImGui::BeginTabItem("Instructions")){
   ImGui::TextDisabled("GOOL and embedded R3000A instructions are decoded separately, following the original CrashEdit native-mode markers and return delay slots.");
   if(ImGui::BeginTable("GOOLInstructionListing",6,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,280),1800.0f)){
    ImGui::TableSetupColumn("#",ImGuiTableColumnFlags_WidthFixed,48);
    ImGui::TableSetupColumn("Offset",ImGuiTableColumnFlags_WidthFixed,72);
    ImGui::TableSetupColumn("Instruction",ImGuiTableColumnFlags_WidthFixed,100);
    ImGui::TableSetupColumn("Mode / Opcode",ImGuiTableColumnFlags_WidthFixed,100);
    ImGui::TableSetupColumn("Word",ImGuiTableColumnFlags_WidthFixed,108);
    ImGui::TableSetupColumn("Operands");
    ImGui::TableHeadersRow();
    for(std::size_t i=0;i<g.instructions.size();++i){
     const auto&ins=g.instructions[i];const auto&info=Crash::goolOpcodeInfo(g.version,ins.opcode);ImGui::TableNextRow();
     ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",i);
     ImGui::TableSetColumnIndex(1);ImGui::Text("0x%04zX",ins.byteOffset);
     ImGui::TableSetColumnIndex(2);if(ins.mipsKnown||!ins.isMips)ImGui::TextUnformatted(ins.mnemonic.c_str());else ImGui::TextDisabled("%s",ins.mnemonic.c_str());
     ImGui::TableSetColumnIndex(3);if(ins.isMips)ImGui::Text("MIPS");else ImGui::Text("GOOL 0x%02X",static_cast<unsigned>(ins.opcode));
     ImGui::TableSetColumnIndex(4);ImGui::Text("0x%08X",ins.word);
     ImGui::TableSetColumnIndex(5);
     if(ins.isMips){if(!ins.arguments.empty())ImGui::TextUnformatted(ins.arguments.c_str());else ImGui::TextDisabled("No operands");}
     else if(!ins.arguments.empty())ImGui::TextUnformatted(ins.arguments.c_str());else ImGui::TextDisabled("%s",info.known?"No operands":"Unknown format");
    }
    ImGui::EndTable();
   }
   ImGui::EndTabItem();
  }
  if(ImGui::BeginTabItem("Control Flow")){
   const auto graph=Crash::analyzeGoolControlFlow(g);
   ImGui::Text("%zu basic blocks | %zu control-flow edges | %zu diagnostics",graph.blocks.size(),graph.edges.size(),graph.diagnostics.size());
   ImGui::TextDisabled("Instruction ranges are inclusive in this view. State-transition destinations are dynamic and are resolved separately through the State Map and hooks.");
   if(ImGui::BeginTable("GOOLControlFlowBlocks",3,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit,ImVec2(0,150))){
    ImGui::TableSetupColumn("Block",ImGuiTableColumnFlags_WidthFixed,72);
    ImGui::TableSetupColumn("Instructions",ImGuiTableColumnFlags_WidthFixed,150);
    ImGui::TableSetupColumn("Count",ImGuiTableColumnFlags_WidthFixed,70);
    ImGui::TableHeadersRow();
    for(std::size_t i=0;i<graph.blocks.size();++i){const auto&block=graph.blocks[i];ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("BB%zu",i);ImGui::TableSetColumnIndex(1);ImGui::Text("%zu - %zu",block.startInstruction,block.endInstruction-1U);ImGui::TableSetColumnIndex(2);ImGui::Text("%zu",block.endInstruction-block.startInstruction);}
    ImGui::EndTable();
   }
   auto edgeKindName=[](Crash::NsfGoolFlowEdgeKind kind)->const char*{
    switch(kind){
     case Crash::NsfGoolFlowEdgeKind::Fallthrough:return "Fallthrough";
     case Crash::NsfGoolFlowEdgeKind::Branch:return "Branch";
     case Crash::NsfGoolFlowEdgeKind::BranchTrue:return "Branch (true)";
     case Crash::NsfGoolFlowEdgeKind::BranchFalse:return "Branch (false)";
     case Crash::NsfGoolFlowEdgeKind::Call:return "Local call";
     case Crash::NsfGoolFlowEdgeKind::ExternalCall:return "External call";
     case Crash::NsfGoolFlowEdgeKind::StateTransition:return "State transition";
     case Crash::NsfGoolFlowEdgeKind::StateTransitionTrue:return "State transition (true)";
     case Crash::NsfGoolFlowEdgeKind::StateTransitionFalse:return "State transition (false)";
     case Crash::NsfGoolFlowEdgeKind::Return:return "Return";
    }return "Unknown";
   };
   if(ImGui::BeginTable("GOOLControlFlowEdges",4,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX,ImVec2(0,190))){
    ImGui::TableSetupColumn("From",ImGuiTableColumnFlags_WidthFixed,65);
    ImGui::TableSetupColumn("Flow",ImGuiTableColumnFlags_WidthFixed,150);
    ImGui::TableSetupColumn("Destination",ImGuiTableColumnFlags_WidthFixed,115);
    ImGui::TableSetupColumn("Details");
    ImGui::TableHeadersRow();
    auto transitionHookDetails=[&](const Crash::NsfGoolFlowEdge&edge)->std::string{
     if(edge.kind!=Crash::NsfGoolFlowEdgeKind::StateTransition&&edge.kind!=Crash::NsfGoolFlowEdgeKind::StateTransitionTrue&&edge.kind!=Crash::NsfGoolFlowEdgeKind::StateTransitionFalse)return {};
     if(edge.sourceBlock>=graph.blocks.size())return "Transition source block is unavailable.";
     const auto&sourceBlock=graph.blocks[edge.sourceBlock];
     if(sourceBlock.endInstruction==0||sourceBlock.endInstruction>g.instructions.size())return "Transition instruction is unavailable.";
     const std::size_t instructionIndex=sourceBlock.endInstruction-1U;
     const auto&instruction=g.instructions[instructionIndex];
     const auto operands=Crash::decodeGoolOperands(g.version,instruction.opcode,instruction.operandBits);
     const auto stateOperand=std::find_if(operands.begin(),operands.end(),[](const auto&operand){return operand.name=='S';});
     if(stateOperand==operands.end())return "State descriptor operand is unavailable.";
     const std::size_t descriptorIndex=stateOperand->rawValue;
     if(descriptorIndex>=g.stateDescriptors.size())return "State descriptor "+std::to_string(descriptorIndex)+" is out of range.";
     const auto hook=std::find_if(g.stateHookReferences.begin(),g.stateHookReferences.end(),[descriptorIndex](const auto&reference){return reference.descriptorIndex==descriptorIndex&&reference.kind==Crash::NsfGoolStateHookKind::Transition;});
     if(hook==g.stateHookReferences.end())return "Descriptor "+std::to_string(descriptorIndex)+" has no resolved transition-hook record.";
     const char*status="Unknown";
     switch(hook->status){
      case Crash::NsfGoolStateHookStatus::Absent:status="Absent";break;
      case Crash::NsfGoolStateHookStatus::InvalidDataIndex:status="Invalid data index";break;
      case Crash::NsfGoolStateHookStatus::MissingTarget:status="Missing target";break;
      case Crash::NsfGoolStateHookStatus::AmbiguousTarget:status="Ambiguous target";break;
      case Crash::NsfGoolStateHookStatus::TargetUndecoded:status="Target not decoded";break;
      case Crash::NsfGoolStateHookStatus::OffsetOutOfRange:status="Offset out of range";break;
      case Crash::NsfGoolStateHookStatus::Local:status="Local";break;
      case Crash::NsfGoolStateHookStatus::External:status="External";break;
     }
     const std::string prefix="Descriptor "+std::to_string(descriptorIndex)+" → transition hook: ";
     if(hook->status!=Crash::NsfGoolStateHookStatus::Local&&hook->status!=Crash::NsfGoolStateHookStatus::External)return prefix+status+".";
     if(hook->targetChunkIndex>=nsf_.chunks().size())return prefix+"resolved target chunk is unavailable.";
     const auto&targetChunk=nsf_.chunks()[hook->targetChunkIndex];
     if(hook->targetEntryIndex>=targetChunk.entries.size())return prefix+"resolved target entry is unavailable.";
     const auto&targetEntry=targetChunk.entries[hook->targetEntryIndex];
     if(!targetEntry.valid||targetEntry.type!=11)return prefix+"resolved target is not a valid GOOL entry.";
     char target[256];
     std::snprintf(target,sizeof(target),"%s GOOL 0x%08X, instruction %u",Crash::eidToEName(targetEntry.eid).c_str(),targetEntry.eid,static_cast<unsigned>(hook->instructionOffset));
     return prefix+status+" → "+target+".";
    };
    for(const auto&edge:graph.edges){ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("BB%zu",edge.sourceBlock);ImGui::TableSetColumnIndex(1);ImGui::TextUnformatted(edgeKindName(edge.kind));ImGui::TableSetColumnIndex(2);if(edge.targetValid)ImGui::Text("Instruction %zu",edge.targetInstruction);else ImGui::TextDisabled("Dynamic / unresolved");ImGui::TableSetColumnIndex(3);const std::string hookDetails=transitionHookDetails(edge);if(!hookDetails.empty())ImGui::TextWrapped("%s",hookDetails.c_str());else if(!edge.diagnostic.empty())ImGui::TextWrapped("%s",edge.diagnostic.c_str());else ImGui::TextDisabled("—");}
    ImGui::EndTable();
   }
   if(!graph.diagnostics.empty()){ImGui::Separator();ImGui::Text("Analysis diagnostics");for(const auto&diagnostic:graph.diagnostics)ImGui::BulletText("%s",diagnostic.c_str());}
   if(graph.blocks.empty())ImGui::TextDisabled("No instructions are available to analyze.");
   ImGui::EndTabItem();
  }
  ImGui::EndTabBar();
 }
 ImGui::End();
}

void EditorUI::drawGoolGraph(){
 const Crash::NsfEntry* selectedEntry=nullptr;
 const Crash::NsfGool* gool=nullptr;
 if(nsfValid_&&selectedChunk_>=0&&selectedEntry_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(chunk.type==0&&static_cast<std::size_t>(selectedEntry_)<chunk.entries.size()){
   const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(entry.valid&&entry.type==11){selectedEntry=&entry;gool=&entry.gool;}
  }
 }
 if(!selectedEntry||!gool)return;
 static bool graphDockInitialized=false;
 if(!graphDockInitialized){
  if(ImGuiWindow* hierarchy=ImGui::FindWindowByName("Resource Hierarchy"))
   if(hierarchy->DockNode){ImGui::SetNextWindowDockID(hierarchy->DockNode->ID,ImGuiCond_Always);graphDockInitialized=true;}
 }
 ImGui::Begin("GOOL Graph");
 if(!gool->decoded){
  ImGui::Text("%s | 0x%08X",Crash::eidToEName(selectedEntry->eid).c_str(),selectedEntry->eid);
  ImGui::TextDisabled("This GOOL entry could not be decoded, so its dependency graph is unavailable.");
  if(!gool->error.empty())ImGui::TextWrapped("%s",gool->error.c_str());
  ImGui::End();return;
 }
 const auto statusColor=[](Crash::NsfGoolStateReferenceStatus status){
  switch(status){case Crash::NsfGoolStateReferenceStatus::Local:return ImVec4(.35f,.78f,.52f,1);case Crash::NsfGoolStateReferenceStatus::External:return ImVec4(.35f,.68f,.98f,1);case Crash::NsfGoolStateReferenceStatus::Ambiguous:return ImVec4(1,.68f,.25f,1);default:return ImVec4(.95f,.38f,.36f,1);}
 };
 const auto hookStatusName=[](Crash::NsfGoolStateHookStatus status)->const char*{
  switch(status){
   case Crash::NsfGoolStateHookStatus::Absent:return "Absent";
   case Crash::NsfGoolStateHookStatus::InvalidDataIndex:return "Invalid data index";
   case Crash::NsfGoolStateHookStatus::MissingTarget:return "Missing target";
   case Crash::NsfGoolStateHookStatus::AmbiguousTarget:return "Ambiguous target";
   case Crash::NsfGoolStateHookStatus::TargetUndecoded:return "Target not decoded";
   case Crash::NsfGoolStateHookStatus::OffsetOutOfRange:return "Offset out of range";
   case Crash::NsfGoolStateHookStatus::Local:return "Local destination";
   case Crash::NsfGoolStateHookStatus::External:return "External destination";
  }return "Unknown";
 };
 const auto hookKindName=[](Crash::NsfGoolStateHookKind kind)->const char*{
  switch(kind){case Crash::NsfGoolStateHookKind::Event:return "Event";case Crash::NsfGoolStateHookKind::Transition:return "Transition";case Crash::NsfGoolStateHookKind::Code:return "Code";}return "Hook";
 };
 std::vector<std::pair<std::size_t,std::size_t>> dependencies;
 std::size_t unresolved=0,externalCount=0,localCount=0;
 for(const auto&reference:gool->stateReferences){
  if(reference.status==Crash::NsfGoolStateReferenceStatus::InvalidDataIndex||!reference.targetFound){++unresolved;continue;}
  if(reference.status==Crash::NsfGoolStateReferenceStatus::External||reference.status==Crash::NsfGoolStateReferenceStatus::Ambiguous){
   ++externalCount;
   if(reference.status==Crash::NsfGoolStateReferenceStatus::External){
    const auto location=std::make_pair(reference.targetChunkIndex,reference.targetEntryIndex);
    if(std::find(dependencies.begin(),dependencies.end(),location)==dependencies.end())dependencies.push_back(location);
   }
  }else ++localCount;
 }
 std::size_t validHooks=0,problemHooks=0,absentHooks=0;
 for(const auto&hook:gool->stateHookReferences){
  if(hook.status==Crash::NsfGoolStateHookStatus::Absent)++absentHooks;
  else if(hook.status==Crash::NsfGoolStateHookStatus::Local||hook.status==Crash::NsfGoolStateHookStatus::External)++validHooks;
  else ++problemHooks;
 }
 ImGui::Separator();
 if(ImGui::BeginChild("GOOLGraphCanvas",ImVec2(0,0),false,ImGuiWindowFlags_AlwaysVerticalScrollbar)){
  const float available=ImGui::GetContentRegionAvail().x;
  auto centeredText=[&](const char*text,ImVec4 color,bool disabled=false,float scale=1.0f){
   const float contentWidth=ImGui::GetContentRegionAvail().x;
   const float size=ImGui::GetFontSize()*scale;
   const ImVec2 extent=ImGui::GetFont()->CalcTextSizeA(size,contentWidth,contentWidth,text);
   const ImVec2 pos(ImGui::GetCursorScreenPos().x+std::max(0.0f,(contentWidth-extent.x)*.5f),ImGui::GetCursorScreenPos().y);
   ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(),size,pos,disabled?ImGui::GetColorU32(ImGuiCol_TextDisabled):ImGui::GetColorU32(color),text,nullptr,contentWidth);
   ImGui::Dummy(ImVec2(1.0f,extent.y+ImGui::GetStyle().ItemSpacing.y));
  };
  const float cardWidth=std::min(available,std::max(available*.76f,300.0f));
  auto centerCard=[&](const char*id,const char*title,const char*subtitle,ImVec4 tint){
   ImGui::SetCursorPosX(std::max(0.0f,(available-cardWidth)*.5f));
   ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(tint.x*.20f,tint.y*.20f,tint.z*.20f,.95f));
   ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(tint.x,tint.y,tint.z,.75f));
   if(ImGui::BeginChild(id,ImVec2(cardWidth,124.0f),true,ImGuiWindowFlags_NoScrollbar)){
    const float inner=ImGui::GetContentRegionAvail().x;
    const ImVec2 titleSize=ImGui::GetFont()->CalcTextSizeA(ImGui::GetFontSize()*1.8f,inner,inner,title);
    ImGui::SetCursorPosX(std::max(ImGui::GetStyle().WindowPadding.x,(inner-titleSize.x)*.5f+ImGui::GetStyle().WindowPadding.x));
    ImGui::SetWindowFontScale(1.8f);ImGui::TextColored(tint,"%s",title);ImGui::SetWindowFontScale(1.0f);
    const ImVec2 nameSize=ImGui::GetFont()->CalcTextSizeA(ImGui::GetFontSize()*1.5f,inner,inner,subtitle);
    ImGui::SetCursorPosX(std::max(ImGui::GetStyle().WindowPadding.x,(inner-nameSize.x)*.5f+ImGui::GetStyle().WindowPadding.x));
    ImGui::SetWindowFontScale(1.5f);ImGui::TextUnformatted(subtitle);ImGui::SetWindowFontScale(1.0f);
   }
   ImGui::EndChild();ImGui::PopStyleColor(2);
  };
  auto connector=[&](){
   const float x=ImGui::GetCursorScreenPos().x+available*.5f;
   const float y=ImGui::GetCursorScreenPos().y;
   ImGui::GetWindowDrawList()->AddLine(ImVec2(x,y),ImVec2(x,y+22.0f),IM_COL32(105,130,157,190),2.0f);
   ImGui::Dummy(ImVec2(1,22));
  };
  centerCard("GOOLGraphRoot","GOOL ENTRY",Crash::eidToEName(selectedEntry->eid).c_str(),ImVec4(.42f,.72f,1,1));
  connector();
  ImGui::SetCursorPosX(std::max(0.0f,(available-cardWidth)*.5f));
  ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.12f,.17f,.23f,.96f));
  ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.30f,.48f,.68f,.8f));
  if(ImGui::BeginChild("GOOLGraphStates",ImVec2(cardWidth,116),true)){
   centeredText("STATE LOGIC",ImVec4(.48f,.72f,1,1));
   centeredText("This entry is organized into state descriptors. Each descriptor selects the GOOL code responsible for a part of the object's behaviour.",ImGui::GetStyleColorVec4(ImGuiCol_Text));
   ImGui::Separator();
   char stateSummary[128];std::snprintf(stateSummary,sizeof(stateSummary),"%zu states · %zu resolved references",gool->stateDescriptors.size(),gool->stateReferences.size()-std::min(gool->stateReferences.size(),unresolved));
   centeredText(stateSummary,ImGui::GetStyleColorVec4(ImGuiCol_Text));
  }
  ImGui::EndChild();ImGui::PopStyleColor(2);
  connector();
  connector();
  if(ImGui::BeginTable("GOOLGraphMiddleCards",2,ImGuiTableFlags_SizingStretchSame)){
   ImGui::TableNextRow();
   ImGui::TableSetColumnIndex(0);
   ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.12f,.18f,.25f,.96f));ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.30f,.55f,.82f,.8f));
   if(ImGui::BeginChild("GOOLGraphPoolCard",ImVec2(0,150),true)){
    centeredText("DATA POOL",ImVec4(.48f,.72f,1,1));
    centeredText("A descriptor's GOOL index selects a word here. That word supplies the EID used to resolve the target GOOL.",ImGui::GetStyleColorVec4(ImGuiCol_Text));
    ImGui::Separator();
    char poolSummary[128];std::snprintf(poolSummary,sizeof(poolSummary),"%zu local · %zu external references",localCount,externalCount);
    centeredText(poolSummary,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);
    const float buttonWidth=ImGui::CalcTextSize("Open Data Pool").x+ImGui::GetStyle().FramePadding.x*2;
    ImGui::SetCursorPosX(std::max(ImGui::GetStyle().WindowPadding.x,(ImGui::GetContentRegionAvail().x-buttonWidth)*.5f+ImGui::GetStyle().WindowPadding.x));
    if(ImGui::SmallButton("Open Data Pool"))showGoolDataPool_=true;
   }ImGui::EndChild();ImGui::PopStyleColor(2);
   ImGui::TableSetColumnIndex(1);
   ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.19f,.15f,.25f,.96f));ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.62f,.43f,.83f,.8f));
   if(ImGui::BeginChild("GOOLGraphHooksCard",ImVec2(0,150),true)){
    centeredText("HOOKS",ImVec4(.76f,.59f,1,1));
    centeredText("Event, Transition, and Code hooks route execution to instruction offsets, locally or in another GOOL.",ImGui::GetStyleColorVec4(ImGuiCol_Text));
    ImGui::Separator();
    char hookSummary[96];std::snprintf(hookSummary,sizeof(hookSummary),"%zu resolved destinations",validHooks);
    centeredText(hookSummary,ImVec4(.38f,.82f,.58f,1));
    if(problemHooks){char problemSummary[96];std::snprintf(problemSummary,sizeof(problemSummary),"%zu unresolved destinations",problemHooks);centeredText(problemSummary,ImVec4(1,.68f,.30f,1));}
    const float buttonWidth=ImGui::CalcTextSize("Open State Descriptions").x+ImGui::GetStyle().FramePadding.x*2;
    ImGui::SetCursorPosX(std::max(ImGui::GetStyle().WindowPadding.x,(ImGui::GetContentRegionAvail().x-buttonWidth)*.5f+ImGui::GetStyle().WindowPadding.x));
    if(ImGui::SmallButton("Open State Descriptions"))showGoolStateDescriptions_=true;
   }ImGui::EndChild();ImGui::PopStyleColor(2);
   ImGui::EndTable();
  }
  connector();
  ImGui::SetCursorPosX(std::max(0.0f,(available-cardWidth)*.5f));
  ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.13f,.21f,.17f,.96f));ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.32f,.70f,.48f,.8f));
  const float dependencyHeight=std::max(100.0f,70.0f+static_cast<float>(dependencies.size())*48.0f);
  if(ImGui::BeginChild("GOOLGraphDependencies",ImVec2(cardWidth,dependencyHeight),true)){
   centeredText("GOOL DEPENDENCIES",ImVec4(.42f,.82f,.57f,1));
   char dependencyCount[128];std::snprintf(dependencyCount,sizeof(dependencyCount),"%zu unique loaded external GOOL entries",dependencies.size());
   centeredText(dependencyCount,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);
   ImGui::Separator();
   if(dependencies.empty())centeredText("No resolved external GOOL dependencies were found.",ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);
   for(const auto&location:dependencies){
    if(location.first>=nsf_.chunks().size()||location.second>=nsf_.chunks()[location.first].entries.size())continue;
    const auto&target=nsf_.chunks()[location.first].entries[location.second];
    ImGui::PushID(static_cast<int>(location.first*65536U+location.second));
    const std::string label=Crash::eidToEName(target.eid)+"  ·  "+std::to_string(target.eid);
    if(ImGui::Button((label+"##open_dependency").c_str(),ImVec2(-1,0))){
     selectedChunk_=static_cast<int>(location.first);selectedEntry_=static_cast<int>(location.second);
     selectedEntity_=-1;selectedItem_=-1;selectedSpawn_=-1;openSelectedHierarchy_=true;
    }
    char locationText[128];std::snprintf(locationText,sizeof(locationText),"Chunk %zu · Entry %zu%s",location.first,location.second,target.gool.decoded?"":" · not decoded");
    centeredText(locationText,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);
    ImGui::PopID();
   }
   if(unresolved>0){char t[128];std::snprintf(t,sizeof(t),"%zu unresolved or invalid state references",unresolved);centeredText(t,ImVec4(1,.65f,.30f,1));}
   if(externalCount>dependencies.size()){char t[128];std::snprintf(t,sizeof(t),"%zu external/ambiguous descriptor references in total",externalCount);centeredText(t,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);}
   if(localCount>0){char t[128];std::snprintf(t,sizeof(t),"%zu local descriptor references remain within this GOOL",localCount);centeredText(t,ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),true);}
  }
  ImGui::EndChild();ImGui::PopStyleColor(2);
  ImGui::Spacing();

 }
 ImGui::EndChild();
 ImGui::End();
}


void EditorUI::drawGoolBlueprintGraph(){
 const Crash::NsfEntry* selectedEntry=nullptr;
 const Crash::NsfGool* gool=nullptr;
 if(nsfValid_&&selectedChunk_>=0&&selectedEntry_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(chunk.type==0&&static_cast<std::size_t>(selectedEntry_)<chunk.entries.size()){
   const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(entry.valid&&entry.type==11){selectedEntry=&entry;gool=&entry.gool;}
  }
 }
 if(!selectedEntry||!gool)return;
 static bool dockInitialized=false;
 if(!dockInitialized){
  if(ImGuiWindow* viewer=ImGui::FindWindowByName("3D Zone Editor"))
   if(viewer->DockNode){ImGui::SetNextWindowDockID(viewer->DockNode->ID,ImGuiCond_Always);dockInitialized=true;}
 }
 ImGui::Begin("GOOL Blueprint");
 ImGui::Text("%s  ·  %zu instructions",Crash::eidToEName(selectedEntry->eid).c_str(),gool->instructions.size());
 if(!gool->decoded||gool->instructions.empty()){
  ImGui::TextDisabled("No decoded instruction flow is available for this GOOL entry.");
  ImGui::End();return;
 }
 const auto& graph=blueprintCacheFor(*gool).graph;
 if(graph.blocks.empty()){
  ImGui::TextDisabled("No basic blocks were produced by control-flow analysis.");
  ImGui::End();return;
 }
 if(blueprintSelectedEid_!=selectedEntry->eid){blueprintSelectedEid_=selectedEntry->eid;selectedGoolBlueprintBlock_=0;showGoolBlueprintInstructions_=true;}
 ImGui::TextDisabled("Read-only execution graph · click a block to inspect its instructions. Unknown and dynamic destinations are kept explicit.");
 ImGui::SameLine();
 ImGui::TextDisabled("%zu blocks  |  %zu connections",graph.blocks.size(),graph.edges.size());
 ImGui::Separator();
 const float nodeWidth=250.0f,columnGap=150.0f,rowGap=76.0f;
 const std::size_t columns=3;
 const std::size_t rows=(graph.blocks.size()+columns-1U)/columns;
 const float textWidth=nodeWidth-20.0f;
 std::vector<std::string> firstLines(graph.blocks.size()),lastLines(graph.blocks.size());
 std::vector<float> firstLineHeights(graph.blocks.size(),0.0f),nodeHeights(graph.blocks.size(),140.0f),rowHeights(rows,140.0f);
 for(std::size_t b=0;b<graph.blocks.size();++b){
  const auto&block=graph.blocks[b];
  if(block.startInstruction>=gool->instructions.size())continue;
  const auto&first=gool->instructions[block.startInstruction];
  firstLines[b]=first.mnemonic+(first.arguments.empty()?std::string{}:"  "+first.arguments);
  const float firstHeight=ImGui::CalcTextSize(firstLines[b].c_str(),nullptr,false,textWidth).y;
  firstLineHeights[b]=firstHeight;
  const std::size_t last=block.endInstruction>block.startInstruction?block.endInstruction-1U:block.startInstruction;
  float lastHeight=0.0f;
  if(last<gool->instructions.size()&&last!=block.startInstruction){
   const auto&end=gool->instructions[last];
   lastLines[b]="End: "+end.mnemonic+(end.arguments.empty()?std::string{}:"  "+end.arguments);
   lastHeight=ImGui::CalcTextSize(lastLines[b].c_str(),nullptr,false,textWidth).y;
  }
  nodeHeights[b]=std::max(140.0f,61.0f+firstHeight+(lastLines[b].empty()?0.0f:8.0f+lastHeight)+12.0f);
  rowHeights[b/columns]=std::max(rowHeights[b/columns],nodeHeights[b]);
 }
 const float gridWidth=static_cast<float>(columns)*nodeWidth+static_cast<float>(columns-1U)*columnGap;
 const float canvasWidth=std::max(ImGui::GetContentRegionAvail().x,gridWidth+40.0f);
 float contentHeight=40.0f;
 for(float height:rowHeights)contentHeight+=height+rowGap;
 const float canvasHeight=std::max(ImGui::GetContentRegionAvail().y,contentHeight);
 if(ImGui::BeginChild("GOOLBlueprintCanvas",ImVec2(0,0),true,ImGuiWindowFlags_HorizontalScrollbar)){
  const ImVec2 origin=ImGui::GetCursorScreenPos();
  const ImVec2 extent(canvasWidth,canvasHeight);
  ImGui::Dummy(extent);
  ImDrawList* draw=ImGui::GetWindowDrawList();
  const ImVec2 clipMin=ImGui::GetWindowPos();
  const ImVec2 clipMax(clipMin.x+ImGui::GetWindowSize().x,clipMin.y+ImGui::GetWindowSize().y);
  draw->PushClipRect(clipMin,clipMax,true);
  auto nodePosition=[&](std::size_t block){
   const std::size_t col=block%columns,row=block/columns;
   const float centeredOffset=(canvasWidth-gridWidth)*0.5f;
   float rowOffset=0.0f;for(std::size_t r=0;r<row;++r)rowOffset+=rowHeights[r]+rowGap;
   return ImVec2(origin.x+centeredOffset+static_cast<float>(col)*(nodeWidth+columnGap),origin.y+20.0f+rowOffset);
  };
  std::vector<std::size_t> instructionToBlock(gool->instructions.size(),0U);
  for(std::size_t b=0;b<graph.blocks.size();++b)
   for(std::size_t i=graph.blocks[b].startInstruction;i<graph.blocks[b].endInstruction&&i<instructionToBlock.size();++i)instructionToBlock[i]=b;
  auto edgeColor=[](Crash::NsfGoolFlowEdgeKind kind)->ImU32{
   switch(kind){
    case Crash::NsfGoolFlowEdgeKind::BranchTrue:return IM_COL32(80,205,125,235);
    case Crash::NsfGoolFlowEdgeKind::BranchFalse:return IM_COL32(235,170,65,235);
    case Crash::NsfGoolFlowEdgeKind::Branch:return IM_COL32(105,170,245,235);
    case Crash::NsfGoolFlowEdgeKind::Call:return IM_COL32(190,130,245,235);
    case Crash::NsfGoolFlowEdgeKind::StateTransition:
    case Crash::NsfGoolFlowEdgeKind::StateTransitionTrue:
    case Crash::NsfGoolFlowEdgeKind::StateTransitionFalse:return IM_COL32(225,115,205,235);
    case Crash::NsfGoolFlowEdgeKind::ExternalCall:return IM_COL32(145,155,170,220);
    case Crash::NsfGoolFlowEdgeKind::Return:return IM_COL32(220,105,95,220);
    default:return IM_COL32(115,155,190,220);
   }
  };
  auto edgeLabel=[](Crash::NsfGoolFlowEdgeKind kind)->const char*{
   switch(kind){
    case Crash::NsfGoolFlowEdgeKind::Fallthrough:return "Next";
    case Crash::NsfGoolFlowEdgeKind::Branch:return "Branch";
    case Crash::NsfGoolFlowEdgeKind::BranchTrue:return "True";
    case Crash::NsfGoolFlowEdgeKind::BranchFalse:return "False";
    case Crash::NsfGoolFlowEdgeKind::Call:return "Call";
    case Crash::NsfGoolFlowEdgeKind::ExternalCall:return "External call";
    case Crash::NsfGoolFlowEdgeKind::StateTransition:return "State change";
    case Crash::NsfGoolFlowEdgeKind::StateTransitionTrue:return "State if true";
    case Crash::NsfGoolFlowEdgeKind::StateTransitionFalse:return "State if false";
    case Crash::NsfGoolFlowEdgeKind::Return:return "Return";
   }return "Flow";
  };
  std::vector<std::size_t> sourcePorts(graph.blocks.size(),0U);
  for(const auto&edge:graph.edges){
   if(edge.sourceBlock>=graph.blocks.size()||!edge.targetValid||edge.targetInstruction>=instructionToBlock.size())continue;
   const std::size_t targetBlock=instructionToBlock[edge.targetInstruction];
   const ImVec2 source=nodePosition(edge.sourceBlock),target=nodePosition(targetBlock);
   const float sourceY=source.y+nodeHeights[edge.sourceBlock]*.5f+(static_cast<float>(sourcePorts[edge.sourceBlock]++)-0.5f)*13.0f;
   const float targetY=target.y+nodeHeights[targetBlock]*.5f;
   const ImVec2 p0(source.x+nodeWidth,sourceY),p3(target.x,targetY);
   const float bend=std::max(55.0f,std::abs(p3.x-p0.x)*.42f);
   draw->AddBezierCubic(p0,ImVec2(p0.x+bend,p0.y),ImVec2(p3.x-bend,p3.y),p3,edgeColor(edge.kind),2.5f);
   draw->AddCircleFilled(p0,4.5f,edgeColor(edge.kind));
   draw->AddCircleFilled(p3,4.5f,edgeColor(edge.kind));
   const ImVec2 mid((p0.x+p3.x)*.5f,(p0.y+p3.y)*.5f);
   draw->AddText(ImVec2(mid.x-15.0f,mid.y-17.0f),edgeColor(edge.kind),edgeLabel(edge.kind));
  }
  for(std::size_t b=0;b<graph.blocks.size();++b){
   const auto&block=graph.blocks[b];const ImVec2 pos=nodePosition(b);
   ImGui::SetCursorScreenPos(pos);
   ImGui::PushID(static_cast<int>(b));
   const float nodeHeight=nodeHeights[b];
   const bool clicked=ImGui::InvisibleButton("##BlueprintBlock",ImVec2(nodeWidth,nodeHeight));
   const bool hovered=ImGui::IsItemHovered();
   if(clicked)selectedGoolBlueprintBlock_=b;
   const ImVec2 min=pos,max(pos.x+nodeWidth,pos.y+nodeHeight);
   const ImU32 border=b==selectedGoolBlueprintBlock_?IM_COL32(105,190,255,255):hovered?IM_COL32(150,175,205,255):IM_COL32(75,95,120,255);
   draw->AddRectFilled(min,max,b==selectedGoolBlueprintBlock_?IM_COL32(38,63,86,250):IM_COL32(34,42,53,248),8.0f);
   draw->AddRect(min,max,border,8.0f,0, b==selectedGoolBlueprintBlock_?2.5f:1.5f);
   draw->AddRectFilled(min,ImVec2(max.x,min.y+27.0f),IM_COL32(49,78,105,255),8.0f,ImDrawFlags_RoundCornersTop);
   char title[64];std::snprintf(title,sizeof(title),"EXECUTION  ·  BB%zu",b);
   draw->AddText(ImVec2(min.x+10,min.y+7),IM_COL32(225,237,249,255),title);
   char range[96];std::snprintf(range,sizeof(range),"Instructions %zu–%zu",block.startInstruction,block.endInstruction-1U);
   draw->AddText(ImVec2(min.x+10,min.y+37),IM_COL32(170,190,210,255),range);
   float textY=min.y+61.0f;
   if(!firstLines[b].empty()){
    draw->AddText(ImGui::GetFont(),ImGui::GetFontSize(),ImVec2(min.x+10,textY),IM_COL32(225,225,215,255),firstLines[b].c_str(),nullptr,textWidth);
    textY+=firstLineHeights[b]+8.0f;
   }
   if(!lastLines[b].empty())
    draw->AddText(ImGui::GetFont(),ImGui::GetFontSize(),ImVec2(min.x+10,textY),IM_COL32(190,205,220,255),lastLines[b].c_str(),nullptr,textWidth);
   draw->AddCircleFilled(ImVec2(min.x,min.y+nodeHeight*.5f),5.0f,IM_COL32(145,165,185,255));
   draw->AddCircleFilled(ImVec2(max.x,min.y+nodeHeight*.5f),5.0f,IM_COL32(145,165,185,255));
   ImGui::PopID();
  }
  draw->PopClipRect();
 }
 ImGui::EndChild();
 ImGui::End();
 }

 void EditorUI::drawGoolBlueprintInstructions(){
  const Crash::NsfEntry* selectedEntry=nullptr;
  const Crash::NsfGool* gool=nullptr;
  if(nsfValid_&&selectedChunk_>=0&&selectedEntry_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
   const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
   if(chunk.type==0&&static_cast<std::size_t>(selectedEntry_)<chunk.entries.size()){
    const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
    if(entry.valid&&entry.type==11){selectedEntry=&entry;gool=&entry.gool;}
   }
  }
  if(!selectedEntry||!gool){showGoolBlueprintInstructions_=false;blueprintSelectedEid_=0;return;}
  const auto& graph=blueprintCacheFor(*gool).graph;
  if(graph.blocks.empty()){showGoolBlueprintInstructions_=false;return;}
  selectedGoolBlueprintBlock_=std::min(selectedGoolBlueprintBlock_,graph.blocks.size()-1U);
  const auto&chosen=graph.blocks[selectedGoolBlueprintBlock_];
  ImGuiID bottomDockId=0;
  if(ImGuiWindow* frameGroups=ImGui::FindWindowByName("GOOL Frame Groups"))if(frameGroups->DockNode)bottomDockId=frameGroups->DockNode->ID;
  if(bottomDockId==0)if(ImGuiWindow* console=ImGui::FindWindowByName("Console / Diagnostics"))if(console->DockNode)bottomDockId=console->DockNode->ID;
  if(bottomDockId!=0)ImGui::SetNextWindowDockID(bottomDockId,ImGuiCond_FirstUseEver);
  if(ImGui::Begin("GOOL Blueprint Instructions",&showGoolBlueprintInstructions_,ImGuiWindowFlags_HorizontalScrollbar)){
   ImGui::Text("%s  |  BB%zu  |  instructions %zu–%zu",Crash::eidToEName(selectedEntry->eid).c_str(),selectedGoolBlueprintBlock_,chosen.startInstruction,chosen.endInstruction-1U);
   ImGui::TextDisabled("Data-flow links track stable stack, argument, and object references. Unknown instructions and engine calls break propagation.");
   auto& analysisCache=blueprintCacheFor(*gool);
   prepareBlueprintDataFlow(analysisCache,*gool);
   if(ImGui::BeginTable("GOOLBlueprintInstructionEffects",8,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingStretchProp,ImVec2(0,0))){
    ImGui::TableSetupColumn("#",ImGuiTableColumnFlags_WidthFixed,48.0f);
    ImGui::TableSetupColumn("Instruction",ImGuiTableColumnFlags_WidthFixed,105.0f);
    ImGui::TableSetupColumn("Reads",ImGuiTableColumnFlags_WidthStretch,1.15f);
    ImGui::TableSetupColumn("Writes",ImGuiTableColumnFlags_WidthStretch,1.15f);
    ImGui::TableSetupColumn("Uncertain",ImGuiTableColumnFlags_WidthStretch,1.0f);
    ImGui::TableSetupColumn("From",ImGuiTableColumnFlags_WidthStretch,1.35f);
    ImGui::TableSetupColumn("Used by",ImGuiTableColumnFlags_WidthStretch,1.35f);
    ImGui::TableSetupColumn("Execution",ImGuiTableColumnFlags_WidthStretch,1.4f);
    ImGui::TableHeadersRow();
    for(std::size_t instructionIndex=chosen.startInstruction;instructionIndex<chosen.endInstruction&&instructionIndex<gool->instructions.size();++instructionIndex){
     const auto&instruction=gool->instructions[instructionIndex];
     const auto&row=analysisCache.rows[instructionIndex];
     ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",instructionIndex);ImGui::TableSetColumnIndex(1);ImGui::TextUnformatted(instruction.mnemonic.c_str());
     ImGui::TableSetColumnIndex(2);if(!row.analysis.operandsKnown)ImGui::TextDisabled("Unknown");else if(row.reads.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.reads.c_str());
     ImGui::TableSetColumnIndex(3);if(!row.analysis.operandsKnown)ImGui::TextDisabled("Unknown");else if(row.writes.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.writes.c_str());
     ImGui::TableSetColumnIndex(4);if(!row.analysis.operandsKnown)ImGui::TextDisabled("Unknown");else if(row.uncertain.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.uncertain.c_str());
     ImGui::TableSetColumnIndex(5);if(row.from.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.from.c_str());
     ImGui::TableSetColumnIndex(6);if(row.usedBy.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.usedBy.c_str());
     ImGui::TableSetColumnIndex(7);if(row.analysis.executionEffect.empty())ImGui::TextDisabled("—");else ImGui::TextWrapped("%s",row.analysis.executionEffect.c_str());
    }
    ImGui::EndTable();
   }
  }
  ImGui::End();
 }

 void EditorUI::drawGoolDataWindows(){
 const Crash::NsfGool* gool=nullptr; std::uint32_t goolEid=0;
 if(nsfValid_&&selectedChunk_>=0&&selectedEntry_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(chunk.type==0&&static_cast<std::size_t>(selectedEntry_)<chunk.entries.size()){
   const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(entry.valid&&entry.type==11){gool=&entry.gool;goolEid=entry.eid;}
  }
 }
 if(!gool){showGoolDataPool_=showGoolStateMap_=showGoolStateDescriptions_=showGoolFrameGroups_=false;activeGoolChunk_=-1;activeGoolEntry_=-1;return;}
 if(activeGoolChunk_!=selectedChunk_||activeGoolEntry_!=selectedEntry_){activeGoolChunk_=selectedChunk_;activeGoolEntry_=selectedEntry_;showGoolDataPool_=showGoolStateMap_=showGoolStateDescriptions_=showGoolFrameGroups_=true;focusGoolDataPool_=true;frameGroupEidBuffers_.clear();frameGroupEidBuffers_.resize(gool->frameGroups.size());for(std::size_t i=0;i<gool->frameGroups.size();++i){const auto name=Crash::eidToEName(gool->frameGroups[i].eid);std::snprintf(frameGroupEidBuffers_[i].data(),frameGroupEidBuffers_[i].size(),"%s",name.c_str());}}
 ImGuiID consoleDockId=0;
 if(ImGuiWindow* console=ImGui::FindWindowByName("Console / Diagnostics"))if(console->DockNode)consoleDockId=console->DockNode->ID;
 const ImGuiWindowFlags flags=ImGuiWindowFlags_HorizontalScrollbar;
 if(consoleDockId!=0)ImGui::SetNextWindowDockID(consoleDockId,ImGuiCond_FirstUseEver);
 if(focusGoolDataPool_)ImGui::SetNextWindowFocus();
 if(ImGui::Begin("GOOL Data Pool",&showGoolDataPool_,flags)){
  ImGui::Text("%s | Data pool: %zu words",Crash::eidToEName(goolEid).c_str(),gool->dataPool.size());
  if(!gool->dataPool.empty()&&ImGui::BeginTable("GOOLDataPoolV2",4,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX|ImGuiTableFlags_ScrollY)){
   ImGui::TableSetupColumn("Index",ImGuiTableColumnFlags_WidthFixed,65.0f);ImGui::TableSetupColumn("Hex",ImGuiTableColumnFlags_WidthFixed,125.0f);ImGui::TableSetupColumn("EID name",ImGuiTableColumnFlags_WidthFixed,190.0f);ImGui::TableSetupColumn("Signed value",ImGuiTableColumnFlags_WidthFixed,115.0f);ImGui::TableHeadersRow();
   for(std::size_t i=0;i<gool->dataPool.size();++i){const auto raw=static_cast<std::uint32_t>(gool->dataPool[i]);ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",i);ImGui::TableSetColumnIndex(1);ImGui::Text("0x%08X",raw);ImGui::TableSetColumnIndex(2);if(Crash::isValidEid(raw))ImGui::TextUnformatted(Crash::eidToEName(raw).c_str());else ImGui::TextDisabled("-");ImGui::TableSetColumnIndex(3);ImGui::Text("%d",gool->dataPool[i]);}ImGui::EndTable();
  }else if(gool->dataPool.empty())ImGui::TextDisabled("No data-pool words in this GOOL entry.");
 }ImGui::End();
 if(consoleDockId!=0)ImGui::SetNextWindowDockID(consoleDockId,ImGuiCond_FirstUseEver);
 if(ImGui::Begin("GOOL State Map",&showGoolStateMap_,flags)){
  ImGui::Text("State map: %zu entries",gool->stateMap.size());
  if(!gool->stateMap.empty()&&ImGui::BeginTable("GOOLStateMapV2",2,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollY)){
   ImGui::TableSetupColumn("Index",ImGuiTableColumnFlags_WidthFixed,75.0f);ImGui::TableSetupColumn("Mapped value",ImGuiTableColumnFlags_WidthFixed,150.0f);ImGui::TableHeadersRow();
   for(std::size_t i=0;i<gool->stateMap.size();++i){ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",i);ImGui::TableSetColumnIndex(1);ImGui::Text("%d",gool->stateMap[i]);}ImGui::EndTable();
  }else ImGui::TextDisabled("No state-map entries in this GOOL entry.");
 }ImGui::End();
 if(consoleDockId!=0)ImGui::SetNextWindowDockID(consoleDockId,ImGuiCond_FirstUseEver);
 if(ImGui::Begin("GOOL State Descriptions",&showGoolStateDescriptions_,flags)){
  ImGui::Text("State descriptors: %zu",gool->stateDescriptors.size());
  bool goolReferencesNeedRefresh=false;
  if(!gool->stateDescriptors.empty()&&ImGui::BeginTable("GOOLStateDescriptorsV2",10,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX|ImGuiTableFlags_ScrollY,ImVec2(0,190))){
   ImGui::TableSetupColumn("State flags",ImGuiTableColumnFlags_WidthFixed,115.0f);ImGui::TableSetupColumn("Block flags",ImGuiTableColumnFlags_WidthFixed,115.0f);ImGui::TableSetupColumn("GOOL index",ImGuiTableColumnFlags_WidthFixed,90.0f);ImGui::TableSetupColumn("Event hook",ImGuiTableColumnFlags_WidthFixed,95.0f);ImGui::TableSetupColumn("Transition hook",ImGuiTableColumnFlags_WidthFixed,125.0f);ImGui::TableSetupColumn("Code hook",ImGuiTableColumnFlags_WidthFixed,90.0f);ImGui::TableSetupColumn("Referenced EID",ImGuiTableColumnFlags_WidthFixed,185.0f);ImGui::TableSetupColumn("GOOL reference",ImGuiTableColumnFlags_WidthFixed,125.0f);ImGui::TableSetupColumn("Target",ImGuiTableColumnFlags_WidthFixed,155.0f);ImGui::TableSetupColumn("Edit",ImGuiTableColumnFlags_WidthFixed,48.0f);ImGui::TableHeadersRow();
   static int selectedExternalDescriptor=0;
   selectedExternalDescriptor=std::clamp(selectedExternalDescriptor,0,static_cast<int>(gool->stateDescriptors.size()-1));
   for(std::size_t i=0;i<gool->stateDescriptors.size();++i){
    auto d=gool->stateDescriptors[i];const auto*reference=i<gool->stateReferences.size()?&gool->stateReferences[i]:nullptr;bool changed=false;
    ImGui::TableNextRow();ImGui::PushID(static_cast<int>(i));
    
    ImGui::TableSetColumnIndex(0);std::uint32_t stateFlags=static_cast<std::uint32_t>(d.stateFlags);if(ImGui::InputScalar("##stateFlags",ImGuiDataType_U32,&stateFlags,nullptr,nullptr,"%08X")){d.stateFlags=static_cast<std::int32_t>(stateFlags);changed=true;}
    ImGui::TableSetColumnIndex(1);std::uint32_t blockFlags=static_cast<std::uint32_t>(d.blockFlags);if(ImGui::InputScalar("##blockFlags",ImGuiDataType_U32,&blockFlags,nullptr,nullptr,"%08X")){d.blockFlags=static_cast<std::int32_t>(blockFlags);changed=true;}
    ImGui::TableSetColumnIndex(2);std::int16_t goolIndex=d.goolIndex;if(ImGui::InputScalar("##goolIndex",ImGuiDataType_S16,&goolIndex)){d.goolIndex=goolIndex;changed=true;}
    ImGui::TableSetColumnIndex(3);std::int16_t eventHook=d.eventHook;if(ImGui::InputScalar("##eventHook",ImGuiDataType_S16,&eventHook)){d.eventHook=eventHook;changed=true;}
    ImGui::TableSetColumnIndex(4);std::int16_t transHook=d.transHook;if(ImGui::InputScalar("##transHook",ImGuiDataType_S16,&transHook)){d.transHook=transHook;changed=true;}
    ImGui::TableSetColumnIndex(5);std::int16_t codeHook=d.codeHook;if(ImGui::InputScalar("##codeHook",ImGuiDataType_S16,&codeHook)){d.codeHook=codeHook;changed=true;}
    if(changed&&nsf_.setGoolStateDescriptor(static_cast<std::size_t>(activeGoolChunk_),static_cast<std::size_t>(activeGoolEntry_),i,d))goolReferencesNeedRefresh=true;
    ImGui::TableSetColumnIndex(6);reference=i<gool->stateReferences.size()?&gool->stateReferences[i]:nullptr;
    if(reference&&reference->status!=Crash::NsfGoolStateReferenceStatus::InvalidDataIndex){const bool external=reference->status==Crash::NsfGoolStateReferenceStatus::External||reference->status==Crash::NsfGoolStateReferenceStatus::Ambiguous;if(Crash::isValidEid(reference->eid)){if(external)ImGui::TextColored(ImVec4(.25f,.85f,1.0f,1.0f),"%08X (%s)",reference->eid,Crash::eidToEName(reference->eid).c_str());else ImGui::Text("%08X (%s)",reference->eid,Crash::eidToEName(reference->eid).c_str());}else ImGui::Text("0x%08X",reference->eid);}else ImGui::TextDisabled("-");
    ImGui::TableSetColumnIndex(7);if(!reference)ImGui::TextDisabled("Unavailable");else{const char*status=reference->status==Crash::NsfGoolStateReferenceStatus::InvalidDataIndex?"Invalid data index":reference->status==Crash::NsfGoolStateReferenceStatus::Local?"Local":reference->status==Crash::NsfGoolStateReferenceStatus::External?"External":"Ambiguous";ImGui::TextUnformatted(status);}
    ImGui::TableSetColumnIndex(8);if(reference&&reference->targetFound&&reference->status==Crash::NsfGoolStateReferenceStatus::Local)ImGui::TextUnformatted("This entry");else if(reference&&reference->targetFound)ImGui::Text("Chunk %03zu / Entry %03zu",reference->targetChunkIndex,reference->targetEntryIndex);else if(reference&&reference->status==Crash::NsfGoolStateReferenceStatus::External)ImGui::TextDisabled("Not in this NSF");else ImGui::TextDisabled("-");
     ImGui::TableSetColumnIndex(9);if(ImGui::Button(("Edit##descriptor_edit_"+std::to_string(i)).c_str()))selectedExternalDescriptor=static_cast<int>(i);
     ImGui::PopID();
    }ImGui::EndTable();
   ImGui::Separator();
   ImGui::Text("External GOOL target — descriptor %d",selectedExternalDescriptor);
   ImGui::TextDisabled("Use the Edit button in the table to choose which descriptor to modify.");
   const auto&selectedDescriptor=gool->stateDescriptors[static_cast<std::size_t>(selectedExternalDescriptor)];
   const bool validPoolIndex=selectedDescriptor.goolIndex>=0&&static_cast<std::size_t>(selectedDescriptor.goolIndex)<gool->dataPool.size();
   int externalIndex=selectedDescriptor.goolIndex;
   ImGui::SetNextItemWidth(180.0f);
   if(ImGui::InputInt("Data Pool index",&externalIndex)&&externalIndex>=0&&externalIndex<=32767&&static_cast<std::size_t>(externalIndex)<gool->dataPool.size()){
    auto edited=selectedDescriptor;edited.goolIndex=static_cast<std::int16_t>(externalIndex);
    if(nsf_.setGoolStateDescriptor(static_cast<std::size_t>(activeGoolChunk_),static_cast<std::size_t>(activeGoolEntry_),static_cast<std::size_t>(selectedExternalDescriptor),edited))goolReferencesNeedRefresh=true;
   }
   if(validPoolIndex){
    const std::size_t poolIndex=static_cast<std::size_t>(selectedDescriptor.goolIndex);
    std::uint32_t targetEid=static_cast<std::uint32_t>(gool->dataPool[poolIndex]);
    ImGui::TextDisabled("Choose a loaded GOOL, or enter an EID manually. Selecting this GOOL makes the reference local.");
    std::map<std::uint32_t,std::size_t> targetCounts;
    std::map<std::uint32_t,std::pair<std::size_t,std::size_t>> targetLocations;
    for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
     const auto&targetChunk=nsf_.chunks()[ci];
     if(targetChunk.type!=0||!targetChunk.entryTableValid)continue;
     for(std::size_t ei=0;ei<targetChunk.entries.size();++ei){
      const auto&targetEntry=targetChunk.entries[ei];
      if(!targetEntry.valid||targetEntry.type!=11)continue;
      ++targetCounts[targetEntry.eid];
      targetLocations.try_emplace(targetEntry.eid,ci,ei);
     }
    }
    std::vector<std::uint32_t> targetEids{goolEid};
    std::vector<std::string> targetLabels;
    char localEid[9];std::snprintf(localEid,sizeof(localEid),"%08X",goolEid);
    targetLabels.push_back("Local — "+Crash::eidToEName(goolEid)+" (0x"+std::string(localEid)+", this entry)");
    int selectedTarget=0;
    for(const auto&[eid,count]:targetCounts){
     if(eid==goolEid||count!=1)continue;
     const auto location=targetLocations.at(eid);
     char targetHex[9];std::snprintf(targetHex,sizeof(targetHex),"%08X",eid);
     char targetLabel[256];
     std::snprintf(targetLabel,sizeof(targetLabel),"%s (0x%s) — Chunk %zu, Entry %zu%s",
      Crash::eidToEName(eid).c_str(),targetHex,location.first,location.second,
      nsf_.chunks()[location.first].entries[location.second].gool.decoded?"":" (not decoded)");
     targetEids.push_back(eid);targetLabels.emplace_back(targetLabel);
     if(eid==targetEid)selectedTarget=static_cast<int>(targetEids.size()-1);
    }
    if(targetEid!=goolEid&&std::find(targetEids.begin()+1,targetEids.end(),targetEid)==targetEids.end()){
     const bool ambiguous=targetCounts.contains(targetEid)&&targetCounts[targetEid]>1;
     targetEids.push_back(targetEid);
     char unresolvedLabel[96];
     std::snprintf(unresolvedLabel,sizeof(unresolvedLabel),ambiguous?"Ambiguous target — 0x%08X":"Custom / unresolved — 0x%08X",targetEid);
     targetLabels.emplace_back(unresolvedLabel);
     selectedTarget=static_cast<int>(targetEids.size()-1);
    }
    std::vector<const char*> targetLabelPointers;
    targetLabelPointers.reserve(targetLabels.size());
    for(const auto&label:targetLabels)targetLabelPointers.push_back(label.c_str());
    ImGui::SetNextItemWidth(360.0f);
    if(ImGui::Combo("External GOOL target",&selectedTarget,targetLabelPointers.data(),static_cast<int>(targetLabelPointers.size()))){
     targetEid=targetEids[static_cast<std::size_t>(selectedTarget)];
     if(nsf_.setGoolDataPoolWord(static_cast<std::size_t>(activeGoolChunk_),static_cast<std::size_t>(activeGoolEntry_),poolIndex,targetEid))goolReferencesNeedRefresh=true;
    }
    ImGui::SetNextItemWidth(220.0f);
    if(ImGui::InputScalar("Custom EID / override",ImGuiDataType_U32,&targetEid,nullptr,nullptr,"%08X")){
     if(nsf_.setGoolDataPoolWord(static_cast<std::size_t>(activeGoolChunk_),static_cast<std::size_t>(activeGoolEntry_),poolIndex,targetEid))goolReferencesNeedRefresh=true;
    }
    ImGui::TextDisabled("Data Pool word %zu is shared by every descriptor using index %d.",poolIndex,static_cast<int>(selectedDescriptor.goolIndex));
   }else ImGui::TextDisabled("This descriptor has an invalid Data Pool index. Select a valid index above to assign a GOOL target.");
  }else ImGui::TextDisabled("No state descriptors in this GOOL entry.");
  if(goolReferencesNeedRefresh)nsf_.decodeGools(nsfGoolVersion(gameVersion_));
 }ImGui::End();
 if(consoleDockId!=0)ImGui::SetNextWindowDockID(consoleDockId,ImGuiCond_FirstUseEver);
 if(ImGui::Begin("GOOL Frame Groups",&showGoolFrameGroups_,flags)){
   ImGui::Text("%s | Frame-group item: %zu bytes",Crash::eidToEName(goolEid).c_str(),gool->frameGroupBytes);
   ImGui::TextDisabled("Index columns are item-relative offsets and are read-only. EID is editable; Frames and Interpolated are editable for supported vertex groups.");
   if(!gool->frameGroupError.empty()){
    ImGui::TextColored(ImVec4(1.0f,.45f,.35f,1.0f),"Frame-group decoding failed: %s",gool->frameGroupError.c_str());
   }else if(gool->frameGroups.empty()){
    if(gool->frameGroupsDecoded)ImGui::TextDisabled("The frame-group item is empty.");
    else ImGui::TextDisabled("This GOOL entry has no decoded frame-group item.");
   }else{
    if(frameGroupEidBuffers_.size()!=gool->frameGroups.size()){
     frameGroupEidBuffers_.resize(gool->frameGroups.size());
     for(std::size_t i=0;i<gool->frameGroups.size();++i){const auto name=Crash::eidToEName(gool->frameGroups[i].eid);std::snprintf(frameGroupEidBuffers_[i].data(),frameGroupEidBuffers_[i].size(),"%s",name.c_str());}
    }
    if(ImGui::BeginTable("GOOLFrameGroupsV2",5,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX|ImGuiTableFlags_ScrollY)){
     ImGui::TableSetupColumn("Index",ImGuiTableColumnFlags_WidthFixed,70.0f);
     ImGui::TableSetupColumn("Index (Alt)",ImGuiTableColumnFlags_WidthFixed,100.0f);
     ImGui::TableSetupColumn("EID",ImGuiTableColumnFlags_WidthFixed,115.0f);
     ImGui::TableSetupColumn("Frames",ImGuiTableColumnFlags_WidthFixed,115.0f);
     ImGui::TableSetupColumn("Interpolated",ImGuiTableColumnFlags_WidthFixed,105.0f);
     ImGui::TableHeadersRow();
     for(std::size_t i=0;i<gool->frameGroups.size();++i){
      const auto&group=gool->frameGroups[i];
      const std::size_t index=group.byteOffset/4U;
      ImGui::TableNextRow();ImGui::PushID(static_cast<int>(i));
      ImGui::TableSetColumnIndex(0);
      if(index>64U)ImGui::Text("0x%zX",index);else ImGui::Text("%zu",index);
      ImGui::SetItemTooltip("Group type %u | item-relative offset 0x%zX",static_cast<unsigned>(group.type),group.byteOffset);
      ImGui::TableSetColumnIndex(1);ImGui::Text("0x%zX00",index);
      ImGui::TableSetColumnIndex(2);
      ImGui::SetNextItemWidth(-1.0f);
      if(ImGui::InputText("##eid",frameGroupEidBuffers_[i].data(),frameGroupEidBuffers_[i].size(),ImGuiInputTextFlags_CharsNoBlank)){
       try{
        const auto eid=Crash::eNameToEid(frameGroupEidBuffers_[i].data());
        if(!nsf_.setGoolFrameGroupEid(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),i,eid))status_="Could not write the Frame Group EID.";
       }catch(const std::invalid_argument&){status_="Frame Group EID must be a valid five-character EName.";}
      }
      ImGui::TableSetColumnIndex(3);
      if(group.type==1U){
       int frames=static_cast<int>(group.frameCount);
       ImGui::SetNextItemWidth(-1.0f);
       if(ImGui::InputInt("##frames",&frames,1,10)){
        if(frames>=0&&frames<=255){
         if(!nsf_.setGoolFrameGroupFrameCount(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),i,static_cast<std::uint16_t>(frames)))status_="Could not write the Frame Group frame count.";
        }else status_="Frame Group frame count must be between 0 and 255.";
       }
      }else ImGui::TextDisabled("%d",static_cast<int>(group.frameCount));
      ImGui::TableSetColumnIndex(4);
      if(group.type==1U){
       bool interpolated=group.interpolated;
       if(ImGui::Checkbox("##interpolated",&interpolated)){
        if(!nsf_.setGoolFrameGroupInterpolated(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),i,interpolated))status_="Could not write the Frame Group interpolation flag.";
       }
      }else ImGui::TextDisabled("-");
      ImGui::PopID();
     }
     ImGui::EndTable();
    }
   }
  }ImGui::End();focusGoolDataPool_=false;
}

void EditorUI::drawAnimationTimeline(){
 const Crash::NsfEntry*animationEntry=nullptr;
 if(nsfValid_&&animationViewerChunk_>=0&&static_cast<std::size_t>(animationViewerChunk_)<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
  if(chunk.type==0&&animationViewerEntry_>=0&&static_cast<std::size_t>(animationViewerEntry_)<chunk.entries.size()){
   const auto&entry=chunk.entries[static_cast<std::size_t>(animationViewerEntry_)];
   if(entry.valid&&entry.type==1&&entry.animation.decoded)animationEntry=&entry;
  }
 }
 animationHalfSpeed_=false;
 if(animationEntry){
  const auto&frames=animationEntry->animation.frames;
  if(!frames.empty()){
   const int lastFrame=static_cast<int>(frames.size()-1U);
   for(const auto&chunk:nsf_.chunks()){
    if(!chunk.entryTableValid)continue;
    for(const auto&entry:chunk.entries){
     if(!entry.valid||!entry.gool.frameGroupsDecoded)continue;
     for(const auto&group:entry.gool.frameGroups){
      if(group.type==1U&&group.eid==animationEntry->eid){animationHalfSpeed_=group.interpolated;break;}
     }
     if(animationHalfSpeed_)break;
    }
    if(animationHalfSpeed_)break;
   }
   if(!animationPlaying_)animationPlaybackFrame_=std::clamp(animationPlaybackFrame_,0.0,static_cast<double>(lastFrame));
   else if(animationPlaybackFrame_>=static_cast<double>(frames.size()))animationPlaybackFrame_=std::fmod(animationPlaybackFrame_,static_cast<double>(frames.size()));
   if(animationPlaying_&&frames.size()>1U){
    const double gameFps=editorPreferences.palRegion?25.0:30.0;
    const double fullSpeedFps=editorPreferences.palRegion?50.0:60.0;
    const double frameRate=editorPreferences.animationRefreshRateMode?fullSpeedFps:gameFps;
    const double frameInterval=1.0/frameRate;
    animationFrameTimer_+=std::max(0.0f,ImGui::GetIO().DeltaTime);
    const auto elapsedTicks=static_cast<std::size_t>(animationFrameTimer_/frameInterval);
    if(elapsedTicks>0U){
     animationFrameTimer_-=static_cast<float>(static_cast<double>(elapsedTicks)*frameInterval);
     const double frameStep=animationHalfSpeed_?0.5:1.0;
     animationPlaybackFrame_=std::fmod(animationPlaybackFrame_+static_cast<double>(elapsedTicks)*frameStep,static_cast<double>(frames.size()));
    }
   }
   animationFrame_=std::clamp(static_cast<int>(std::floor(animationPlaybackFrame_)),0,lastFrame);
  }
 }
 if(!ImGui::Begin("Animation Timeline")){ImGui::End();return;}
 if(!animationEntry||animationEntry->animation.frames.empty()){
  ImGui::TextDisabled("Select a decoded Type 1 Animation entry in the Resource Hierarchy to use the timeline.");
  ImGui::End();return;
 }
 const auto&frames=animationEntry->animation.frames;
 int lastFrame=static_cast<int>(frames.size()-1U);
 ImGui::Text("%s",Crash::eidToEName(animationEntry->eid).c_str());
 ImGui::SameLine();ImGui::TextDisabled("%zu frames",frames.size());
 ImGui::SameLine();
 if(ImGui::SmallButton(animationPlaying_?"Pause":"Play")){animationPlaying_=!animationPlaying_;animationFrameTimer_=0.0f;}
 ImGui::SameLine();
 if(ImGui::SmallButton("|<")){animationPlaying_=false;animationFrame_=0;animationPlaybackFrame_=0.0;animationFrameTimer_=0.0f;}
 ImGui::SameLine();
 if(ImGui::SmallButton("<")){animationPlaying_=false;animationFrame_=std::max(0,animationFrame_-1);animationPlaybackFrame_=static_cast<double>(animationFrame_);animationFrameTimer_=0.0f;}
 ImGui::SameLine();
 if(ImGui::SmallButton(">")){animationPlaying_=false;animationFrame_=std::min(lastFrame,animationFrame_+1);animationPlaybackFrame_=static_cast<double>(animationFrame_);animationFrameTimer_=0.0f;}
 ImGui::SameLine();
 if(ImGui::SmallButton(">|")){animationPlaying_=false;animationFrame_=lastFrame;animationPlaybackFrame_=static_cast<double>(lastFrame);animationFrameTimer_=0.0f;}
 ImGui::SameLine();
 if(ImGui::SmallButton("Edit")){animationFrameEditorOpen_=true;animationFrameEditorFocus_=true;}
 ImGui::SameLine();
 if(ImGui::SmallButton("Append")){
  if(nsf_.appendAnimationFrame(static_cast<std::size_t>(animationViewerChunk_),static_cast<std::size_t>(animationViewerEntry_))){
   animationFrame_=static_cast<int>(frames.size()-1U);animationPlaybackFrame_=static_cast<double>(animationFrame_);
   animationPlaying_=false;animationFrameTimer_=0.0f;animationSelectedVertex_=-1;animationSelectedFace_=-1;animationHoveredFace_=-1;animationSelectedVertices_.clear();
   lastFrame=static_cast<int>(frames.size()-1U);status_="Appended a duplicate of the last animation frame.";
  }else if(nsf_.animationFrameEditNeedsNewChunk(static_cast<std::size_t>(animationViewerChunk_),static_cast<std::size_t>(animationViewerEntry_),frames.size()-1U)){
   chunkExpansionDialog_=true;chunkExpansionOperation_=1;chunkExpansionSourceChunk_=animationViewerChunk_;chunkExpansionSourceEntry_=animationViewerEntry_;chunkExpansionFrame_=frames.size()-1U;
  }else status_="Could not append an animation frame; the entry or chunk data is invalid.";
 }
 ImGui::SameLine();
 if(ImGui::SmallButton("Insert")){
  const std::size_t selected=static_cast<std::size_t>(std::clamp(animationFrame_,0,static_cast<int>(frames.size()-1U)));
  if(nsf_.insertAnimationFrameAfter(static_cast<std::size_t>(animationViewerChunk_),static_cast<std::size_t>(animationViewerEntry_),selected)){
   animationFrame_=static_cast<int>(selected+1U);animationPlaybackFrame_=static_cast<double>(animationFrame_);
   animationPlaying_=false;animationFrameTimer_=0.0f;animationSelectedVertex_=-1;animationSelectedFace_=-1;animationHoveredFace_=-1;animationSelectedVertices_.clear();
   lastFrame=static_cast<int>(frames.size()-1U);status_="Inserted a duplicate immediately after the selected animation frame.";
  }else if(nsf_.animationFrameEditNeedsNewChunk(static_cast<std::size_t>(animationViewerChunk_),static_cast<std::size_t>(animationViewerEntry_),selected)){
   chunkExpansionDialog_=true;chunkExpansionOperation_=2;chunkExpansionSourceChunk_=animationViewerChunk_;chunkExpansionSourceEntry_=animationViewerEntry_;chunkExpansionFrame_=selected;
  }else status_="Could not insert an animation frame; the entry or chunk data is invalid.";
 }
 ImGui::SameLine();
 if(frames.size()<=1U)ImGui::BeginDisabled();
 if(ImGui::SmallButton("Delete")){
  const std::size_t selected=static_cast<std::size_t>(std::clamp(animationFrame_,0,static_cast<int>(frames.size()-1U)));
  if(nsf_.deleteAnimationFrame(static_cast<std::size_t>(animationViewerChunk_),static_cast<std::size_t>(animationViewerEntry_),selected)){
   animationFrame_=std::min(static_cast<int>(selected),static_cast<int>(frames.size()-1U));animationPlaybackFrame_=static_cast<double>(animationFrame_);
   animationPlaying_=false;animationFrameTimer_=0.0f;animationSelectedVertex_=-1;animationSelectedFace_=-1;animationHoveredFace_=-1;animationSelectedVertices_.clear();
   lastFrame=static_cast<int>(frames.size()-1U);status_="Deleted the selected animation frame.";
  }else status_="Could not delete the selected animation frame.";
 }
 if(frames.size()<=1U)ImGui::EndDisabled();
 ImGui::SameLine();
 ImGui::Text("Frame %d / %d",animationFrame_+1,lastFrame+1);
 const double fractionalFrame=animationPlaybackFrame_-std::floor(animationPlaybackFrame_);
 if(fractionalFrame>0.001){ImGui::SameLine();ImGui::TextDisabled("Subframe %.2f",fractionalFrame);}
 ImGui::TextDisabled("Select a frame by clicking or dragging its marker.");
 const float trackWidth=std::max(1.0f,ImGui::GetContentRegionAvail().x);
 const float trackHeight=48.0f;
 ImGui::InvisibleButton("##AnimationTimelineTrack",ImVec2(trackWidth,trackHeight),ImGuiButtonFlags_MouseButtonLeft);
 const ImVec2 trackMin=ImGui::GetItemRectMin(),trackMax=ImGui::GetItemRectMax();
 const float sidePadding=std::min(12.0f,trackWidth*0.5f);
 const float dotStart=trackMin.x+sidePadding,dotEnd=trackMax.x-sidePadding;
 const float dotSpan=std::max(0.0f,dotEnd-dotStart);
 if(ImGui::IsItemActive()&&ImGui::IsMouseDown(ImGuiMouseButton_Left)){
  const float t=dotSpan>0.0f?std::clamp((ImGui::GetIO().MousePos.x-dotStart)/dotSpan,0.0f,1.0f):0.0f;
  animationFrame_=frames.size()>1U?std::clamp(static_cast<int>(std::lround(t*static_cast<float>(lastFrame))),0,lastFrame):0;
  animationPlaybackFrame_=static_cast<double>(animationFrame_);animationPlaying_=false;animationFrameTimer_=0.0f;
 }
 ImDrawList*timelineDraw=ImGui::GetWindowDrawList();
 const float centerY=(trackMin.y+trackMax.y)*0.5f;
 timelineDraw->AddLine(ImVec2(dotStart,centerY),ImVec2(dotEnd,centerY),IM_COL32(75,86,103,255),2.0f);
 const int dotStride=std::max(1,static_cast<int>((frames.size()+999U)/1000U));
 for(int i=0;i<static_cast<int>(frames.size());i+=dotStride){
  const float t=lastFrame>0?static_cast<float>(i)/static_cast<float>(lastFrame):0.5f;
  const ImVec2 center(dotStart+dotSpan*t,centerY);
  const bool selected=i==animationFrame_||(animationFrame_>=i&&animationFrame_<i+dotStride);
  timelineDraw->AddCircleFilled(center,selected?6.0f:3.5f,selected?IM_COL32(105,174,245,255):IM_COL32(153,166,184,255),12);
  if(selected)timelineDraw->AddCircle(center,9.0f,IM_COL32(105,174,245,150),16,1.5f);
 }
 const float playheadX=dotStart+(lastFrame>0?dotSpan*static_cast<float>(animationFrame_)/static_cast<float>(lastFrame):dotSpan*0.5f);
 timelineDraw->AddLine(ImVec2(playheadX,trackMin.y+3.0f),ImVec2(playheadX,trackMax.y-3.0f),IM_COL32(245,210,112,220),1.5f);
 ImGui::End();
}

void EditorUI::drawAnimationFrameEditor(){
 if(!animationFrameEditorOpen_)return;
 if(animationFrameEditorFocus_){ImGui::SetNextWindowFocus();animationFrameEditorFocus_=false;}
 if(!ImGui::Begin("Animation Frame Editor",&animationFrameEditorOpen_)){ImGui::End();return;}
 // This editor is hosted in a narrow dock; wrap explanatory text to its
 // content width instead of allowing long messages to run out of bounds.
 ImGui::PushTextWrapPos(0.0f);
 const std::size_t chunkIndex=animationViewerChunk_>=0?static_cast<std::size_t>(animationViewerChunk_):nsf_.chunks().size();
 const std::size_t entryIndex=animationViewerEntry_>=0?static_cast<std::size_t>(animationViewerEntry_):0U;
 const Crash::NsfEntry*animationEntry=nullptr;
 if(nsfValid_&&chunkIndex<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[chunkIndex];
  if(chunk.type==0&&entryIndex<chunk.entries.size()){
   const auto&entry=chunk.entries[entryIndex];
   if(entry.valid&&entry.type==1&&entry.animation.decoded)animationEntry=&entry;
  }
 }
 if(!animationEntry||animationEntry->animation.frames.empty()){
  ImGui::TextDisabled("Select an animation and choose a frame from its timeline.");
 }else{
  const auto&frames=animationEntry->animation.frames;
  const int frameIndex=std::clamp(animationFrame_,0,static_cast<int>(frames.size()-1U));
  const auto&frame=frames[static_cast<std::size_t>(frameIndex)];
  const std::uint32_t modelEid=animationEntry->animation.isCrash3?frame.linkedModelEid:frame.modelEid;
  ImGui::Text("Animation: %s",Crash::eidToEName(animationEntry->eid).c_str());
  ImGui::SameLine();ImGui::TextDisabled("Frame %d / %zu",frameIndex+1,frames.size());
  if(Crash::isValidEid(modelEid))ImGui::Text("Linked Model: %s (%08X)",Crash::eidToEName(modelEid).c_str(),modelEid);
  else ImGui::Text("Linked Model: %08X",modelEid);
  ImGui::Separator();
  ImGui::Text("Frame Properties");
  ImGui::TextDisabled("Changes are written directly to the NSF.");
  ImGui::Spacing();
  if(ImGui::BeginTable("##FrameHeaderFields",2,ImGuiTableFlags_SizingStretchProp)){
   ImGui::TableSetupColumn("Property",ImGuiTableColumnFlags_WidthFixed,92.0f);
   ImGui::TableSetupColumn("Value",ImGuiTableColumnFlags_WidthStretch);
   auto editShort=[&](const char*label,std::uint32_t field,std::int16_t current){
    int value=current;
    ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::AlignTextToFramePadding();ImGui::TextUnformatted(label);
    ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-1.0f);ImGui::PushID(static_cast<int>(field));
    if(ImGui::InputInt("##Value",&value,1,16)){
     if(value<std::numeric_limits<std::int16_t>::min()||value>std::numeric_limits<std::int16_t>::max())status_="Frame offsets and unknown values must fit in a signed 16-bit field.";
     else if(!nsf_.setAnimationFrameHeaderValue(chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),field,value))status_="Could not write the animation frame field.";
    }
    ImGui::PopID();
   };
   editShort("X Offset",0U,frame.xOffset);
   editShort("Y Offset",1U,frame.yOffset);
   editShort("Z Offset",2U,frame.zOffset);
   editShort("Unknown (0x06)",3U,frame.unknown);
   if(ImGui::IsItemHovered())ImGui::SetTooltip("Unidentified signed 16-bit animation-frame header value at byte offset 0x06. Its purpose is not yet verified.");
   if(!animationEntry->animation.isCrash3){
    if(!animationFrameModelEnameInitialized_||animationFrameModelEid_!=frame.modelEid||animationFrameModelEnameAnimationEid_!=animationEntry->eid||animationFrameModelEnameFrame_!=frameIndex){
     const std::string decodedModelEname=Crash::eidToEName(frame.modelEid);
     std::snprintf(animationFrameModelEname_,sizeof(animationFrameModelEname_),"%s",decodedModelEname.c_str());
     animationFrameModelEid_=frame.modelEid;animationFrameModelEnameAnimationEid_=animationEntry->eid;animationFrameModelEnameFrame_=frameIndex;animationFrameModelEnameInitialized_=true;
    }
    ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::AlignTextToFramePadding();ImGui::TextUnformatted("Model EID");
    ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-1.0f);
    if(ImGui::InputText("##ModelEID",animationFrameModelEname_,sizeof(animationFrameModelEname_),ImGuiInputTextFlags_CharsNoBlank)){
     try{
      const std::uint32_t editableModelEid=Crash::eNameToEid(animationFrameModelEname_);
      if(!nsf_.setAnimationFrameHeaderValue(chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),4U,static_cast<std::int32_t>(editableModelEid)))status_="Could not write the animation frame Model EID.";
      else animationFrameModelEid_=editableModelEid;
     }catch(const std::exception&){status_="Model EID must be a valid five-character decoded EID name.";}
    }
   }
   ImGui::EndTable();
  }
  if(animationEntry->animation.isCrash3)
   ImGui::TextDisabled("Crash 3 linked-model selection is supplied by GOOL frame groups; the raw frame model field is not edited here.");
  ImGui::Separator();
  ImGui::Text("Selected Vertex");
  if(animationSelectedVertex_>=0&&static_cast<std::size_t>(animationSelectedVertex_)<frame.vertices.size()){
   const auto selectedVertex=frame.vertices[static_cast<std::size_t>(animationSelectedVertex_)];
   if(animationSelectedVertices_.empty())animationSelectedVertices_.push_back(animationSelectedVertex_);
   ImGui::Text("Vertex Index: %d",animationSelectedVertex_);
   if(animationSelectedVertices_.size()>1U)ImGui::TextDisabled("%zu vertices selected — Shift-click points to add or remove",animationSelectedVertices_.size());
   int vertexValues[3]={selectedVertex.x,selectedVertex.y,selectedVertex.z};
   const int selectedCoordinate[3]={selectedVertex.x,selectedVertex.y,selectedVertex.z};
   const char*axisLabels[3]={"X","Y","Z"};
   const float vertexFieldWidth=ImGui::GetContentRegionAvail().x;
   for(std::size_t axis=0;axis<3U;++axis){
    ImGui::PushID(static_cast<int>(axis));
    ImGui::TextUnformatted(axisLabels[axis]);
    char selectedCoordinateId[64];std::snprintf(selectedCoordinateId,sizeof(selectedCoordinateId),"##SelectedVertexCoordinate_%zu_%zu_%zu_%zu",chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),axis);
    ImGui::SetNextItemWidth(vertexFieldWidth);
    if(ImGui::InputInt(selectedCoordinateId,&vertexValues[axis])){
     const std::int64_t delta=static_cast<std::int64_t>(vertexValues[axis])-selectedCoordinate[axis];
     std::vector<std::size_t> indices;
     std::vector<Crash::NsfAnimationVertex> targets;
     indices.reserve(animationSelectedVertices_.size());targets.reserve(animationSelectedVertices_.size());
     bool coordinateOverflow=false;
     for(const int selectedIndex:animationSelectedVertices_){
      if(selectedIndex<0||static_cast<std::size_t>(selectedIndex)>=frame.vertices.size())continue;
      const auto&source=frame.vertices[static_cast<std::size_t>(selectedIndex)];
      auto target=source;
      const std::int64_t current=axis==0U?source.x:axis==1U?source.y:source.z;
      const std::int64_t edited=current+delta;
      if(edited<std::numeric_limits<std::int32_t>::min()||edited>std::numeric_limits<std::int32_t>::max()){coordinateOverflow=true;break;}
      if(axis==0U)target.x=static_cast<std::int32_t>(edited);else if(axis==1U)target.y=static_cast<std::int32_t>(edited);else target.z=static_cast<std::int32_t>(edited);
      indices.push_back(static_cast<std::size_t>(selectedIndex));targets.push_back(target);
     }
     if(coordinateOverflow)status_="The edit exceeds the editor's supported coordinate precision.";
     else if(indices.size()!=animationSelectedVertices_.size()||!nsf_.setAnimationFrameVertices(chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),indices,targets))
      status_="Could not update the editable animation pose.";
    }
    ImGui::PopID();
   }
   ImGui::TextDisabled("Edits stay in the working pose. NSF coordinate and compression compatibility is checked when saving.");
  }else ImGui::TextDisabled("Click a vertex point in the 3D Animation Editor to inspect it.");
  ImGui::Separator();
  ImGui::Text("Frame Structure");
  ImGui::Text("Vertices: %u    Collisions: %u",frame.vertexCount,frame.collisionCount);
  ImGui::Text("Header Size: %u bytes    Special Vertices: %zu",frame.headerSize,frame.specialVertexCount);
  ImGui::TextDisabled("Header size and special-vertex count are derived from the frame layout and are read-only for now.");
  if(frame.verticesEdited){
   std::size_t outsideComponents=0;
   for(const auto&v:frame.vertices){const std::int32_t values[3]={v.x,v.y,v.z};for(const auto value:values)if(value<0||value>255)++outsideComponents;}
   ImGui::TextColored(ImVec4(0.95f,0.72f,0.28f,1.0f),"Working pose has unsaved edits.");
   if(outsideComponents>0U)ImGui::TextWrapped("%zu coordinate components are outside the Crash 2 0–255 frame-byte range. Save will try to rebase the frame without changing its displayed pose; it will report if the span or signed 16-bit offsets cannot represent it.",outsideComponents);
   else ImGui::TextWrapped("The original compressed frame data stays untouched while editing. Save can widen the linked model's shared delta widths when that can be done safely across its frames.");
  }
  ImGui::Separator();
  ImGui::Text("Collision Records");
  if(frame.collisions.empty())ImGui::TextDisabled("This frame has no collision records.");
  for(std::size_t ci=0;ci<frame.collisions.size();++ci){
   ImGui::PushID(static_cast<int>(ci));
   const auto&collision=frame.collisions[ci];
   char title[64];std::snprintf(title,sizeof(title),"Collision %zu",ci+1U);
   if(ImGui::CollapsingHeader(title)){
    if(ImGui::BeginTable("##CollisionFields",2,ImGuiTableFlags_SizingStretchProp)){
     ImGui::TableSetupColumn("Property",ImGuiTableColumnFlags_WidthFixed,92.0f);
     ImGui::TableSetupColumn("Value",ImGuiTableColumnFlags_WidthStretch);
     auto editCollisionValue=[&](const char*name,const char*id,std::size_t valueIndex){
      int value=collision.values[valueIndex];
      ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::AlignTextToFramePadding();ImGui::TextUnformatted(name);
      ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-1.0f);
      if(ImGui::InputInt(id,&value)){
       if(!nsf_.setAnimationFrameCollisionValue(chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),ci,valueIndex,value))status_="Could not write a collision value.";
      }
     };
     editCollisionValue("U","##CollisionU",0U);
     const char*rowNames[]={"Offset","Point 1","Point 2"};
     for(std::size_t row=0;row<3U;++row){
      for(std::size_t axis=0;axis<3U;++axis){
       const std::size_t valueIndex=1U+row*3U+axis;
       const char*axisName=axis==0U?"X":axis==1U?"Y":"Z";
       char name[32],id[48];std::snprintf(name,sizeof(name),"%s %s",rowNames[row],axisName);
       std::snprintf(id,sizeof(id),"##Collision%zu%s",row,axisName);
       editCollisionValue(name,id,valueIndex);
      }
     }
     ImGui::EndTable();
    }
   }
   ImGui::PopID();
  }
  ImGui::Separator();
  ImGui::Text("Decoded Vertices");
  if(!frame.verticesDecoded)ImGui::TextDisabled("Vertices are not decoded: %s",frame.vertexError.c_str());
  else{
   ImGui::TextDisabled("%zu vertices decoded. Select a point above to edit its frame-space coordinates.",frame.vertices.size());
   const std::size_t showCount=std::min<std::size_t>(frame.vertices.size(),static_cast<std::size_t>(std::max(0,static_cast<int>(frame.specialVertexCount))));
   if(showCount>0U&&ImGui::BeginTable("##SpecialVertices",4,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_ScrollY,ImVec2(0.0f,140.0f))){
    ImGui::TableSetupColumn("Index");ImGui::TableSetupColumn("X");ImGui::TableSetupColumn("Y");ImGui::TableSetupColumn("Z");ImGui::TableHeadersRow();
    for(std::size_t vi=0;vi<showCount;++vi){
     ImGui::PushID(static_cast<int>(vi));ImGui::TableNextRow();
     ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",vi);
     for(std::size_t axis=0;axis<3U;++axis){
      ImGui::TableSetColumnIndex(static_cast<int>(axis+1U));
      int value=axis==0U?frame.vertices[vi].x:axis==1U?frame.vertices[vi].y:frame.vertices[vi].z;
      ImGui::PushID(static_cast<int>(axis));
      char coordinateId[64];std::snprintf(coordinateId,sizeof(coordinateId),"##SpecialVertexCoordinate_%zu_%zu_%zu_%zu_%zu",chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),vi,axis);
      ImGui::SetNextItemWidth(-1.0f);
      if(ImGui::InputInt(coordinateId,&value,1,8)){
       if(!nsf_.setAnimationFrameVertex(chunkIndex,entryIndex,static_cast<std::size_t>(frameIndex),vi,axis,value))status_="Could not update the editable special-vertex pose.";
      }
      ImGui::PopID();
     }
     ImGui::PopID();
    }
    ImGui::EndTable();
   }
  }
 }
 ImGui::PopTextWrapPos();
 ImGui::End();
}

void EditorUI::drawAnimationViewer(){
 if(animationDockId_!=0)ImGui::SetNextWindowDockID(animationDockId_,ImGuiCond_FirstUseEver);
 if(!ImGui::Begin("3D Animation Editor",nullptr,ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoScrollWithMouse)){ImGui::End();return;}
 auto showEmptyViewerState=[](const char*heading,const char*message){
  ImGui::BeginChild("AnimationViewerEmptyState",ImVec2(0.0f,0.0f),false);
  const ImVec2 available=ImGui::GetContentRegionAvail();
  const float wrapWidth=std::max(120.0f,available.x*0.78f);
  const ImVec2 messageSize=ImGui::CalcTextSize(message,nullptr,false,wrapWidth);
  const float blockHeight=ImGui::GetTextLineHeightWithSpacing()+ImGui::GetStyle().ItemSpacing.y+messageSize.y;
  ImGui::SetCursorPosY(std::max(ImGui::GetCursorPosY(),(available.y-blockHeight)*0.5f));
  ImGui::SetCursorPosX(std::max(0.0f,(available.x-wrapWidth)*0.5f));
  ImGui::TextDisabled("%s",heading);
  ImGui::SetCursorPosX(std::max(0.0f,(available.x-wrapWidth)*0.5f));
  ImGui::PushTextWrapPos(ImGui::GetCursorPosX()+wrapWidth);
  ImGui::TextWrapped("%s",message);
  ImGui::PopTextWrapPos();
  ImGui::EndChild();
 };
 const Crash::NsfEntry*animationEntry=nullptr;
 if(nsfValid_&&animationViewerChunk_>=0&&static_cast<std::size_t>(animationViewerChunk_)<nsf_.chunks().size()){
  const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
  if(chunk.type==0&&animationViewerEntry_>=0&&static_cast<std::size_t>(animationViewerEntry_)<chunk.entries.size()){
   const auto&entry=chunk.entries[static_cast<std::size_t>(animationViewerEntry_)];
   if(entry.valid&&entry.type==1&&entry.animation.decoded)animationEntry=&entry;
  }
 }
 if(!animationEntry){
  showEmptyViewerState("No animation selected","Select a decoded Type 1 Animation entry in the Resource Hierarchy to preview it here.");
  ImGui::End();return;
 }
 const auto&animation=animationEntry->animation;
 if(animation.frames.empty()){
  showEmptyViewerState("Empty animation","This animation contains no frames.");
  ImGui::End();return;
 }
 auto findModel=[&](std::uint32_t eid)->const Crash::NsfModel*{
  if(!Crash::isValidEid(eid))return nullptr;
  for(const auto&chunk:nsf_.chunks())if(chunk.type==0&&chunk.entryTableValid)
   for(const auto&entry:chunk.entries)
    if(entry.valid&&entry.type==2&&entry.eid==eid&&entry.model.decoded)return &entry.model;
  return nullptr;
 };
 struct AnimationPoint{float x,y,z;AnimationPoint(float px,float py,float pz):x(px),y(py),z(pz){}};
 auto transformVertex=[](const Crash::NsfAnimationVertex&v,const Crash::NsfAnimationFrame&frame,const Crash::NsfModel*model,bool includeFrameOffset=true){
  constexpr float fallbackScale=1.0f/128.0f;
  constexpr float modelScale=3200.0f*128.0f;
  const float sx=model?static_cast<float>(model->scaleX)/modelScale:fallbackScale;
  const float sy=model?static_cast<float>(model->scaleY)/modelScale:fallbackScale;
  const float sz=model?static_cast<float>(model->scaleZ)/modelScale:fallbackScale;
  // CrashEdit-RE's animation path swaps Y/Z, adds the frame translation,
  // then applies the linked model's per-axis scale.
  return AnimationPoint(
   (static_cast<float>(v.x)+(includeFrameOffset?static_cast<float>(frame.xOffset)/4.0f:0.0f))*sx,
   (static_cast<float>(v.z)+(includeFrameOffset?static_cast<float>(frame.yOffset)/4.0f:0.0f))*sy,
   (static_cast<float>(v.y)+(includeFrameOffset?static_cast<float>(frame.zOffset)/4.0f:0.0f))*sz
  );
 };
 const int lastFrame=static_cast<int>(animation.frames.size()-1U);
 if(!animationPlaying_)animationPlaybackFrame_=std::clamp(animationPlaybackFrame_,0.0,static_cast<double>(lastFrame));
 else if(animationPlaybackFrame_>=static_cast<double>(animation.frames.size()))animationPlaybackFrame_=std::fmod(animationPlaybackFrame_,static_cast<double>(animation.frames.size()));
 animationFrame_=static_cast<int>(std::floor(animationPlaybackFrame_));
 // Playback controls and the clock are owned by Animation Timeline.
 const bool animationHalfSpeed=animationHalfSpeed_;
 // The GOOL frame-group flag controls source-frame cadence independently of
 // this visual interpolation toggle. Blend only when the playback position is fractional.
 const double poseFramePosition=animationPlaybackFrame_+(animationInterpolate_&&animationPlaying_&&!animationHalfSpeed?0.5:0.0);
 const int poseFrameIndex=static_cast<int>(std::floor(poseFramePosition))%static_cast<int>(animation.frames.size());
 const auto&frame=animation.frames[static_cast<std::size_t>(poseFrameIndex)];
 const std::uint32_t linkedModelEid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
 const Crash::NsfModel*model=findModel(linkedModelEid);
 std::size_t linkedModelChunkIndex=0,linkedModelEntryIndex=0;bool linkedModelLocationValid=false;
 if(model){for(std::size_t ci=0;ci<nsf_.chunks().size()&&!linkedModelLocationValid;++ci){const auto&candidateChunk=nsf_.chunks()[ci];if(candidateChunk.type!=0)continue;for(std::size_t ei=0;ei<candidateChunk.entries.size();++ei){const auto&candidate=candidateChunk.entries[ei];if(candidate.valid&&candidate.type==2U&&candidate.eid==linkedModelEid&&candidate.model.decoded){linkedModelChunkIndex=ci;linkedModelEntryIndex=ei;linkedModelLocationValid=true;break;}}}}
 std::vector<AnimationPoint> displayPositions;
 if(frame.verticesDecoded){
  displayPositions.reserve(frame.vertices.size());
  for(const auto&vertex:frame.vertices)displayPositions.push_back(transformVertex(vertex,frame,model));
  const double fraction=poseFramePosition-std::floor(poseFramePosition);
  if(animationInterpolate_&&animationPlaying_&&fraction>0.0&&animation.frames.size()>1U){
   const auto&nextFrame=animation.frames[(static_cast<std::size_t>(poseFrameIndex)+1U)%animation.frames.size()];
   const std::uint32_t nextModelEid=animation.isCrash3?nextFrame.linkedModelEid:nextFrame.modelEid;
   if(nextFrame.verticesDecoded&&nextFrame.vertices.size()==frame.vertices.size()&&nextModelEid==linkedModelEid){
    for(std::size_t i=0;i<displayPositions.size();++i){
     const auto next=transformVertex(nextFrame.vertices[i],nextFrame,model);
     auto&current=displayPositions[i];
     current.x+=static_cast<float>((next.x-current.x)*fraction);
     current.y+=static_cast<float>((next.y-current.y)*fraction);
     current.z+=static_cast<float>((next.z-current.z)*fraction);
    }
   }
  }
 }
 ImGui::SameLine();
 if(Crash::isValidEid(linkedModelEid))ImGui::TextDisabled("Selected Model EID: %s",Crash::eidToEName(linkedModelEid).c_str());
 else ImGui::TextDisabled("Selected Model EID: %08X",linkedModelEid);
 ImGui::SameLine();
 // Animation format classification follows the linked Model position encoding.
 // specialVertexCount is a separate frame-layout property and is not this type.
 if(model)ImGui::TextColored(model->compressed?ImVec4(0.95f,0.72f,0.28f,1.0f):ImVec4(0.45f,0.82f,0.58f,1.0f),"Animation Type: %s",model->compressed?"Complex":"Normal");
 else ImGui::TextDisabled("Animation Type: Unknown (linked Model unavailable)");
 if(animationFrameBoundsVisible_){const int coordinateScale=animation.isCrash3?8:1;const int maximumCoordinate=255*coordinateScale;const bool insideGameRange=frame.verticesDecoded&&std::all_of(frame.vertices.begin(),frame.vertices.end(),[&](const Crash::NsfAnimationVertex&v){return v.x>=0&&v.y>=0&&v.z>=0&&v.x<=maximumCoordinate&&v.y<=maximumCoordinate&&v.z<=maximumCoordinate;});ImGui::SameLine();ImGui::TextColored(insideGameRange?ImVec4(0.45f,0.86f,0.52f,1.0f):ImVec4(0.96f,0.35f,0.32f,1.0f),"Boundary check: %s",insideGameRange?"inside 0–255":"outside 0–255");}
 {
  ImGui::SameLine();
  std::string currentAnimationLabel="No linked animation";
  if(animationViewerChunk_>=0&&static_cast<std::size_t>(animationViewerChunk_)<nsf_.chunks().size()){
   const auto&currentChunk=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
   if(currentChunk.type==0&&animationViewerEntry_>=0&&static_cast<std::size_t>(animationViewerEntry_)<currentChunk.entries.size()){
    const auto&currentEntry=currentChunk.entries[static_cast<std::size_t>(animationViewerEntry_)];
    if(currentEntry.valid&&currentEntry.type==1)currentAnimationLabel=Crash::eidToEName(currentEntry.eid);
   }
  }
  ImGui::SetNextItemWidth(230.0f);
  if(ImGui::BeginCombo("##ModelLinkedAnimation",currentAnimationLabel.c_str())){
   for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
    const auto&candidateChunk=nsf_.chunks()[ci];if(candidateChunk.type!=0||!candidateChunk.entryTableValid)continue;
    for(std::size_t ei=0;ei<candidateChunk.entries.size();++ei){
     const auto&candidate=candidateChunk.entries[ei];
     if(!candidate.valid||candidate.type!=1||!candidate.animation.decoded)continue;
     if(animationSelectionModel_){
      bool usesSelectedModel=false;
      for(const auto&candidateFrame:candidate.animation.frames){
       const std::uint32_t candidateModelEid=candidate.animation.isCrash3?candidateFrame.linkedModelEid:candidateFrame.modelEid;
       if(candidateModelEid==linkedModelEid){usesSelectedModel=true;break;}
      }
      if(!usesSelectedModel)continue;
     }
     const bool selected=animationViewerChunk_==static_cast<int>(ci)&&animationViewerEntry_==static_cast<int>(ei);
     const std::string label=Crash::eidToEName(candidate.eid)+"  ["+std::to_string(ci)+":"+std::to_string(ei)+"]";
     if(ImGui::Selectable(label.c_str(),selected)){
      animationViewerChunk_=static_cast<int>(ci);animationViewerEntry_=static_cast<int>(ei);
      if(!animationSelectionModel_){
       selectedChunk_=static_cast<int>(ci);selectedEntry_=static_cast<int>(ei);
       selectedEntity_=-1;selectedSpawn_=-1;openSelectedHierarchy_=true;
      }
      animationFrame_=0;animationPlaybackFrame_=0.0;animationFrameTimer_=0.0f;
      animationPlaying_=false;animationHalfSpeed_=false;animationCameraInitialized_=false;
     }
     if(selected)ImGui::SetItemDefaultFocus();
    }
   }
   ImGui::EndCombo();
  }
 }
 if(!frame.vertexError.empty())ImGui::TextColored(ImVec4(1.0f,.55f,.35f,1.0f),"%s",frame.vertexError.c_str());
 if(!frame.verticesDecoded)ImGui::TextDisabled("Frame vertices are not decoded.");
 else if(!model&&animation.isCrash3&&!Crash::isValidEid(linkedModelEid))ImGui::TextDisabled("No matching GOOL VertexGroup3 links this animation to a Model.");
 else if(!model)ImGui::TextDisabled("Linked Model resource is not present in this NSF.");
 else if(!model->polygonsDecoded)ImGui::TextDisabled("Model topology unavailable: %s",model->polygonError.c_str());
 else ImGui::TextDisabled("%zu vertices | %zu triangles | %zu collisions",frame.vertices.size(),model->triangles.size(),frame.collisions.size());
 // The mode controls are viewport overlays; keep the canvas origin unchanged.
  enum class VertexToolMode{FreeMove,AxisMove,Scale};
  struct VertexDragState{
   bool active=false;
   int mode=0,axis=-1,chunk=-1,entry=-1,frame=-1;
   ImVec2 mouseStart{};
   float pivotX=0.0f,pivotY=0.0f,pivotZ=0.0f;
   float pivotDepth=0.0f;
   std::vector<int> indices;
   std::vector<Crash::NsfAnimationVertex> original;
  };
  static VertexToolMode vertexToolMode=VertexToolMode::FreeMove;
  static VertexDragState vertexDrag;
  struct VertexBoxState{bool pending=false,active=false;ImVec2 start{},current{};bool add=false,subtract=false;};
  static VertexBoxState vertexBox;
  struct BoneRotationDragState{bool active=false;int chunk=-1,entry=-1,frame=-1,bone=-1,axis=-1;float startAngle=0.0f;AnimationPoint pivot{0.0f,0.0f,0.0f};AnimationPoint rotationAxis{1.0f,0.0f,0.0f};std::vector<int> indices;std::vector<Crash::NsfAnimationVertex> original,allOriginal;std::array<float,3> initialEuler{};std::array<std::int16_t,3> initialOffsets{},restOffsets{};};
  static BoneRotationDragState boneRotationDrag;
  struct CollisionDragState{bool active=false;int mode=0,axis=-1,chunk=-1,entry=-1,frame=-1;ImVec2 mouseStart{};float px=0,py=0,pz=0,depth=0;std::vector<std::pair<int,int>>faces;std::vector<Crash::NsfAnimationCollision>original;};
  static CollisionDragState collisionDrag;
  static std::vector<std::pair<int,int>>selectedCollisionFaces;
  static int selectedCollisionChunk=-1,selectedCollisionEntry=-1,selectedCollisionFrame=-1;

 static bool cameraPanelOpen=false;
 static float cameraPanelProgress=0.0f;
 static float cameraTargetYaw=0.0f,cameraTargetPitch=0.261799f;
 auto setAnimationCameraView=[&](int view,bool opposite=false){
  constexpr float halfPi=1.570796327f,pi=3.141592654f;
  switch(view){
   case 1: cameraTargetYaw=opposite?pi:0.0f;cameraTargetPitch=0.0f;break;
   case 3: cameraTargetYaw=opposite?-halfPi:halfPi;cameraTargetPitch=0.0f;break;
   case 7: cameraTargetYaw=0.0f;cameraTargetPitch=opposite?-halfPi:halfPi;break;
   default: break;
  }
 };
 const ImVec2 canvasMin=ImGui::GetCursorScreenPos();
 ImVec2 canvasSize=ImGui::GetContentRegionAvail();canvasSize.x=std::max(canvasSize.x,1.0f);canvasSize.y=std::max(canvasSize.y,1.0f); 
 const ImGuiIO& cameraPanelIo=ImGui::GetIO();
 // Dock the guide to the viewport itself and use its full vertical extent.
 const float cameraPanelWidth=std::min(canvasSize.x,std::max(240.0f,canvasSize.x*0.27f));
 const float cameraPanelHeight=canvasSize.y;
 const ImVec2 cameraGuideButtonMin(canvasMin.x+canvasSize.x-112.0f,canvasMin.y+8.0f);
 const ImVec2 cameraGuideButtonMax(cameraGuideButtonMin.x+100.0f,cameraGuideButtonMin.y+27.0f);
 const bool cameraGuideButtonHover=cameraPanelIo.MousePos.x>=cameraGuideButtonMin.x&&cameraPanelIo.MousePos.x<=cameraGuideButtonMax.x&&cameraPanelIo.MousePos.y>=cameraGuideButtonMin.y&&cameraPanelIo.MousePos.y<=cameraGuideButtonMax.y;
 if(cameraGuideButtonHover&&ImGui::IsMouseClicked(ImGuiMouseButton_Left))cameraPanelOpen=!cameraPanelOpen;
 cameraPanelProgress+=( (cameraPanelOpen?1.0f:0.0f)-cameraPanelProgress)*std::min(1.0f,cameraPanelIo.DeltaTime*12.0f);
 if(std::fabs((cameraPanelOpen?1.0f:0.0f)-cameraPanelProgress)<0.001f)cameraPanelProgress=cameraPanelOpen?1.0f:0.0f;
 const float cameraPanelX=canvasMin.x+canvasSize.x-cameraPanelWidth*cameraPanelProgress;
 const ImVec2 cameraPanelMin(cameraPanelX,canvasMin.y);
 const ImVec2 cameraPanelMax(cameraPanelX+cameraPanelWidth,canvasMin.y+cameraPanelHeight);
 const bool cameraPanelHover=cameraPanelProgress>0.02f&&cameraPanelIo.MousePos.x>=cameraPanelMin.x&&cameraPanelIo.MousePos.x<=cameraPanelMax.x&&cameraPanelIo.MousePos.y>=cameraPanelMin.y&&cameraPanelIo.MousePos.y<=cameraPanelMax.y;
 const bool cameraPanelCloseHover=cameraPanelHover&&cameraPanelIo.MousePos.x>=cameraPanelMax.x-36.0f&&cameraPanelIo.MousePos.x<=cameraPanelMax.x-8.0f&&cameraPanelIo.MousePos.y>=cameraPanelMin.y+8.0f&&cameraPanelIo.MousePos.y<=cameraPanelMin.y+32.0f;
 if(cameraPanelCloseHover&&ImGui::IsMouseClicked(ImGuiMouseButton_Left))cameraPanelOpen=false;
 const ImVec2 cameraPresetStart(cameraPanelMin.x+16.0f,cameraPanelMin.y+76.0f);
 const float cameraPresetW=(cameraPanelWidth-44.0f)*0.5f;
 const char*cameraPresetNames[6]={"Front","Back","Right","Left","Top","Bottom"};
 const int cameraPresetViews[6]={1,1,3,3,7,7};
 const bool cameraPresetOpposite[6]={false,true,false,true,false,true};
 if(cameraPanelProgress>0.8f){
  for(int pi=0;pi<6;++pi){
   const int col=pi%2,row=pi/2;
   const ImVec2 mn(cameraPresetStart.x+float(col)*(cameraPresetW+8.0f),cameraPresetStart.y+float(row)*36.0f);
   const ImVec2 mx(mn.x+cameraPresetW,mn.y+28.0f);
   if(cameraPanelIo.MousePos.x>=mn.x&&cameraPanelIo.MousePos.x<=mx.x&&cameraPanelIo.MousePos.y>=mn.y&&cameraPanelIo.MousePos.y<=mx.y&&ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    setAnimationCameraView(cameraPresetViews[pi],cameraPresetOpposite[pi]);
  }
 }

 const ImVec2 toolbarMin(canvasMin.x+8.0f,canvasMin.y+8.0f);
 ImGui::SetCursorScreenPos(toolbarMin);
 ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,ImVec2(6.0f,4.0f));
 ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,3.0f);
 const bool toolbarButton=ImGui::InvisibleButton("##AnimationViewportToolbarMenu",ImVec2(28.0f,26.0f));
 const ImVec2 toolbarMax=ImGui::GetItemRectMax();
 const bool toolbarHovered=ImGui::IsItemHovered();
 if(toolbarHovered)ImGui::SetTooltip("Animation viewport settings");
 if(toolbarButton)ImGui::OpenPopup("AnimationViewportOptions");
 if(ImGui::BeginPopup("AnimationViewportOptions")){
  ImGui::TextUnformatted("Rendering");
  if(ImGui::MenuItem("Interpolate animation frames",nullptr,animationInterpolate_))animationInterpolate_=!animationInterpolate_;
  ImGui::MenuItem("Show Vertices",nullptr,&animationShowVertices_);
  if(ImGui::MenuItem("Collision Viewer",nullptr,&animationCollisionViewer_)){if(animationCollisionViewer_&&vertexToolMode==VertexToolMode::FreeMove)vertexToolMode=VertexToolMode::AxisMove;}
  ImGui::MenuItem("Disable Textures",nullptr,&animationTexturesDisabled_);
  ImGui::Separator();
  ImGui::TextUnformatted("Editing Guides");
  if(ImGui::MenuItem("Show Animation Coordinate Bounds",nullptr,&animationFrameBoundsVisible_))animationCameraInitialized_=false;

  ImGui::TextUnformatted("Playback timing");
  const char*gameSpeedLabel=editorPreferences.palRegion?"Game speed (25 FPS)":"Game speed (30 FPS)";
  const char*refreshSpeedLabel=editorPreferences.palRegion?"Full Speed (50 FPS)":"Full Speed (60 FPS)";
  if(ImGui::MenuItem(gameSpeedLabel,nullptr,!editorPreferences.animationRefreshRateMode))editorPreferences.animationRefreshRateMode=false;
  if(ImGui::MenuItem(refreshSpeedLabel,nullptr,editorPreferences.animationRefreshRateMode))editorPreferences.animationRefreshRateMode=true;
  if(ImGui::MenuItem("Textured (Hardware)",nullptr,!animationWireframe_))animationWireframe_=false;
  if(ImGui::MenuItem("Wireframe",nullptr,animationWireframe_))animationWireframe_=true;
  ImGui::Separator();
  ImGui::TextUnformatted("Camera movement speed");
  ImGui::SetNextItemWidth(180.0f);
  ImGui::SliderInt("##AnimationMovementSpeed",&editorPreferences.animationMoveSpeed,25,400,"%d%%");
  ImGui::EndPopup();
 }
 const ImVec2 boneButtonMin(canvasMin.x+8.0f,canvasMin.y+38.0f),boneButtonMax(boneButtonMin.x+28.0f,boneButtonMin.y+26.0f);
 ImGui::SetCursorScreenPos(boneButtonMin);
 const bool boneButtonClicked=ImGui::InvisibleButton("##AnimationBoneList",ImVec2(28.0f,26.0f));
 const bool boneButtonHovered=ImGui::IsItemHovered();
 if(boneButtonClicked)boneRigWindowOpen_=!boneRigWindowOpen_;
 if(boneButtonHovered)ImGui::SetTooltip("Bone List (B)");
 const ImVec2 textureButtonMin(canvasMin.x+42.0f,canvasMin.y+8.0f);
 const ImVec2 textureButtonMax(textureButtonMin.x+28.0f,textureButtonMin.y+26.0f);
 bool textureButtonHovered=false;
 if(animationFaceEditing_){
  ImGui::SetCursorScreenPos(textureButtonMin);
  const bool textureButtonClicked=ImGui::InvisibleButton("##AnimationTextureSelector",ImVec2(28.0f,26.0f));
  textureButtonHovered=ImGui::IsItemHovered();
  if(textureButtonClicked)animationTextureSelectorOpen_=!animationTextureSelectorOpen_;
  if(textureButtonHovered)ImGui::SetTooltip("Texture Selector (H)");
 }
 const ImVec2 modeToolbarStart(canvasMin.x+8.0f,canvasMin.y+68.0f);
 const ImVec2 faceButtonMin=modeToolbarStart,faceButtonMax(modeToolbarStart.x+28.0f,modeToolbarStart.y+26.0f);
 ImGui::SetCursorScreenPos(faceButtonMin);
 const bool faceModeClicked=ImGui::InvisibleButton("##AnimationFaceEditMode",ImVec2(28.0f,26.0f));
 const bool faceModeHovered=ImGui::IsItemHovered();
 if(faceModeClicked){animationFaceEditing_=true;animationHoveredFace_=-1;}
 if(faceModeHovered)ImGui::SetTooltip("Face Editing Mode (F)");
 const ImVec2 viewButtonMin(modeToolbarStart.x,modeToolbarStart.y+30.0f);
 const ImVec2 viewButtonMax(viewButtonMin.x+28.0f,viewButtonMin.y+26.0f);
 ImGui::SetCursorScreenPos(viewButtonMin);
 const bool viewModeClicked=ImGui::InvisibleButton("##AnimationViewMode",ImVec2(28.0f,26.0f));
 const bool viewModeHovered=ImGui::IsItemHovered();
 if(viewModeClicked){animationFaceEditing_=false;animationTextureSelectorOpen_=false;animationHoveredFace_=-1;}
 if(viewModeHovered)ImGui::SetTooltip("View Mode");
 const bool showVertexTransformToolbar=animationShowVertices_||animationCollisionViewer_||boneRigWindowOpen_;
 const bool showFreeMoveButton=(animationShowVertices_||boneRigWindowOpen_)&&!animationCollisionViewer_;
 const float axisMoveY=modeToolbarStart.y+(showFreeMoveButton?90.0f:60.0f);
 const ImVec2 freeMoveMin(modeToolbarStart.x,modeToolbarStart.y+60.0f),freeMoveMax(freeMoveMin.x+28.0f,freeMoveMin.y+26.0f);
 const ImVec2 axisMoveMin(modeToolbarStart.x,axisMoveY),axisMoveMax(axisMoveMin.x+28.0f,axisMoveMin.y+26.0f);
 const ImVec2 scaleMoveMin(modeToolbarStart.x,axisMoveY+30.0f),scaleMoveMax(scaleMoveMin.x+28.0f,scaleMoveMin.y+26.0f);
 const ImVec2 rotateMoveMin(modeToolbarStart.x,axisMoveY+60.0f),rotateMoveMax(rotateMoveMin.x+28.0f,rotateMoveMin.y+26.0f);
 bool freeMoveHovered=false,axisMoveHovered=false,scaleMoveHovered=false,rotateMoveHovered=false;
 if(showVertexTransformToolbar){
  if(showFreeMoveButton){
   ImGui::SetCursorScreenPos(freeMoveMin);const bool freeMoveClicked=ImGui::InvisibleButton("##AnimationFreeMove",ImVec2(28.0f,26.0f));freeMoveHovered=ImGui::IsItemHovered();
   if(freeMoveClicked)vertexToolMode=VertexToolMode::FreeMove;if(freeMoveHovered)ImGui::SetTooltip("Free Move — drag selected vertices in the view plane");
  }
  ImGui::SetCursorScreenPos(axisMoveMin);const bool axisMoveClicked=ImGui::InvisibleButton("##AnimationAxisMove",ImVec2(28.0f,26.0f));axisMoveHovered=ImGui::IsItemHovered();
  if(axisMoveClicked)vertexToolMode=vertexToolMode==VertexToolMode::AxisMove?VertexToolMode::FreeMove:VertexToolMode::AxisMove;if(axisMoveHovered)ImGui::SetTooltip(animationCollisionViewer_?"Axis Move — drag selected collision faces along their matching axes":"Axis Move — drag X/Y/Z gizmo handles for the selected vertices");
  ImGui::SetCursorScreenPos(scaleMoveMin);const bool scaleMoveClicked=ImGui::InvisibleButton("##AnimationScaleMove",ImVec2(28.0f,26.0f));scaleMoveHovered=ImGui::IsItemHovered();
  if(scaleMoveClicked)vertexToolMode=vertexToolMode==VertexToolMode::Scale?VertexToolMode::FreeMove:VertexToolMode::Scale;if(scaleMoveHovered)ImGui::SetTooltip(animationCollisionViewer_?"Scale — resize a pair of opposite selected faces symmetrically":"Scale — scale selected vertices symmetrically around their center");
 }
 if(!animationCollisionViewer_){
  ImGui::SetCursorScreenPos(rotateMoveMin);const bool rotateMoveClicked=ImGui::InvisibleButton("##AnimationRotateMove",ImVec2(28.0f,26.0f));rotateMoveHovered=ImGui::IsItemHovered();
  if(rotateMoveClicked)boneRigRotateMode_=!boneRigRotateMode_;
  if(rotateMoveHovered)ImGui::SetTooltip(boneRigRotateMode_?"Disable Rotation Tool":"Rotate selected vertices or the selected bone");
 }
 bool viewportToolbarOwnsMouse=toolbarHovered||boneButtonHovered||faceModeHovered||viewModeHovered||freeMoveHovered||axisMoveHovered||scaleMoveHovered||rotateMoveHovered||textureButtonHovered||ImGui::IsPopupOpen("AnimationViewportOptions")||animationTextureSelectorOpen_;
 viewportToolbarOwnsMouse=viewportToolbarOwnsMouse||cameraGuideButtonHover||cameraPanelHover;
 ImGui::PopStyleVar(2);
 ImGui::SetCursorScreenPos(canvasMin);
 ImGui::SetNextItemAllowOverlap();
 ImGui::InvisibleButton("AnimationViewerCanvas",canvasSize,ImGuiButtonFlags_MouseButtonLeft|ImGuiButtonFlags_MouseButtonRight|ImGuiButtonFlags_MouseButtonMiddle);
 const bool hovered=ImGui::IsItemHovered(),active=ImGui::IsItemActive();
 const ImGuiIO&shortcutIo=ImGui::GetIO();
 if(ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows)&&animationFaceEditing_&&
    !shortcutIo.WantTextInput&&!shortcutIo.KeyCtrl&&!shortcutIo.KeyAlt&&!shortcutIo.KeySuper&&
    ImGui::IsKeyPressed(ImGuiKey_H,false))
  animationTextureSelectorOpen_=!animationTextureSelectorOpen_;
 if(hovered&&ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows)&&!viewportToolbarOwnsMouse&&!shortcutIo.WantTextInput&&!shortcutIo.KeyCtrl&&!shortcutIo.KeyAlt&&!shortcutIo.KeySuper){
  if(shortcutIo.KeyShift&&ImGui::IsKeyPressed(ImGuiKey_A,false)){
   animationSelectedVertices_.clear();animationSelectedVertices_.reserve(frame.vertices.size());
   for(std::size_t i=0;i<frame.vertices.size();++i)animationSelectedVertices_.push_back(static_cast<int>(i));
   animationSelectedVertex_=animationSelectedVertices_.empty()?-1:animationSelectedVertices_.front();
   status_="Selected all "+std::to_string(animationSelectedVertices_.size())+" vertices in the current frame.";
  }
  if(ImGui::IsKeyPressed(ImGuiKey_F,false)){animationFaceEditing_=!animationFaceEditing_;animationHoveredFace_=-1;if(!animationFaceEditing_)animationTextureSelectorOpen_=false;}
  if(ImGui::IsKeyPressed(ImGuiKey_C,false)){animationCollisionViewer_=!animationCollisionViewer_;if(animationCollisionViewer_&&vertexToolMode==VertexToolMode::FreeMove)vertexToolMode=VertexToolMode::AxisMove;}
  if(ImGui::IsKeyPressed(ImGuiKey_B,false))boneRigWindowOpen_=!boneRigWindowOpen_;
  if(ImGui::IsKeyPressed(ImGuiKey_V,false))animationShowVertices_=!animationShowVertices_;
  if(ImGui::IsKeyPressed(ImGuiKey_X,false))animationWireframe_=!animationWireframe_;
  if(ImGui::IsKeyPressed(ImGuiKey_T,false))animationTexturesDisabled_=!animationTexturesDisabled_;
 }
 ImDrawList*dl=ImGui::GetWindowDrawList();const ImVec2 canvasMax(canvasMin.x+canvasSize.x,canvasMin.y+canvasSize.y);
 dl->AddRectFilled(canvasMin,canvasMax,IM_COL32(0,0,0,255));
 // Draw the overlay after the canvas background so the controls remain visible.
 if(!ImGui::IsPopupOpen("AnimationViewportOptions")){
 ImDrawList*modeOverlay=ImGui::GetForegroundDrawList();
 const ImU32 modeTextColor=ImGui::GetColorU32(ImGuiCol_Text);
 auto drawModeButton=[&](const ImVec2&min,const ImVec2&max,bool active,bool hovered){
  const ImGuiCol color=active?ImGuiCol_ButtonActive:(hovered?ImGuiCol_ButtonHovered:ImGuiCol_Button);
  modeOverlay->AddRectFilled(min,max,ImGui::GetColorU32(color),4.0f);
  modeOverlay->AddRect(min,max,ImGui::GetColorU32(ImGuiCol_Border),4.0f);
 };
 if(animationFaceEditing_){
  modeOverlay->AddRectFilled(textureButtonMin,textureButtonMax,ImGui::GetColorU32(animationTextureSelectorOpen_?ImGuiCol_ButtonActive:(textureButtonHovered?ImGuiCol_ButtonHovered:ImGuiCol_Button)),4.0f);
  modeOverlay->AddRect(textureButtonMin,textureButtonMax,ImGui::GetColorU32(ImGuiCol_Border),4.0f);
  const float cell=5.0f,gap=2.0f,sx=textureButtonMin.x+7.0f,sy=textureButtonMin.y+6.0f;
  for(int y=0;y<2;++y)for(int x=0;x<2;++x){const ImVec2 a(sx+float(x)*(cell+gap),sy+float(y)*(cell+gap));modeOverlay->AddRectFilled(a,ImVec2(a.x+cell,a.y+cell),modeTextColor,1.0f);}
 }
 modeOverlay->AddRectFilled(boneButtonMin,boneButtonMax,ImGui::GetColorU32(boneRigWindowOpen_?ImGuiCol_ButtonActive:(boneButtonHovered?ImGuiCol_ButtonHovered:ImGuiCol_Button)),4.0f);
 modeOverlay->AddRect(boneButtonMin,boneButtonMax,ImGui::GetColorU32(ImGuiCol_Border),4.0f);
 const ImVec2 boneIconCenter((boneButtonMin.x+boneButtonMax.x)*0.5f,(boneButtonMin.y+boneButtonMax.y)*0.5f);
 modeOverlay->AddLine(ImVec2(boneIconCenter.x-6.0f,boneIconCenter.y+5.0f),ImVec2(boneIconCenter.x+6.0f,boneIconCenter.y-5.0f),modeTextColor,4.0f);
 modeOverlay->AddCircleFilled(ImVec2(boneIconCenter.x-7.0f,boneIconCenter.y+6.0f),3.2f,modeTextColor,12);
 modeOverlay->AddCircleFilled(ImVec2(boneIconCenter.x+7.0f,boneIconCenter.y-6.0f),3.2f,modeTextColor,12);
 drawModeButton(faceButtonMin,faceButtonMax,animationFaceEditing_,faceModeHovered);
 const ImVec2 faceIconCenter((faceButtonMin.x+faceButtonMax.x)*0.5f,(faceButtonMin.y+faceButtonMax.y)*0.5f);
 modeOverlay->AddLine(ImVec2(faceIconCenter.x-5,faceIconCenter.y+5),ImVec2(faceIconCenter.x+5,faceIconCenter.y-5),modeTextColor,2.5f);
 modeOverlay->AddLine(ImVec2(faceIconCenter.x-6,faceIconCenter.y+7),ImVec2(faceIconCenter.x-3,faceIconCenter.y+6),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(faceIconCenter.x+2,faceIconCenter.y-2),ImVec2(faceIconCenter.x+6,faceIconCenter.y-6),modeTextColor,1.8f);
 if(showVertexTransformToolbar){
  if(showFreeMoveButton){
   drawModeButton(freeMoveMin,freeMoveMax,vertexToolMode==VertexToolMode::FreeMove,freeMoveHovered);
   const ImVec2 freeCenter((freeMoveMin.x+freeMoveMax.x)*0.5f,(freeMoveMin.y+freeMoveMax.y)*0.5f);
   modeOverlay->AddLine(ImVec2(freeCenter.x-6,freeCenter.y+5),ImVec2(freeCenter.x+5,freeCenter.y-6),modeTextColor,2.0f);
   modeOverlay->AddLine(ImVec2(freeCenter.x+1,freeCenter.y-6),ImVec2(freeCenter.x+5,freeCenter.y-6),modeTextColor,2.0f);
   modeOverlay->AddLine(ImVec2(freeCenter.x+5,freeCenter.y-6),ImVec2(freeCenter.x+5,freeCenter.y-2),modeTextColor,2.0f);
  }
  drawModeButton(axisMoveMin,axisMoveMax,vertexToolMode==VertexToolMode::AxisMove,axisMoveHovered);
  drawModeButton(scaleMoveMin,scaleMoveMax,vertexToolMode==VertexToolMode::Scale,scaleMoveHovered);

  const ImVec2 axisCenter((axisMoveMin.x+axisMoveMax.x)*0.5f,(axisMoveMin.y+axisMoveMax.y)*0.5f);
  modeOverlay->AddLine(ImVec2(axisCenter.x-7,axisCenter.y+6),ImVec2(axisCenter.x+7,axisCenter.y-6),IM_COL32(235,75,75,255),2.0f);
  modeOverlay->AddLine(ImVec2(axisCenter.x-7,axisCenter.y+6),ImVec2(axisCenter.x+7,axisCenter.y+6),IM_COL32(80,210,115,255),2.0f);
  modeOverlay->AddLine(ImVec2(axisCenter.x-7,axisCenter.y+6),ImVec2(axisCenter.x-7,axisCenter.y-6),IM_COL32(85,155,245,255),2.0f);
  const ImVec2 scaleCenter((scaleMoveMin.x+scaleMoveMax.x)*0.5f,(scaleMoveMin.y+scaleMoveMax.y)*0.5f);
  modeOverlay->AddCircle(scaleCenter,7.0f,modeTextColor,16,1.8f);modeOverlay->AddCircleFilled(ImVec2(scaleCenter.x+5,scaleCenter.y-5),2.0f,modeTextColor,8);
 }
 if(!animationCollisionViewer_){
  drawModeButton(rotateMoveMin,rotateMoveMax,boneRigRotateMode_,rotateMoveHovered);
  const ImVec2 rotateIconCenter((rotateMoveMin.x+rotateMoveMax.x)*0.5f,(rotateMoveMin.y+rotateMoveMax.y)*0.5f);
  modeOverlay->AddCircle(rotateIconCenter,7.0f,modeTextColor,24,2.0f);
  modeOverlay->AddLine(ImVec2(rotateIconCenter.x+2.0f,rotateIconCenter.y-7.0f),ImVec2(rotateIconCenter.x+7.0f,rotateIconCenter.y-5.0f),modeTextColor,2.0f);
  modeOverlay->AddLine(ImVec2(rotateIconCenter.x+2.0f,rotateIconCenter.y-7.0f),ImVec2(rotateIconCenter.x+4.0f,rotateIconCenter.y-2.0f),modeTextColor,2.0f);
 }
 drawModeButton(viewButtonMin,viewButtonMax,!animationFaceEditing_,viewModeHovered);
  const ImVec2 handCenter(viewButtonMin.x+14.0f,(viewButtonMin.y+viewButtonMax.y)*0.5f);
 modeOverlay->AddLine(ImVec2(handCenter.x-5,handCenter.y+3),ImVec2(handCenter.x-5,handCenter.y-4),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x-1,handCenter.y+2),ImVec2(handCenter.x-1,handCenter.y-7),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x+3,handCenter.y+2),ImVec2(handCenter.x+3,handCenter.y-6),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x+7,handCenter.y+3),ImVec2(handCenter.x+7,handCenter.y-3),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x-5,handCenter.y+2),ImVec2(handCenter.x-5,handCenter.y+7),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x-5,handCenter.y+7),ImVec2(handCenter.x-1,handCenter.y+10),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x-1,handCenter.y+10),ImVec2(handCenter.x+5,handCenter.y+10),modeTextColor,1.8f);
 modeOverlay->AddLine(ImVec2(handCenter.x+5,handCenter.y+10),ImVec2(handCenter.x+8,handCenter.y+5),modeTextColor,1.8f);
  }
 dl->PushClipRect(canvasMin,canvasMax,true);
 if(!frame.verticesDecoded||frame.vertices.empty()){
  const char*message=!frame.verticesDecoded?"Animation frame geometry is unavailable.":"Animation frame has no vertices.";
  dl->AddText(ImVec2(canvasMin.x+16.0f,canvasMin.y+18.0f),IM_COL32(190,198,210,255),message);
 }else{
  // Frame all animation poses, including their source frame offsets, once when
  // opening the animation. Later offset edits move the geometry without recentering.
  AnimationPoint boundsMin(FLT_MAX,FLT_MAX,FLT_MAX),boundsMax(-FLT_MAX,-FLT_MAX,-FLT_MAX);
  bool haveBounds=false;
  auto includeCameraPoint=[&](const AnimationPoint&p){
   boundsMin.x=std::min(boundsMin.x,p.x);boundsMin.y=std::min(boundsMin.y,p.y);boundsMin.z=std::min(boundsMin.z,p.z);
   boundsMax.x=std::max(boundsMax.x,p.x);boundsMax.y=std::max(boundsMax.y,p.y);boundsMax.z=std::max(boundsMax.z,p.z);
   haveBounds=true;
  };
  for(const auto&candidate:animation.frames){
   if(!candidate.verticesDecoded)continue;
   const auto*candidateModel=findModel(animation.isCrash3?candidate.linkedModelEid:candidate.modelEid);
   for(const auto&v:candidate.vertices)includeCameraPoint(transformVertex(v,candidate,candidateModel));
   // The coordinate guide is an informational overlay, not scene geometry.
   // Do not include its full volume in camera fitting: doing so makes compact
   // poses appear tiny and causes the camera target to jump when the guide is toggled.
  }
  if(!haveBounds){boundsMin=AnimationPoint{-1,-1,-1};boundsMax=AnimationPoint{1,1,1};}
  const AnimationPoint center((boundsMin.x+boundsMax.x)*0.5f,(boundsMin.y+boundsMax.y)*0.5f,(boundsMin.z+boundsMax.z)*0.5f);
  const float dx=boundsMax.x-boundsMin.x,dy=boundsMax.y-boundsMin.y,dz=boundsMax.z-boundsMin.z;
  const float radius=std::max(0.25f,std::sqrt(dx*dx+dy*dy+dz*dz)*0.5f);
  if(!animationCameraInitialized_||animationCameraEntryEid_!=animationEntry->eid){
   animationTargetX_=center.x;animationTargetY_=center.y;animationTargetZ_=center.z;
   animationGridCenterX_=center.x;animationGridCenterY_=center.y;animationGridCenterZ_=center.z;
   animationGridRadius_=radius;
   animationYaw_=0.0f;animationPitch_=0.261799f;cameraTargetYaw=0.0f;cameraTargetPitch=0.261799f;
   // Match CrashEdit-RE's reset-camera behavior: frame all CorePositions,
   // center on their bounds, and keep enough distance for the full model.
   animationDistance_=std::clamp(radius*3.2f,0.75f,200000.0f);
   animationCameraEntryEid_=animationEntry->eid;
   animationCameraInitialized_=true;
  }
  const ImGuiIO&io=ImGui::GetIO();
  const bool cameraKeysAllowed=hovered&&ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows)&&
   !viewportToolbarOwnsMouse&&!vertexDrag.active&&!collisionDrag.active&&!vertexBox.pending&&!boneRotationDrag.active&&
   !io.WantTextInput&&!io.KeyAlt&&!io.KeySuper;
  if(cameraKeysAllowed){
   const bool opposite=io.KeyCtrl;
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad1,false))setAnimationCameraView(1,opposite);
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad3,false))setAnimationCameraView(3,opposite);
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad7,false))setAnimationCameraView(7,opposite);
   constexpr float quarterTurn=0.261799388f,pi=3.141592654f;
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad4,false))cameraTargetYaw-=quarterTurn;
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad6,false))cameraTargetYaw+=quarterTurn;
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad8,false))cameraTargetPitch=std::clamp(cameraTargetPitch+quarterTurn,-1.5707963f,1.5707963f);
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad2,false))cameraTargetPitch=std::clamp(cameraTargetPitch-quarterTurn,-1.5707963f,1.5707963f);
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad9,false))cameraTargetYaw+=pi;
   if(ImGui::IsKeyPressed(ImGuiKey_Keypad0,false))animationCameraInitialized_=false;
  }
  const float cameraEase=1.0f-std::exp(-9.0f*std::max(0.0f,io.DeltaTime));
  animationYaw_+=std::remainder(cameraTargetYaw-animationYaw_,6.28318530718f)*cameraEase;
  animationPitch_+=(cameraTargetPitch-animationPitch_)*cameraEase;
  if(hovered&&!viewportToolbarOwnsMouse&&!vertexDrag.active&&!collisionDrag.active&&!vertexBox.pending&&!boneRotationDrag.active&&io.MouseWheel!=0.0f)animationDistance_=std::clamp(animationDistance_-io.MouseWheel*(0.3f+1.7f*(animationDistance_/100.0f)),0.1f,200000.0f);
  if(hovered&&!viewportToolbarOwnsMouse&&!vertexDrag.active&&!collisionDrag.active&&ImGui::IsKeyPressed(ImGuiKey_R))animationCameraInitialized_=false;
  if(hovered&&!viewportToolbarOwnsMouse&&!vertexDrag.active&&!collisionDrag.active){
   const float moveSpeed=(2.0f*float(editorPreferences.animationMoveSpeed)/100.0f)*(0.2f+0.8f*(animationDistance_/20.0f))*io.DeltaTime;
   const bool shift=ImGui::IsKeyDown(ImGuiKey_LeftShift)||ImGui::IsKeyDown(ImGuiKey_RightShift);
   const float cyaw=std::cos(animationYaw_),syaw=std::sin(animationYaw_);
   if(shift){
    if(ImGui::IsKeyDown(ImGuiKey_W))animationTargetZ_+=moveSpeed;
    if(ImGui::IsKeyDown(ImGuiKey_S))animationTargetZ_-=moveSpeed;
    if(ImGui::IsKeyDown(ImGuiKey_A))animationTargetX_+=moveSpeed;
    if(ImGui::IsKeyDown(ImGuiKey_D))animationTargetX_-=moveSpeed;
   }else{
    if(ImGui::IsKeyDown(ImGuiKey_W)){animationTargetX_-=syaw*moveSpeed;animationTargetZ_-=cyaw*moveSpeed;}
    if(ImGui::IsKeyDown(ImGuiKey_S)){animationTargetX_+=syaw*moveSpeed;animationTargetZ_+=cyaw*moveSpeed;}
    if(ImGui::IsKeyDown(ImGuiKey_A)){animationTargetX_-=cyaw*moveSpeed;animationTargetZ_+=syaw*moveSpeed;}
    if(ImGui::IsKeyDown(ImGuiKey_D)){animationTargetX_+=cyaw*moveSpeed;animationTargetZ_-=syaw*moveSpeed;}
   }
   if(ImGui::IsKeyDown(ImGuiKey_E))animationTargetY_+=moveSpeed;
   if(ImGui::IsKeyDown(ImGuiKey_Q))animationTargetY_-=moveSpeed;
  }
  struct CameraPoint{float x,y,depth;};
  const float cyaw=std::cos(animationYaw_),syaw=std::sin(animationYaw_);
  const float cp=std::cos(animationPitch_),sp=std::sin(animationPitch_);
  const float focal=std::min(canvasSize.x,canvasSize.y)*0.5f/std::tan(0.785398163f*0.5f);
  auto toCamera=[&](float x,float y,float z){
   x-=animationTargetX_;y-=animationTargetY_;z-=animationTargetZ_;
   const float rx=x*cyaw-z*syaw,rz=x*syaw+z*cyaw;
   const float py=y*cp-rz*sp,pz=y*sp+rz*cp;
   return CameraPoint{rx,py,animationDistance_-pz};
  };
  auto projectCamera=[&](const CameraPoint&p){
   const float projectionScale=focal/p.depth;
   return ImVec2(canvasMin.x+canvasSize.x*0.5f+p.x*projectionScale,
                 canvasMin.y+canvasSize.y*0.5f-p.y*projectionScale);
  };
  auto project=[&](float x,float y,float z){
   const CameraPoint p=toCamera(x,y,z);
   if(p.depth<=0.1f)return ImVec2(-100000.0f,-100000.0f);
   return projectCamera(p);
  };

  // Mouse transforms are kept local to the viewport and always derive from
  // the immutable vertex snapshot captured at drag start. This avoids
  // cumulative quantization while editing compressed temporal streams.
  if(vertexDrag.active&&(vertexDrag.chunk!=animationViewerChunk_||vertexDrag.entry!=animationViewerEntry_||vertexDrag.frame!=poseFrameIndex))vertexDrag.active=false;
  const float rawModelScaleX=model?static_cast<float>(model->scaleX)/(3200.0f*128.0f):1.0f/128.0f;
  const float rawModelScaleY=model?static_cast<float>(model->scaleY)/(3200.0f*128.0f):1.0f/128.0f;
  const float rawModelScaleZ=model?static_cast<float>(model->scaleZ)/(3200.0f*128.0f):1.0f/128.0f;
  const float modelScaleX=std::fabs(rawModelScaleX)>1.0e-8f?rawModelScaleX:1.0f/128.0f;
  const float modelScaleY=std::fabs(rawModelScaleY)>1.0e-8f?rawModelScaleY:1.0f/128.0f;
  const float modelScaleZ=std::fabs(rawModelScaleZ)>1.0e-8f?rawModelScaleZ:1.0f/128.0f;
  const std::size_t animationChunkIndex=static_cast<std::size_t>(animationViewerChunk_);
  const std::size_t animationEntryIndex=static_cast<std::size_t>(animationViewerEntry_);
  auto invalidateBoneRestPoseForVertices=[&](const std::vector<int>&indices){
   const std::uint64_t key=(static_cast<std::uint64_t>(animationEntry->eid)<<32U)|static_cast<std::uint32_t>(poseFrameIndex);
   for(auto&bone:boneRigBones_){
    const bool affected=std::any_of(indices.begin(),indices.end(),[&](int index){return std::find(bone.vertices.begin(),bone.vertices.end(),index)!=bone.vertices.end();});
    if(affected){bone.frameRestVertices.erase(key);bone.frameRestOffsets.erase(key);bone.frameRotations.erase(key);}
   }
  };
  auto selectedVertexPivot=[&](){
   if(boneRigUsePivot_&&boneRigWindowOpen_&&boneRigModelEid_==linkedModelEid&&boneRigSelectedBone_>=0&&static_cast<std::size_t>(boneRigSelectedBone_)<boneRigBones_.size()){
    const auto&bone=boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)];
    if(bone.pivotInitialized&&!bone.vertices.empty())
     return AnimationPoint((bone.pivotX+static_cast<float>(frame.xOffset)/4.0f)*modelScaleX,
                           (bone.pivotZ+static_cast<float>(frame.yOffset)/4.0f)*modelScaleY,
                           (bone.pivotY+static_cast<float>(frame.zOffset)/4.0f)*modelScaleZ);
   }
   AnimationPoint pivot(0.0f,0.0f,0.0f);std::size_t count=0;
   for(const int index:animationSelectedVertices_)if(index>=0&&static_cast<std::size_t>(index)<displayPositions.size()){
    const auto&p=displayPositions[static_cast<std::size_t>(index)];pivot.x+=p.x;pivot.y+=p.y;pivot.z+=p.z;++count;
   }
   if(count){const float inv=1.0f/static_cast<float>(count);pivot.x*=inv;pivot.y*=inv;pivot.z*=inv;}
   return pivot;
  };
  auto axisWorldVector=[&](int axis){
   if(axis==0)return AnimationPoint(1.0f,0.0f,0.0f);
   if(axis==1)return AnimationPoint(0.0f,0.0f,1.0f);
   return AnimationPoint(0.0f,1.0f,0.0f);
  };
  auto beginVertexDrag=[&](int axis){
   if(animationSelectedVertices_.empty()||poseFrameIndex<0||
      (vertexToolMode==VertexToolMode::Scale&&animationSelectedVertices_.size()<2U))return false;
   vertexDrag=VertexDragState{};vertexDrag.active=true;vertexDrag.mode=static_cast<int>(vertexToolMode);
   vertexDrag.axis=axis;vertexDrag.chunk=animationViewerChunk_;vertexDrag.entry=animationViewerEntry_;vertexDrag.frame=poseFrameIndex;
   vertexDrag.mouseStart=io.MousePos;
   const auto pivot=selectedVertexPivot();vertexDrag.pivotX=pivot.x;vertexDrag.pivotY=pivot.y;vertexDrag.pivotZ=pivot.z;
   vertexDrag.pivotDepth=toCamera(pivot.x,pivot.y,pivot.z).depth;
   for(const int index:animationSelectedVertices_)if(index>=0&&static_cast<std::size_t>(index)<frame.vertices.size()){
    vertexDrag.indices.push_back(index);vertexDrag.original.push_back(frame.vertices[static_cast<std::size_t>(index)]);
   }
   if(vertexDrag.indices.size()!=animationSelectedVertices_.size()||vertexDrag.indices.empty()){vertexDrag.active=false;return false;}
   animationPlaying_=false;animationPlaybackFrame_=static_cast<double>(poseFrameIndex);animationFrame_=poseFrameIndex;
   return true;
  };
   auto applyVertexDrag=[&](){
   if(!vertexDrag.active||vertexDrag.entry!=animationViewerEntry_||vertexDrag.frame!=poseFrameIndex)return;
   const float sx=vertexDrag.pivotX,sy=vertexDrag.pivotY,sz=vertexDrag.pivotZ;
   const ImVec2 delta(io.MousePos.x-vertexDrag.mouseStart.x,io.MousePos.y-vertexDrag.mouseStart.y);
   float rawDx=0.0f,rawDy=0.0f,rawDz=0.0f;
   if(vertexDrag.mode==static_cast<int>(VertexToolMode::FreeMove)){
    const float units=vertexDrag.pivotDepth/std::max(1.0f,focal);
    const float rightX=std::cos(animationYaw_),rightZ=-std::sin(animationYaw_);
    const float upX=-std::sin(animationYaw_)*std::sin(animationPitch_);
    const float upY=std::cos(animationPitch_),upZ=-std::cos(animationYaw_)*std::sin(animationPitch_);
    const float worldX=(rightX*delta.x-upX*delta.y)*units;
    const float worldY=(-upY*delta.y)*units;
    const float worldZ=(rightZ*delta.x-upZ*delta.y)*units;
    rawDx=worldX/modelScaleX;rawDy=worldZ/modelScaleZ;rawDz=worldY/modelScaleY;
   }else if(vertexDrag.mode==static_cast<int>(VertexToolMode::AxisMove)&&vertexDrag.axis>=0){
    const AnimationPoint axis=axisWorldVector(vertexDrag.axis);
    const ImVec2 start=project(sx,sy,sz),end=project(sx+axis.x*1.0f,sy+axis.y*1.0f,sz+axis.z*1.0f);
    const float vx=end.x-start.x,vy=end.y-start.y,len2=vx*vx+vy*vy;
    if(len2>0.01f){
     const float amount=(delta.x*vx+delta.y*vy)/len2;
     if(vertexDrag.axis==0)rawDx=amount/modelScaleX;
     else if(vertexDrag.axis==1)rawDy=amount/modelScaleZ;
     else rawDz=amount/modelScaleY;
    }
   }else{
    const float startRadius=20.0f;
    float factor=std::clamp(1.0f+(delta.x-delta.y)/startRadius,0.05f,8.0f);
    if(io.KeyShift)factor=std::clamp(std::round(factor/0.2f)*0.2f,0.2f,8.0f);
    std::vector<Crash::NsfAnimationVertex> targets;targets.reserve(vertexDrag.original.size());
    for(const auto&v:vertexDrag.original){
     Crash::NsfAnimationVertex target=v;
     const float pivotRawX=sx/modelScaleX-static_cast<float>(frame.xOffset)/4.0f;
     const float pivotRawY=sz/modelScaleZ-static_cast<float>(frame.zOffset)/4.0f;
     const float pivotRawZ=sy/modelScaleY-static_cast<float>(frame.yOffset)/4.0f;
     const long x=std::lround(pivotRawX+(static_cast<float>(v.x)-pivotRawX)*factor);
     const long y=std::lround(pivotRawY+(static_cast<float>(v.y)-pivotRawY)*factor);
     const long z=std::lround(pivotRawZ+(static_cast<float>(v.z)-pivotRawZ)*factor);
     if(x<std::numeric_limits<std::int32_t>::min()||x>std::numeric_limits<std::int32_t>::max()||y<std::numeric_limits<std::int32_t>::min()||y>std::numeric_limits<std::int32_t>::max()||z<std::numeric_limits<std::int32_t>::min()||z>std::numeric_limits<std::int32_t>::max()){
      status_="Scale exceeds the editor's supported coordinate precision.";
      return;
     }
     target.x=static_cast<int>(x);target.y=static_cast<int>(y);target.z=static_cast<int>(z);
     targets.push_back(target);
    }
    if(!nsf_.setAnimationFrameVertices(animationChunkIndex,animationEntryIndex,static_cast<std::size_t>(poseFrameIndex),std::vector<std::size_t>(vertexDrag.indices.begin(),vertexDrag.indices.end()),targets)){
     status_="Could not update the editable animation pose.";
    }else invalidateBoneRestPoseForVertices(vertexDrag.indices);
    return;
   }
   if(io.KeyShift&&vertexDrag.mode==static_cast<int>(VertexToolMode::AxisMove)){
    rawDx=std::round(rawDx/20.0f)*20.0f;rawDy=std::round(rawDy/20.0f)*20.0f;rawDz=std::round(rawDz/20.0f)*20.0f;
   }
   std::vector<std::size_t> indices;std::vector<Crash::NsfAnimationVertex> targets;
   indices.reserve(vertexDrag.indices.size());targets.reserve(vertexDrag.original.size());
   for(std::size_t i=0;i<vertexDrag.original.size();++i){
    auto target=vertexDrag.original[i];
    const long x=std::lround(static_cast<float>(target.x)+rawDx);
    const long y=std::lround(static_cast<float>(target.y)+rawDy);
    const long z=std::lround(static_cast<float>(target.z)+rawDz);
    if(x<std::numeric_limits<std::int32_t>::min()||x>std::numeric_limits<std::int32_t>::max()||y<std::numeric_limits<std::int32_t>::min()||y>std::numeric_limits<std::int32_t>::max()||z<std::numeric_limits<std::int32_t>::min()||z>std::numeric_limits<std::int32_t>::max()){
     status_="Move exceeds the editor's supported coordinate precision.";
     return;
    }
    target.x=static_cast<int>(x);target.y=static_cast<int>(y);target.z=static_cast<int>(z);
    indices.push_back(static_cast<std::size_t>(vertexDrag.indices[i]));targets.push_back(target);
   }
   if(!nsf_.setAnimationFrameVertices(animationChunkIndex,animationEntryIndex,static_cast<std::size_t>(poseFrameIndex),indices,targets)){
    status_="Could not update the editable animation pose.";
   }else invalidateBoneRestPoseForVertices(vertexDrag.indices);
  };

  if(selectedCollisionChunk!=animationViewerChunk_||selectedCollisionEntry!=animationViewerEntry_||selectedCollisionFrame!=poseFrameIndex){selectedCollisionFaces.clear();selectedCollisionChunk=animationViewerChunk_;selectedCollisionEntry=animationViewerEntry_;selectedCollisionFrame=poseFrameIndex;}
  constexpr float collisionPointScale=102400.0f;
  const int collisionFaceCorners[6][4]={{0,1,3,2},{4,6,7,5},{0,4,5,1},{2,3,7,6},{0,2,6,4},{1,5,7,3}};
  auto collisionPointPosition=[&](int ci,int corner){
   const auto&c=frame.collisions[static_cast<std::size_t>(ci)];
   const std::size_t xf=(corner&1)?7U:4U,yf=(corner&2)?8U:5U,zf=(corner&4)?9U:6U;
   // Collision data stores the vertical axes as Y/Z; the viewport uses X/Y/Z.
   return AnimationPoint(float(c.values[1]+c.values[xf])/collisionPointScale,float(c.values[2]+c.values[yf])/collisionPointScale,float(c.values[3]+c.values[zf])/collisionPointScale);
  };
  auto collisionFaceAxis=[](int face){return face<2?1:(face<4?2:0);};
  auto collisionFacePosition=[&](int ci,int face){
   AnimationPoint p(0,0,0);for(int i=0;i<4;++i){auto v=collisionPointPosition(ci,collisionFaceCorners[face][i]);p.x+=v.x;p.y+=v.y;p.z+=v.z;}
   return AnimationPoint(p.x*0.25f,p.y*0.25f,p.z*0.25f);
  };
  auto collisionFaceSelected=[&](int ci,int face){return std::find(selectedCollisionFaces.begin(),selectedCollisionFaces.end(),std::pair<int,int>{ci,face})!=selectedCollisionFaces.end();};
  auto collisionScaleReady=[&](){
   if(selectedCollisionFaces.empty())return false;
   for(const auto&face:selectedCollisionFaces)if(!collisionFaceSelected(face.first,face.second^1))return false;
   return true;
  };
  auto collisionPivot=[&](){AnimationPoint p(0,0,0);for(const auto&q:selectedCollisionFaces){auto v=collisionFacePosition(q.first,q.second);p.x+=v.x;p.y+=v.y;p.z+=v.z;}if(!selectedCollisionFaces.empty()){float n=1.0f/float(selectedCollisionFaces.size());p.x*=n;p.y*=n;p.z*=n;}return p;};
  auto beginCollisionDrag=[&](int axis){
   if(selectedCollisionFaces.empty())return false;
   if(vertexToolMode==VertexToolMode::Scale&&!collisionScaleReady())return false;
   if(vertexToolMode==VertexToolMode::AxisMove){bool matching=false;for(const auto&q:selectedCollisionFaces)if(collisionFaceAxis(q.second)==axis)matching=true;if(!matching)return false;}
   collisionDrag=CollisionDragState{};collisionDrag.active=true;collisionDrag.mode=int(vertexToolMode);collisionDrag.axis=axis;collisionDrag.chunk=animationViewerChunk_;collisionDrag.entry=animationViewerEntry_;collisionDrag.frame=poseFrameIndex;collisionDrag.mouseStart=io.MousePos;collisionDrag.original=frame.collisions;collisionDrag.faces=selectedCollisionFaces;
   auto p=collisionPivot();collisionDrag.px=p.x;collisionDrag.py=p.y;collisionDrag.pz=p.z;collisionDrag.depth=toCamera(p.x,p.y,p.z).depth;
   animationPlaying_=false;animationPlaybackFrame_=double(poseFrameIndex);animationFrame_=poseFrameIndex;return true;
  };
  auto applyCollisionDrag=[&](){
   if(!collisionDrag.active||collisionDrag.entry!=animationViewerEntry_||collisionDrag.frame!=poseFrameIndex)return;
   ImVec2 delta(io.MousePos.x-collisionDrag.mouseStart.x,io.MousePos.y-collisionDrag.mouseStart.y);float dx=0,dy=0,dz=0;
   if(collisionDrag.mode==int(VertexToolMode::FreeMove)){
    float units=collisionDrag.depth/std::max(1.0f,focal),cy=std::cos(animationYaw_),sy=std::sin(animationYaw_);
    float upX=-sy*std::sin(animationPitch_),upY=std::cos(animationPitch_),upZ=-cy*std::sin(animationPitch_);
    dx=(cy*delta.x-upX*delta.y)*units;dy=(-sy*delta.x-upZ*delta.y)*units;dz=-upY*delta.y*units;
   }else if(collisionDrag.mode==int(VertexToolMode::AxisMove)&&collisionDrag.axis>=0){
    auto a=axisWorldVector(collisionDrag.axis);auto p=project(collisionDrag.px,collisionDrag.py,collisionDrag.pz),q=project(collisionDrag.px+a.x,collisionDrag.py+a.y,collisionDrag.pz+a.z);
    float vx=q.x-p.x,vy=q.y-p.y,l=vx*vx+vy*vy;if(l>0.01f){float amount=(delta.x*vx+delta.y*vy)/l;if(collisionDrag.axis==0)dx=amount;else if(collisionDrag.axis==1)dz=amount;else dy=amount;}
   }
   float factor=collisionDrag.mode==int(VertexToolMode::Scale)?std::clamp(1.0f+(delta.x-delta.y)/20.0f,0.05f,8.0f):1.0f;if(io.KeyShift&&collisionDrag.mode==int(VertexToolMode::Scale))factor=std::clamp(std::round(factor/0.2f)*0.2f,0.2f,8.0f);if(io.KeyShift&&collisionDrag.mode==int(VertexToolMode::AxisMove)){dx=std::round(dx*collisionPointScale/20.0f)*20.0f/collisionPointScale;dy=std::round(dy*collisionPointScale/20.0f)*20.0f/collisionPointScale;dz=std::round(dz*collisionPointScale/20.0f)*20.0f/collisionPointScale;}
   auto updated=collisionDrag.original;
   for(const auto&q:collisionDrag.faces){
    if(q.first<0||static_cast<std::size_t>(q.first)>=updated.size()||q.second<0||q.second>=6)continue;
    const int face=q.second;
    const std::size_t field=face==0?6U:face==1?9U:face==2?5U:face==3?8U:face==4?4U:7U;
    const std::size_t opposite=face==0?9U:face==1?6U:face==2?8U:face==3?5U:face==4?7U:4U;
    const std::size_t offset=face<2?3U:(face<4?2U:1U);
    const float move=face<2?dz:(face<4?dy:dx);
    const auto&source=collisionDrag.original[static_cast<std::size_t>(q.first)];auto&target=updated[static_cast<std::size_t>(q.first)];
    double next=double(source.values[field])+double(move)*collisionPointScale;
    if(collisionDrag.mode==int(VertexToolMode::Scale)){
     const double minimum=double(source.values[offset])+double(source.values[face%2==0?field:opposite]);
     const double maximum=double(source.values[offset])+double(source.values[face%2==0?opposite:field]);
     const double center=(minimum+maximum)*0.5;
     const double moving=double(source.values[offset])+double(source.values[field]);
     next=center+(moving-center)*double(factor)-double(source.values[offset]);
    }
    target.values[field]=static_cast<std::int32_t>(std::clamp<double>(std::round(next),double(std::numeric_limits<std::int32_t>::min()),double(std::numeric_limits<std::int32_t>::max())));
   }
   std::vector<std::size_t>indices;std::vector<Crash::NsfAnimationCollision>values;
   for(const auto&q:collisionDrag.faces){auto i=static_cast<std::size_t>(q.first);if(q.first>=0&&i<updated.size()&&std::find(indices.begin(),indices.end(),i)==indices.end()){indices.push_back(i);values.push_back(updated[i]);}}
   if(!indices.empty()&&!nsf_.setAnimationFrameCollisions(animationChunkIndex,animationEntryIndex,static_cast<std::size_t>(poseFrameIndex),indices,values))status_="Collision face transform rejected; last valid bounds kept until mouse release.";
  };
  auto pointInCollisionFace=[](const ImVec2 points[4],const ImVec2&p){bool positive=false,negative=false;for(int i=0;i<4;++i){const ImVec2&a=points[i],&b=points[(i+1)%4];const float cross=(b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);positive|=cross>0.01f;negative|=cross< -0.01f;}return !(positive&&negative);};
  int hoveredCollisionIndex=-1,hoveredCollisionFace=-1;
  if(animationCollisionViewer_&&hovered&&!viewportToolbarOwnsMouse){
   float nearestDepth=std::numeric_limits<float>::max();
   for(std::size_t ci=0;ci<frame.collisions.size();++ci)for(int face=0;face<6;++face){
    ImVec2 polygon[4];float depth=0.0f;bool visible=true;
    for(int k=0;k<4;++k){const auto p=collisionPointPosition(static_cast<int>(ci),collisionFaceCorners[face][k]);const auto cam=toCamera(p.x,p.y,p.z);if(cam.depth<=0.1f){visible=false;break;}polygon[k]=projectCamera(cam);depth+=cam.depth*0.25f;}
    if(visible&&depth<nearestDepth&&pointInCollisionFace(polygon,io.MousePos)){nearestDepth=depth;hoveredCollisionIndex=static_cast<int>(ci);hoveredCollisionFace=face;}
   }
  }
  bool collisionDragStarted=false;
  bool collisionGizmoOwnsMouse=false;
  int collisionGizmoAxis=-1;
  bool collisionGizmoScaleHovered=false;
  if(animationCollisionViewer_&&!selectedCollisionFaces.empty()&&hovered&&!viewportToolbarOwnsMouse){
   const auto pivot=collisionPivot();const auto center=project(pivot.x,pivot.y,pivot.z);
   if(center.x>-99999.0f){
    if(vertexToolMode==VertexToolMode::AxisMove){
     const float length=std::clamp(animationGridRadius_*0.18f,0.5f,5.0f);float best=12.0f;
     for(int a=0;a<3;++a){
      bool allowed=false;for(const auto&face:selectedCollisionFaces)if(collisionFaceAxis(face.second)==a)allowed=true;
      if(!allowed)continue;
      const auto d=axisWorldVector(a);const auto end=project(pivot.x+d.x*length,pivot.y+d.y*length,pivot.z+d.z*length);
      const float vx=end.x-center.x,vy=end.y-center.y,l=vx*vx+vy*vy;if(l<1.0f)continue;
      const float t=std::clamp(((io.MousePos.x-center.x)*vx+(io.MousePos.y-center.y)*vy)/l,0.0f,1.0f);
      const float dist=std::hypot(io.MousePos.x-center.x-vx*t,io.MousePos.y-center.y-vy*t);
      if(t>0.45f&&dist<best){best=dist;collisionGizmoAxis=a;}
     }
     collisionGizmoOwnsMouse=collisionGizmoAxis>=0;
    }else if(vertexToolMode==VertexToolMode::Scale&&collisionScaleReady()){
     collisionGizmoScaleHovered=std::hypot(io.MousePos.x-center.x-14.0f,io.MousePos.y-center.y+14.0f)<=14.0f;
     collisionGizmoOwnsMouse=collisionGizmoScaleHovered;
    }
   }
  }
  if(animationCollisionViewer_&&hovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!viewportToolbarOwnsMouse){
   if(!io.KeyShift&&collisionGizmoOwnsMouse){
    collisionDragStarted=beginCollisionDrag(collisionGizmoAxis);
   }else if(!collisionGizmoOwnsMouse){
    if(hoveredCollisionIndex>=0){
     const std::pair<int,int>face{hoveredCollisionIndex,hoveredCollisionFace};
     if(io.KeyShift){
      if(!collisionFaceSelected(face.first,face.second))selectedCollisionFaces.push_back(face);
     }else{
      selectedCollisionFaces.clear();selectedCollisionFaces.push_back(face);
     }
    }else if(!io.KeyShift)selectedCollisionFaces.clear();
   }
  }
  if(collisionDrag.active&&(collisionDrag.chunk!=animationViewerChunk_||collisionDrag.entry!=animationViewerEntry_||collisionDrag.frame!=poseFrameIndex))collisionDrag.active=false;
  if(collisionDrag.active&&ImGui::IsMouseReleased(ImGuiMouseButton_Left)){applyCollisionDrag();collisionDrag.active=false;}else if(collisionDrag.active&&ImGui::IsMouseDragging(ImGuiMouseButton_Left,1.0f))applyCollisionDrag();else if(collisionDrag.active&&!ImGui::IsMouseDown(ImGuiMouseButton_Left))collisionDrag.active=false;
  auto vertexIsVisible=[&](std::size_t vertexIndex){
   if(vertexIndex>=displayPositions.size())return false;
   const auto&p=displayPositions[vertexIndex];const CameraPoint point=toCamera(p.x,p.y,p.z);if(point.depth<=0.1f)return false;
   if(!model||!model->polygonsDecoded||model->triangles.empty())return true;
   const ImVec2 sample=projectCamera(point);float nearestSurface=std::numeric_limits<float>::max();
   for(const auto&tri:model->triangles){
    const int offset=static_cast<int>(frame.specialVertexCount);const int ia=tri.a+offset,ib=tri.b+offset,ic=tri.c+offset;
    if(ia<0||ib<0||ic<0||static_cast<std::size_t>(ia)>=displayPositions.size()||static_cast<std::size_t>(ib)>=displayPositions.size()||static_cast<std::size_t>(ic)>=displayPositions.size())continue;
    const auto&p0=displayPositions[static_cast<std::size_t>(ia)];const auto&p1=displayPositions[static_cast<std::size_t>(ib)];const auto&p2=displayPositions[static_cast<std::size_t>(ic)];
    const CameraPoint c0=toCamera(p0.x,p0.y,p0.z),c1=toCamera(p1.x,p1.y,p1.z),c2=toCamera(p2.x,p2.y,p2.z);
    if(c0.depth<=0.1f||c1.depth<=0.1f||c2.depth<=0.1f)continue;
    const ImVec2 a=projectCamera(c0),b=projectCamera(c1),c=projectCamera(c2);
    const float denominator=(b.y-c.y)*(a.x-c.x)+(c.x-b.x)*(a.y-c.y);if(std::fabs(denominator)<0.0001f)continue;
    const float wa=((b.y-c.y)*(sample.x-c.x)+(c.x-b.x)*(sample.y-c.y))/denominator;
    const float wb=((c.y-a.y)*(sample.x-c.x)+(a.x-c.x)*(sample.y-c.y))/denominator;const float wc=1.0f-wa-wb;
    if(wa>=-0.0001f&&wb>=-0.0001f&&wc>=-0.0001f){const float reciprocalDepth=wa/c0.depth+wb/c1.depth+wc/c2.depth;if(reciprocalDepth>0.0f)nearestSurface=std::min(nearestSurface,1.0f/reciprocalDepth);}
   }
   return nearestSurface==std::numeric_limits<float>::max()||nearestSurface>=point.depth-0.002f;
  };
  int hoveredVertex=-1;
  if(animationShowVertices_&&hovered&&!viewportToolbarOwnsMouse){
   float bestDistance=9.0f,bestDepth=std::numeric_limits<float>::max();
   for(std::size_t vi=0;vi<displayPositions.size();++vi){
    const auto&p=displayPositions[vi];const CameraPoint camera=toCamera(p.x,p.y,p.z);if(camera.depth<=0.1f)continue;
    const ImVec2 screen=projectCamera(camera);const float dx=screen.x-ImGui::GetIO().MousePos.x,dy=screen.y-ImGui::GetIO().MousePos.y;const float distance=std::sqrt(dx*dx+dy*dy);
    if(distance>bestDistance||(distance==bestDistance&&camera.depth>=bestDepth))continue;
    if(!vertexIsVisible(vi))continue;
    bestDistance=distance;bestDepth=camera.depth;hoveredVertex=static_cast<int>(vi);
   }
  }
  // Precompute each fitted region's long-axis endpoints in model space.
  std::vector<std::array<AnimationPoint,2>> fittedBoneEnds(boneRigBones_.size(),std::array<AnimationPoint,2>{AnimationPoint{0.0f,0.0f,0.0f},AnimationPoint{0.0f,0.0f,0.0f}});
  std::vector<bool> fittedBoneEndsValid(boneRigBones_.size(),false);
  for(std::size_t bi=0;bi<boneRigBones_.size();++bi){
   const auto&bone=boneRigBones_[bi];AnimationPoint c{0.0f,0.0f,0.0f};std::vector<AnimationPoint> pts;
   for(int vi:bone.vertices)if(vi>=0&&static_cast<std::size_t>(vi)<displayPositions.size()){const auto&p=displayPositions[static_cast<std::size_t>(vi)];pts.push_back(p);c.x+=p.x;c.y+=p.y;c.z+=p.z;}
   if(pts.size()<2)continue;const float inv=1.0f/static_cast<float>(pts.size());c.x*=inv;c.y*=inv;c.z*=inv;
   float cov[3][3]{};for(const auto&p:pts){const float d[3]{p.x-c.x,p.y-c.y,p.z-c.z};for(int r=0;r<3;++r)for(int k=0;k<3;++k)cov[r][k]+=d[r]*d[k];}
   int seed=0;if(cov[1][1]>cov[seed][seed])seed=1;if(cov[2][2]>cov[seed][seed])seed=2;float axis[3]{};axis[seed]=1.0f;
   for(int it=0;it<32;++it){float n[3]{};for(int r=0;r<3;++r)for(int k=0;k<3;++k)n[r]+=cov[r][k]*axis[k];const float length=std::sqrt(n[0]*n[0]+n[1]*n[1]+n[2]*n[2]);if(length<1.0e-6f)break;for(int k=0;k<3;++k)axis[k]=n[k]/length;}
   float lo=std::numeric_limits<float>::max(),hi=-std::numeric_limits<float>::max();for(const auto&p:pts){const float d[3]{p.x-c.x,p.y-c.y,p.z-c.z};const float t=d[0]*axis[0]+d[1]*axis[1]+d[2]*axis[2];lo=std::min(lo,t);hi=std::max(hi,t);}
   if(hi-lo<1.0e-4f)continue;
   fittedBoneEnds[bi]={AnimationPoint{c.x+axis[0]*lo,c.y+axis[1]*lo,c.z+axis[2]*lo},AnimationPoint{c.x+axis[0]*hi,c.y+axis[1]*hi,c.z+axis[2]*hi}};
   fittedBoneEndsValid[bi]=true;
  }
  // PCA supplies an unoriented axis. Resolve endpoint flips globally within
  // each connected joint component: greedy per-bone flips can get trapped
  // when the correct assignment requires two connected bones to flip together.
  std::vector<unsigned char> boneEndpointFlip(fittedBoneEnds.size(),0);
  std::vector<std::vector<std::size_t>> jointAdjacency(fittedBoneEnds.size());
  for(const auto&joint:boneRigJoints_){
   if(joint.boneA<0||joint.boneB<0||joint.endpointA<0||joint.endpointA>1||joint.endpointB<0||joint.endpointB>1)continue;
   const auto a=static_cast<std::size_t>(joint.boneA),b=static_cast<std::size_t>(joint.boneB);
   if(a>=fittedBoneEnds.size()||b>=fittedBoneEnds.size()||a==b||!fittedBoneEndsValid[a]||!fittedBoneEndsValid[b])continue;
   jointAdjacency[a].push_back(b);jointAdjacency[b].push_back(a);
  }
  auto jointEndpointPosition=[&](const BoneRigJoint&joint,bool side,bool flipped)->const AnimationPoint&{
   const int boneIndex=side?joint.boneB:joint.boneA;
   const int endpoint=side?joint.endpointB:joint.endpointA;
   const auto&ends=fittedBoneEnds[static_cast<std::size_t>(boneIndex)];
   return ends[static_cast<std::size_t>(flipped?1-endpoint:endpoint)];
  };
  std::vector<unsigned char> inComponent(fittedBoneEnds.size(),0);
  auto componentJointCost=[&](const std::vector<std::size_t>&component,const std::vector<unsigned char>&flips)->double{
   double cost=0.0;
   for(const auto&joint:boneRigJoints_){
    if(joint.boneA<0||joint.boneB<0||joint.endpointA<0||joint.endpointA>1||joint.endpointB<0||joint.endpointB>1)continue;
    const auto a=static_cast<std::size_t>(joint.boneA),b=static_cast<std::size_t>(joint.boneB);
    if(a>=fittedBoneEnds.size()||b>=fittedBoneEnds.size()||!inComponent[a]||!inComponent[b]||!fittedBoneEndsValid[a]||!fittedBoneEndsValid[b])continue;
    const auto&pa=jointEndpointPosition(joint,false,flips[a]!=0);
    const auto&pb=jointEndpointPosition(joint,true,flips[b]!=0);
    const double dx=static_cast<double>(pa.x)-pb.x,dy=static_cast<double>(pa.y)-pb.y,dz=static_cast<double>(pa.z)-pb.z;
    cost+=dx*dx+dy*dy+dz*dz;
   }
   return cost;
  };
  std::vector<unsigned char> visitedBone(fittedBoneEnds.size(),0);
  for(std::size_t root=0;root<fittedBoneEnds.size();++root){
   if(visitedBone[root]||!fittedBoneEndsValid[root]||jointAdjacency[root].empty())continue;
   std::vector<std::size_t> component;component.push_back(root);visitedBone[root]=1;
   for(std::size_t cursor=0;cursor<component.size();++cursor)for(const auto next:jointAdjacency[component[cursor]])if(!visitedBone[next]){visitedBone[next]=1;component.push_back(next);}
   for(const auto bi:component)inComponent[bi]=1;
   std::vector<unsigned char> trial=boneEndpointFlip,best=boneEndpointFlip;
   double bestCost=std::numeric_limits<double>::max();
   if(component.size()<=16U){
    const std::uint64_t assignmentCount=std::uint64_t{1}<<component.size();
    for(std::uint64_t mask=0;mask<assignmentCount;++mask){
     for(std::size_t bit=0;bit<component.size();++bit)trial[component[bit]]=static_cast<unsigned char>((mask>>bit)&1U);
     const double cost=componentJointCost(component,trial);
     if(cost<bestCost){bestCost=cost;for(const auto bi:component)best[bi]=trial[bi];}
    }
   }else{
    // Large rigs: use multiple deterministic starting assignments and
    // coordinate descent, retaining the lowest full-component objective.
    for(int seed=0;seed<2;++seed){
     for(const auto bi:component)trial[bi]=static_cast<unsigned char>(seed);
     for(std::size_t sweep=0;sweep<component.size()*2U;++sweep){
      bool changed=false;
      for(const auto bi:component){
       const unsigned char old=trial[bi];trial[bi]=static_cast<unsigned char>(1U-old);
       const double flippedCost=componentJointCost(component,trial);
       trial[bi]=old;const double currentCost=componentJointCost(component,trial);
       if(flippedCost+1.0e-10<currentCost){trial[bi]=static_cast<unsigned char>(1U-old);changed=true;}
      }
      if(!changed)break;
     }
     const double cost=componentJointCost(component,trial);
     if(cost<bestCost){bestCost=cost;for(const auto bi:component)best[bi]=trial[bi];}
    }
   }
   for(const auto bi:component){boneEndpointFlip[bi]=best[bi];inComponent[bi]=0;}
  }
  for(std::size_t bi=0;bi<boneEndpointFlip.size();++bi)if(boneEndpointFlip[bi])std::swap(fittedBoneEnds[bi][0],fittedBoneEnds[bi][1]);
  // Resolve each named joint against this frame's fitted endpoint positions.
  for(const auto&joint:boneRigJoints_){
   if(joint.boneA<0||joint.boneB<0||joint.endpointA<0||joint.endpointA>1||joint.endpointB<0||joint.endpointB>1)continue;
   const auto a=static_cast<std::size_t>(joint.boneA),b=static_cast<std::size_t>(joint.boneB);
   if(a>=fittedBoneEnds.size()||b>=fittedBoneEnds.size()||!fittedBoneEndsValid[a]||!fittedBoneEndsValid[b])continue;
   auto&pa=fittedBoneEnds[a][static_cast<std::size_t>(joint.endpointA)];
   auto&pb=fittedBoneEnds[b][static_cast<std::size_t>(joint.endpointB)];
   const AnimationPoint shared{(pa.x+pb.x)*0.5f,(pa.y+pb.y)*0.5f,(pa.z+pb.z)*0.5f};pa=shared;pb=shared;
  }
  int hoveredBone=-1,hoveredBoneEndpoint=-1;float nearestEndpointDistance=13.0f;
  if(boneRigWindowOpen_&&boneRigModelEid_==linkedModelEid&&!boneRigBones_.empty()&&hovered&&!viewportToolbarOwnsMouse&&!animationFaceEditing_){
   // Bone bodies are not selectable. Only exact fitted Head/Tail points are pickable.
   for(std::size_t bi=0;bi<boneRigBones_.size();++bi)if(fittedBoneEndsValid[bi])for(int endpoint=0;endpoint<2;++endpoint){
    const auto&p=fittedBoneEnds[bi][static_cast<std::size_t>(endpoint)];const ImVec2 screen=project(p.x,p.y,p.z);
    const float distance=std::hypot(io.MousePos.x-screen.x,io.MousePos.y-screen.y);
    if(distance<nearestEndpointDistance){nearestEndpointDistance=distance;hoveredBone=static_cast<int>(bi);hoveredBoneEndpoint=endpoint;}
   }
  }
  bool boneRotationStarted=false;
  bool boneSelectionClicked=false;
  if(boneRigWindowOpen_&&hoveredBone>=0&&hoveredBoneEndpoint>=0&&ImGui::IsMouseClicked(ImGuiMouseButton_Right)&&!viewportToolbarOwnsMouse){
   boneRigContextBone_=hoveredBone;boneRigContextEndpoint_=hoveredBoneEndpoint;ImGui::OpenPopup("Bone Joint Context");
  }
  if(boneRigWindowOpen_&&boneRigConnectSourceBone_>=0&&ImGui::IsKeyPressed(ImGuiKey_Escape)){
   boneRigConnectSourceBone_=-1;boneRigConnectSourceEndpoint_=-1;status_="Joint connection cancelled.";
  }
  if(hoveredBone>=0&&hoveredBoneEndpoint>=0&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!io.KeyShift&&!boneRotationStarted&&!viewportToolbarOwnsMouse){
   const std::pair<int,int> target{hoveredBone,hoveredBoneEndpoint};
   if(boneRigConnectSourceBone_>=0){
    const auto source=std::pair<int,int>{boneRigConnectSourceBone_,boneRigConnectSourceEndpoint_};
    if(source.first==target.first)status_="A joint must connect endpoints on two different bones.";
    else{
     const auto existing=std::find_if(boneRigJoints_.begin(),boneRigJoints_.end(),[&](const BoneRigJoint&j){
      return (j.boneA==source.first&&j.endpointA==source.second&&j.boneB==target.first&&j.endpointB==target.second)||
             (j.boneB==source.first&&j.endpointB==source.second&&j.boneA==target.first&&j.endpointA==target.second);
     });
     if(existing==boneRigJoints_.end()){
      BoneRigJoint joint;joint.name="Joint "+std::to_string(boneRigJoints_.size()+1U);
      joint.boneA=source.first;joint.endpointA=source.second;joint.boneB=target.first;joint.endpointB=target.second;
      boneRigJoints_.push_back(std::move(joint));status_="Created a named joint between the selected endpoints.";
     }else status_="Those exact endpoints are already connected.";
    }
    boneRigConnectSourceBone_=-1;boneRigConnectSourceEndpoint_=-1;
   }else{
    auto selected=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),target);
    bool selectionChanged=false;
    const bool removing=io.KeyCtrl;
    if(removing){if(selected!=boneRigSelectedEndpoints_.end()){boneRigSelectedEndpoints_.erase(selected);selectionChanged=true;}}
    else if(selected==boneRigSelectedEndpoints_.end()){boneRigSelectedEndpoints_.push_back(target);selectionChanged=true;}
    // A linked endpoint is the same logical joint: select/deselect both endpoint identities together.
    for(const auto&joint:boneRigJoints_){
     std::pair<int,int> other{-1,-1};
     if(joint.boneA==target.first&&joint.endpointA==target.second)other={joint.boneB,joint.endpointB};
     else if(joint.boneB==target.first&&joint.endpointB==target.second)other={joint.boneA,joint.endpointA};
     if(other.first<0)continue;
     auto linked=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),other);
     if(removing){if(linked!=boneRigSelectedEndpoints_.end()){boneRigSelectedEndpoints_.erase(linked);selectionChanged=true;}}
     else if(linked==boneRigSelectedEndpoints_.end()){boneRigSelectedEndpoints_.push_back(other);selectionChanged=true;}
    }
    boneRigSelectedBones_.clear();boneRigSelectedBone_=-1;
    for(std::size_t bi=0;bi<boneRigBones_.size();++bi){
     const bool head=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),std::pair<int,int>{static_cast<int>(bi),0})!=boneRigSelectedEndpoints_.end();
     const bool tail=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),std::pair<int,int>{static_cast<int>(bi),1})!=boneRigSelectedEndpoints_.end();
     if(head&&tail){boneRigSelectedBones_.push_back(static_cast<int>(bi));boneRigSelectedBone_=static_cast<int>(bi);}
    }
    animationSelectedVertices_.clear();
    for(const auto&point:boneRigSelectedEndpoints_){
     if(point.first<0||static_cast<std::size_t>(point.first)>=boneRigBones_.size()||!fittedBoneEndsValid[static_cast<std::size_t>(point.first)])continue;
     const auto&ends=fittedBoneEnds[static_cast<std::size_t>(point.first)];const auto&tip=ends[static_cast<std::size_t>(point.second)];const auto&other=ends[static_cast<std::size_t>(1-point.second)];
     const float dx=other.x-tip.x,dy=other.y-tip.y,dz=other.z-tip.z;const float span=std::sqrt(dx*dx+dy*dy+dz*dz);const float cutoff=std::max(0.001f,span*0.38f);
     for(const int vertex:boneRigBones_[static_cast<std::size_t>(point.first)].vertices)if(vertex>=0&&static_cast<std::size_t>(vertex)<displayPositions.size()){
      const auto&p=displayPositions[static_cast<std::size_t>(vertex)];const float x=p.x-tip.x,y=p.y-tip.y,z=p.z-tip.z;
      if(std::sqrt(x*x+y*y+z*z)<=cutoff&&std::find(animationSelectedVertices_.begin(),animationSelectedVertices_.end(),vertex)==animationSelectedVertices_.end())animationSelectedVertices_.push_back(vertex);
     }
    }
    // A segment becomes selected/editable as a whole only after both points are selected.
    for(const int selectedBone:boneRigSelectedBones_)for(const int vertex:boneRigBones_[static_cast<std::size_t>(selectedBone)].vertices)
     if(vertex>=0&&std::find(animationSelectedVertices_.begin(),animationSelectedVertices_.end(),vertex)==animationSelectedVertices_.end())animationSelectedVertices_.push_back(vertex);
    animationSelectedVertex_=animationSelectedVertices_.empty()?-1:animationSelectedVertices_.front();
    boneSelectionClicked=selectionChanged;status_="Selected "+std::to_string(boneRigSelectedEndpoints_.size())+" endpoint(s).";
   }
  }
  if(ImGui::BeginPopup("Bone Joint Context")){
   if(boneRigContextBone_>=0&&static_cast<std::size_t>(boneRigContextBone_)<boneRigBones_.size()){
    ImGui::Text("%s %s",boneRigBones_[static_cast<std::size_t>(boneRigContextBone_)].name.c_str(),boneRigContextEndpoint_==0?"Head":"Tail");
    if(ImGui::MenuItem("Connect to...")){
     boneRigConnectSourceBone_=boneRigContextBone_;boneRigConnectSourceEndpoint_=boneRigContextEndpoint_;
     status_="Select the exact target Head or Tail on another bone (Esc cancels).";
    }
    for(std::size_t ji=0;ji<boneRigJoints_.size();++ji){
     const auto&joint=boneRigJoints_[ji];
     const bool touches=(joint.boneA==boneRigContextBone_&&joint.endpointA==boneRigContextEndpoint_)||(joint.boneB==boneRigContextBone_&&joint.endpointB==boneRigContextEndpoint_);
     if(touches&&ImGui::MenuItem(("Disconnect "+joint.name).c_str())){boneRigJoints_.erase(boneRigJoints_.begin()+static_cast<std::ptrdiff_t>(ji));status_="Disconnected the selected joint.";break;}
    }
   }
   ImGui::EndPopup();
  }
  auto isAnimationVertexSelected=[&](int index){return std::find(animationSelectedVertices_.begin(),animationSelectedVertices_.end(),index)!=animationSelectedVertices_.end();};
  auto rotateBoneVector=[](AnimationPoint v,const std::array<float,3>&euler){
   const float cx=std::cos(euler[0]),sx=std::sin(euler[0]),cy=std::cos(euler[1]),sy=std::sin(euler[1]),cz=std::cos(euler[2]),sz=std::sin(euler[2]);
   const float y1=v.y*cx-v.z*sx,z1=v.y*sx+v.z*cx;
   const float x2=v.x*cy+z1*sy,z2=-v.x*sy+z1*cy;
   return AnimationPoint(x2*cz-y1*sz,x2*sz+y1*cz,z2);
  };
  auto selectedBoneValid=[&](){
   const bool hasBone=boneRigModelEid_==linkedModelEid&&boneRigSelectedBone_>=0&&static_cast<std::size_t>(boneRigSelectedBone_)<boneRigBones_.size()&&!boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)].vertices.empty();
   const bool hasVertexSelection=(animationShowVertices_||boneRigWindowOpen_)&&!animationSelectedVertices_.empty();
   return boneRigRotateMode_&&(hasBone||hasVertexSelection)&&poseFrameIndex>=0&&frame.verticesDecoded;
  };
  auto bonePivotWorld=[&](){
   if(boneRigSelectedBone_<0||static_cast<std::size_t>(boneRigSelectedBone_)>=boneRigBones_.size()||boneRigModelEid_!=linkedModelEid)return selectedVertexPivot();
   const auto&bone=boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)];
   if(bone.pivotInitialized&&!bone.vertices.empty())
    return AnimationPoint((bone.pivotX+static_cast<float>(frame.xOffset)/4.0f)*modelScaleX,
                          (bone.pivotZ+static_cast<float>(frame.yOffset)/4.0f)*modelScaleY,
                          (bone.pivotY+static_cast<float>(frame.zOffset)/4.0f)*modelScaleZ);
   AnimationPoint pivot(0.0f,0.0f,0.0f);std::size_t count=0;
   for(const int index:bone.vertices)if(index>=0&&static_cast<std::size_t>(index)<displayPositions.size()){
    const auto&p=displayPositions[static_cast<std::size_t>(index)];pivot.x+=p.x;pivot.y+=p.y;pivot.z+=p.z;++count;
   }
   if(count){const float inv=1.0f/static_cast<float>(count);pivot.x*=inv;pivot.y*=inv;pivot.z*=inv;return pivot;}
   return selectedVertexPivot();
  };
  const std::uint64_t boneRotationKey=(static_cast<std::uint64_t>(animationEntry->eid)<<32U)|static_cast<std::uint32_t>(poseFrameIndex);
  auto boneEuler=[&]()->std::array<float,3>{
   if(boneRigSelectedBone_<0||static_cast<std::size_t>(boneRigSelectedBone_)>=boneRigBones_.size()||boneRigModelEid_!=linkedModelEid||boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)].vertices.empty())return {0.0f,0.0f,0.0f};
   const auto&rotations=boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)].frameRotations;
   const auto it=rotations.find(boneRotationKey);return it==rotations.end()?std::array<float,3>{0.0f,0.0f,0.0f}:it->second;
  };
  auto boneRotationAxisVector=[&](int axis){
   AnimationPoint v=axis==0?AnimationPoint(1,0,0):(axis==1?AnimationPoint(0,1,0):AnimationPoint(0,0,1));
   return boneRigLocalSpace_?rotateBoneVector(v,boneEuler()):v;
  };
  auto boneRingPoint=[&](const AnimationPoint&pivot,int axis,float angle,float radius){
   AnimationPoint u=axis==0?AnimationPoint(0,1,0):(axis==1?AnimationPoint(1,0,0):AnimationPoint(1,0,0));
   AnimationPoint v=axis==0?AnimationPoint(0,0,1):(axis==1?AnimationPoint(0,0,1):AnimationPoint(0,1,0));
   if(boneRigLocalSpace_){const auto e=boneEuler();u=rotateBoneVector(u,e);v=rotateBoneVector(v,e);}
   return AnimationPoint(pivot.x+radius*(u.x*std::cos(angle)+v.x*std::sin(angle)),
                         pivot.y+radius*(u.y*std::cos(angle)+v.y*std::sin(angle)),
                         pivot.z+radius*(u.z*std::cos(angle)+v.z*std::sin(angle)));
  };
  if(selectedBoneValid()&&hovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!io.KeyShift&&!viewportToolbarOwnsMouse){
   const AnimationPoint pivot=bonePivotWorld();const ImVec2 center=project(pivot.x,pivot.y,pivot.z);
   const float radius=std::clamp(animationGridRadius_*0.28f,0.25f,2.0f);float bestDistance=22.0f;int pickedAxis=-1;
   for(int axis=0;axis<3;++axis){
    ImVec2 previous=project(boneRingPoint(pivot,axis,0.0f,radius).x,boneRingPoint(pivot,axis,0.0f,radius).y,boneRingPoint(pivot,axis,0.0f,radius).z);
    for(int segment=1;segment<=64;++segment){
     const float angle=6.28318530718f*static_cast<float>(segment)/64.0f;const auto point=boneRingPoint(pivot,axis,angle,radius);const ImVec2 current=project(point.x,point.y,point.z);
     const float vx=current.x-previous.x,vy=current.y-previous.y,len2=vx*vx+vy*vy;
     if(len2>0.01f){const float t=std::clamp(((io.MousePos.x-previous.x)*vx+(io.MousePos.y-previous.y)*vy)/len2,0.0f,1.0f);const float dx=io.MousePos.x-(previous.x+vx*t),dy=io.MousePos.y-(previous.y+vy*t);const float distance=std::sqrt(dx*dx+dy*dy);if(distance<bestDistance){bestDistance=distance;pickedAxis=axis;}}
     previous=current;
    }
   }
   if(pickedAxis>=0){
    const bool hasSelectedBone=boneRigModelEid_==linkedModelEid&&boneRigSelectedBone_>=0&&static_cast<std::size_t>(boneRigSelectedBone_)<boneRigBones_.size()&&!boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)].vertices.empty();
    const std::vector<int>&rotationVertices=hasSelectedBone?boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)].vertices:animationSelectedVertices_;
    boneRotationDrag=BoneRotationDragState{};boneRotationDrag.active=true;boneRotationDrag.chunk=animationViewerChunk_;boneRotationDrag.entry=animationViewerEntry_;boneRotationDrag.frame=poseFrameIndex;boneRotationDrag.bone=hasSelectedBone?boneRigSelectedBone_:-1;boneRotationDrag.axis=pickedAxis;boneRotationDrag.pivot=pivot;boneRotationDrag.rotationAxis=boneRotationAxisVector(pickedAxis);boneRotationDrag.startAngle=std::atan2(io.MousePos.y-center.y,io.MousePos.x-center.x);boneRotationDrag.initialEuler=boneEuler();boneRotationDrag.initialOffsets={frame.xOffset,frame.yOffset,frame.zOffset};boneRotationDrag.allOriginal=frame.vertices;
    const std::uint64_t restKey=(static_cast<std::uint64_t>(animationEntry->eid)<<32U)|static_cast<std::uint32_t>(poseFrameIndex);
    const std::vector<Crash::NsfAnimationVertex>*restPose=nullptr;
    if(hasSelectedBone){
     auto&bone=boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)];
     auto restIt=bone.frameRestVertices.find(restKey);
     if(restIt==bone.frameRestVertices.end()){
      std::vector<Crash::NsfAnimationVertex>rest;rest.reserve(bone.vertices.size());
      for(const int index:bone.vertices)if(index>=0&&static_cast<std::size_t>(index)<frame.vertices.size())rest.push_back(frame.vertices[static_cast<std::size_t>(index)]);
      if(rest.size()==bone.vertices.size()){
       restIt=bone.frameRestVertices.emplace(restKey,std::move(rest)).first;
       bone.frameRestOffsets[restKey]={frame.xOffset,frame.yOffset,frame.zOffset};
      }
      if(bone.frameRotations.find(restKey)!=bone.frameRotations.end()){
       bone.frameRotations[restKey]={0.0f,0.0f,0.0f};
       boneRotationDrag.initialEuler={0.0f,0.0f,0.0f};
      }
     }
     if(restIt!=bone.frameRestVertices.end()){
      restPose=&restIt->second;
      const auto offsetIt=bone.frameRestOffsets.find(restKey);
      if(offsetIt!=bone.frameRestOffsets.end())boneRotationDrag.restOffsets=offsetIt->second;
      else boneRotationDrag.restOffsets={frame.xOffset,frame.yOffset,frame.zOffset};
     }else boneRotationDrag.restOffsets={frame.xOffset,frame.yOffset,frame.zOffset};
    }else boneRotationDrag.restOffsets={frame.xOffset,frame.yOffset,frame.zOffset};
    for(std::size_t i=0;i<rotationVertices.size();++i){
     const int index=rotationVertices[i];if(index<0||static_cast<std::size_t>(index)>=frame.vertices.size())continue;
     boneRotationDrag.indices.push_back(index);
     boneRotationDrag.original.push_back(restPose&&i<restPose->size()?(*restPose)[i]:frame.vertices[static_cast<std::size_t>(index)]);
    }
    if(boneRotationDrag.indices.empty())boneRotationDrag.active=false;
    else{animationPlaying_=false;animationPlaybackFrame_=static_cast<double>(poseFrameIndex);animationFrame_=poseFrameIndex;boneRotationStarted=true;ImGui::SetActiveID(ImGui::GetID("AnimationViewerCanvas"),ImGui::GetCurrentWindow());}
   }
  }
  auto applyBoneRotation=[&](){
   if(!boneRotationDrag.active||boneRotationDrag.chunk!=animationViewerChunk_||boneRotationDrag.entry!=animationViewerEntry_||boneRotationDrag.frame!=poseFrameIndex)return;
   const AnimationPoint axis=boneRotationDrag.rotationAxis;float angle=std::atan2(io.MousePos.y-project(boneRotationDrag.pivot.x,boneRotationDrag.pivot.y,boneRotationDrag.pivot.z).y,io.MousePos.x-project(boneRotationDrag.pivot.x,boneRotationDrag.pivot.y,boneRotationDrag.pivot.z).x)-boneRotationDrag.startAngle;if(io.KeyShift)angle=std::round(angle/0.2617993878f)*0.2617993878f;
   const float snappedAngle=angle;
   const float c=std::cos(snappedAngle),sn=std::sin(snappedAngle);Crash::NsfAnimationFrame rotationFrame=frame;rotationFrame.xOffset=boneRotationDrag.restOffsets[0];rotationFrame.yOffset=boneRotationDrag.restOffsets[1];rotationFrame.zOffset=boneRotationDrag.restOffsets[2];
   auto rotateFromRest=[&](const AnimationPoint&world){
    AnimationPoint offset(world.x-boneRotationDrag.pivot.x,world.y-boneRotationDrag.pivot.y,world.z-boneRotationDrag.pivot.z);
    if(boneRotationDrag.bone>=0)offset=rotateBoneVector(offset,boneRotationDrag.initialEuler);
    const float dot=axis.x*offset.x+axis.y*offset.y+axis.z*offset.z;
    const float rx=offset.x*c+(axis.y*offset.z-axis.z*offset.y)*sn+axis.x*dot*(1.0f-c);
    const float ry=offset.y*c+(axis.z*offset.x-axis.x*offset.z)*sn+axis.y*dot*(1.0f-c);
    const float rz=offset.z*c+(axis.x*offset.y-axis.y*offset.x)*sn+axis.z*dot*(1.0f-c);
    return AnimationPoint(boneRotationDrag.pivot.x+rx,boneRotationDrag.pivot.y+ry,boneRotationDrag.pivot.z+rz);
   };
   std::vector<std::size_t>indices;std::vector<Crash::NsfAnimationVertex>targets;
   if(animation.isCrash3){
    indices.reserve(boneRotationDrag.indices.size());targets.reserve(boneRotationDrag.original.size());
    for(std::size_t i=0;i<boneRotationDrag.original.size();++i){
     const auto&v=boneRotationDrag.original[i];const AnimationPoint world=transformVertex(v,rotationFrame,model);
     const AnimationPoint rotated=rotateFromRest(world);
     const float wx=rotated.x,wy=rotated.y,wz=rotated.z;
     Crash::NsfAnimationVertex target=v;
     const long rotatedX=std::lround(wx/modelScaleX-static_cast<float>(frame.xOffset)/4.0f);
     const long rotatedZ=std::lround(wy/modelScaleY-static_cast<float>(frame.yOffset)/4.0f);
     const long rotatedY=std::lround(wz/modelScaleZ-static_cast<float>(frame.zOffset)/4.0f);
     if(rotatedX<std::numeric_limits<std::int32_t>::min()||rotatedX>std::numeric_limits<std::int32_t>::max()||rotatedY<std::numeric_limits<std::int32_t>::min()||rotatedY>std::numeric_limits<std::int32_t>::max()||rotatedZ<std::numeric_limits<std::int32_t>::min()||rotatedZ>std::numeric_limits<std::int32_t>::max()){
      status_="Rotation exceeds the editor's supported coordinate precision.";
      return;
     }
     target.x=static_cast<int>(rotatedX);target.z=static_cast<int>(rotatedZ);target.y=static_cast<int>(rotatedY);
     indices.push_back(static_cast<std::size_t>(boneRotationDrag.indices[i]));targets.push_back(target);
    }
    if(!nsf_.setAnimationFrameVertices(animationChunkIndex,animationEntryIndex,static_cast<std::size_t>(poseFrameIndex),indices,targets)){
     status_="Could not update the editable animation pose.";
     return;
    }
   }else{
    if(!frame.verticesDecoded||frame.vertices.empty())return;
    targets=boneRotationDrag.allOriginal;indices.reserve(targets.size());for(std::size_t i=0;i<targets.size();++i)indices.push_back(i);
    for(std::size_t i=0;i<boneRotationDrag.original.size();++i){
     const int vertexIndex=boneRotationDrag.indices[i];if(vertexIndex<0||static_cast<std::size_t>(vertexIndex)>=targets.size())return;
     const auto&v=boneRotationDrag.original[i];const AnimationPoint world=transformVertex(v,rotationFrame,model);
     const AnimationPoint rotated=rotateFromRest(world);
     const float wx=rotated.x,wy=rotated.y,wz=rotated.z;
     const long x=std::lround(wx/modelScaleX-static_cast<float>(frame.xOffset)/4.0f);
     const long z=std::lround(wy/modelScaleY-static_cast<float>(frame.yOffset)/4.0f);
     const long y=std::lround(wz/modelScaleZ-static_cast<float>(frame.zOffset)/4.0f);
     if(x<std::numeric_limits<std::int32_t>::min()||x>std::numeric_limits<std::int32_t>::max()||y<std::numeric_limits<std::int32_t>::min()||y>std::numeric_limits<std::int32_t>::max()||z<std::numeric_limits<std::int32_t>::min()||z>std::numeric_limits<std::int32_t>::max()){status_="Rotation exceeds the editor's supported coordinate precision.";return;}
     auto&target=targets[static_cast<std::size_t>(vertexIndex)];
     target.x=static_cast<std::int32_t>(x);target.z=static_cast<std::int32_t>(z);target.y=static_cast<std::int32_t>(y);
    }
    if(!nsf_.setAnimationFrameVertices(animationChunkIndex,animationEntryIndex,static_cast<std::size_t>(poseFrameIndex),indices,targets)){
     status_="Could not update the editable animation pose.";
     return;
    }
   }
   auto euler=boneRotationDrag.initialEuler;euler[static_cast<std::size_t>(boneRotationDrag.axis)]+=snappedAngle;
   if(boneRotationDrag.bone>=0&&static_cast<std::size_t>(boneRotationDrag.bone)<boneRigBones_.size())boneRigBones_[static_cast<std::size_t>(boneRotationDrag.bone)].frameRotations[boneRotationKey]=euler;
  };
  if(boneRotationDrag.active&&(boneRotationDrag.chunk!=animationViewerChunk_||boneRotationDrag.entry!=animationViewerEntry_||boneRotationDrag.frame!=poseFrameIndex))boneRotationDrag.active=false;
  if(boneRotationDrag.active&&ImGui::IsMouseDown(ImGuiMouseButton_Left))ImGui::SetActiveID(ImGui::GetID("AnimationViewerCanvas"),ImGui::GetCurrentWindow());
  if(boneRotationDrag.active&&ImGui::IsMouseReleased(ImGuiMouseButton_Left)){applyBoneRotation();boneRotationDrag.active=false;ImGui::ClearActiveID();}
  else if(boneRotationDrag.active&&ImGui::IsMouseDragging(ImGuiMouseButton_Left,1.0f))applyBoneRotation();
  bool vertexDragStarted=false;
  int vertexGizmoAxis=-1;
  bool vertexGizmoHandleHovered=false;
  if((animationShowVertices_||boneRigWindowOpen_)&&!animationCollisionViewer_&&hovered&&!viewportToolbarOwnsMouse&&!animationSelectedVertices_.empty()&&vertexToolMode!=VertexToolMode::FreeMove){
   const auto gizmoPivot=selectedVertexPivot();
   const ImVec2 gizmoCenter=project(gizmoPivot.x,gizmoPivot.y,gizmoPivot.z);
   if(gizmoCenter.x>-99999.0f){
    if(vertexToolMode==VertexToolMode::AxisMove){
     const float axisLength=std::clamp(animationGridRadius_*0.28f,0.8f,8.0f);
     float bestDistance=36.0f;
     for(int axis=0;axis<3;++axis){
      const auto direction=axisWorldVector(axis);
      const ImVec2 end=project(gizmoPivot.x+direction.x*axisLength,gizmoPivot.y+direction.y*axisLength,gizmoPivot.z+direction.z*axisLength);
      const float vx=end.x-gizmoCenter.x,vy=end.y-gizmoCenter.y,len2=vx*vx+vy*vy;
      if(len2<1.0f)continue;
      const float t=std::clamp(((io.MousePos.x-gizmoCenter.x)*vx+(io.MousePos.y-gizmoCenter.y)*vy)/len2,0.0f,1.0f);
      const float dx=io.MousePos.x-(gizmoCenter.x+vx*t),dy=io.MousePos.y-(gizmoCenter.y+vy*t);
      const float distance=std::sqrt(dx*dx+dy*dy);
      if(t>0.12f&&distance<bestDistance){bestDistance=distance;vertexGizmoAxis=axis;}
     }
     vertexGizmoHandleHovered=vertexGizmoAxis>=0;
    }else if(vertexToolMode==VertexToolMode::Scale&&animationSelectedVertices_.size()>=2U){
     const ImVec2 handle(gizmoCenter.x+14.0f,gizmoCenter.y-14.0f);
     vertexGizmoHandleHovered=std::hypot(io.MousePos.x-handle.x,io.MousePos.y-handle.y)<=12.0f;
    }
   }
  }
  if(animationShowVertices_&&hovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!io.KeyShift&&hoveredVertex<0&&!vertexGizmoHandleHovered&&!boneRotationStarted&&!boneSelectionClicked&&hoveredBone<0&&!viewportToolbarOwnsMouse&&!collisionDragStarted&&!(animationCollisionViewer_&&hoveredCollisionIndex>=0)){
   vertexBox.pending=true;vertexBox.active=false;vertexBox.start=io.MousePos;vertexBox.current=io.MousePos;vertexBox.add=boneRigWindowOpen_;vertexBox.subtract=io.KeyCtrl;
  }
  if(vertexBox.pending&&ImGui::IsMouseDown(ImGuiMouseButton_Left)){
   vertexBox.current=io.MousePos;
   if(std::fabs(vertexBox.current.x-vertexBox.start.x)+std::fabs(vertexBox.current.y-vertexBox.start.y)>5.0f)vertexBox.active=true;
  }
  if(vertexBox.pending&&ImGui::IsMouseReleased(ImGuiMouseButton_Left)){
   vertexBox.current=io.MousePos;
   if(vertexBox.active){
    const float left=std::min(vertexBox.start.x,vertexBox.current.x),right=std::max(vertexBox.start.x,vertexBox.current.x);
    const float top=std::min(vertexBox.start.y,vertexBox.current.y),bottom=std::max(vertexBox.start.y,vertexBox.current.y);
    if(!vertexBox.add&&!vertexBox.subtract)animationSelectedVertices_.clear();
    for(std::size_t vi=0;vi<displayPositions.size();++vi){
     const auto&p=displayPositions[vi];const ImVec2 screen=project(p.x,p.y,p.z);
     if(screen.x<left||screen.x>right||screen.y<top||screen.y>bottom||!vertexIsVisible(vi))continue;
     const int index=static_cast<int>(vi);auto it=std::find(animationSelectedVertices_.begin(),animationSelectedVertices_.end(),index);
     if(vertexBox.subtract){if(it!=animationSelectedVertices_.end())animationSelectedVertices_.erase(it);}
     else if(it==animationSelectedVertices_.end())animationSelectedVertices_.push_back(index);
    }
    animationSelectedVertex_=animationSelectedVertices_.empty()?-1:animationSelectedVertices_.back();
   }else if(!vertexBox.add&&!vertexBox.subtract&&!boneRigWindowOpen_){animationSelectedVertices_.clear();animationSelectedVertex_=-1;}
   if(!animationSelectedVertices_.empty()){animationPlaybackFrame_=static_cast<double>(poseFrameIndex);animationFrame_=poseFrameIndex;animationPlaying_=false;animationFrameEditorOpen_=true;}
   vertexBox.pending=false;vertexBox.active=false;
  }
  if((animationShowVertices_||boneRigWindowOpen_)&&hovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!io.KeyShift&&!io.KeyCtrl&&!boneRotationStarted&&!boneSelectionClicked&&!vertexBox.pending&&!viewportToolbarOwnsMouse&&!collisionDragStarted&&!(animationCollisionViewer_&&hoveredCollisionIndex>=0)){
   int dragAxis=-1;bool canStart=false;
   if(!animationSelectedVertices_.empty()&&vertexToolMode==VertexToolMode::FreeMove)
    canStart=boneRigWindowOpen_?hoveredBone>=0&&hoveredBoneEndpoint>=0&&std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),std::pair<int,int>{hoveredBone,hoveredBoneEndpoint})!=boneRigSelectedEndpoints_.end():(hoveredVertex>=0&&isAnimationVertexSelected(hoveredVertex));
   else if(!animationSelectedVertices_.empty()&&vertexToolMode==VertexToolMode::AxisMove){
    dragAxis=vertexGizmoAxis;canStart=vertexGizmoHandleHovered;
   }else if(!animationSelectedVertices_.empty()&&vertexToolMode==VertexToolMode::Scale){
    canStart=vertexGizmoHandleHovered;
   }
   if(canStart){vertexDragStarted=beginVertexDrag(dragAxis);if(vertexDragStarted)ImGui::SetActiveID(ImGui::GetID("AnimationViewerCanvas"),ImGui::GetCurrentWindow());}
  }
  if(vertexDrag.active&&ImGui::IsMouseReleased(ImGuiMouseButton_Left)){applyVertexDrag();vertexDrag.active=false;ImGui::ClearActiveID();}
  else if(vertexDrag.active&&ImGui::IsMouseDragging(ImGuiMouseButton_Left,1.0f))applyVertexDrag();
  else if(vertexDrag.active&&!ImGui::IsMouseDown(ImGuiMouseButton_Left))vertexDrag.active=false;
  const bool leftOrbitGesture=(animationShowVertices_||animationCollisionViewer_||boneRigWindowOpen_)
   ?(io.KeyShift&&ImGui::IsMouseDragging(ImGuiMouseButton_Left))
   :ImGui::IsMouseDragging(ImGuiMouseButton_Left);
  const bool orbitDragging=ImGui::IsMouseDragging(ImGuiMouseButton_Middle)||leftOrbitGesture;
  if(active&&!viewportToolbarOwnsMouse&&!collisionGizmoOwnsMouse&&!vertexDrag.active&&!collisionDrag.active&&!vertexBox.pending&&!boneRotationDrag.active&&!boneRotationStarted&&!vertexDragStarted&&!collisionDragStarted&&orbitDragging){
   animationYaw_-=io.MouseDelta.x*0.005f;
   animationPitch_=std::clamp(animationPitch_+io.MouseDelta.y*0.005f,-1.45f,1.45f);
   cameraTargetYaw=animationYaw_;cameraTargetPitch=animationPitch_;
  }
  if(active&&!viewportToolbarOwnsMouse&&!vertexDrag.active&&!collisionDrag.active&&!vertexBox.pending&&!boneRotationDrag.active&&!vertexDragStarted&&!collisionDragStarted&&ImGui::IsMouseDragging(ImGuiMouseButton_Right)){
   const float pan=animationDistance_*0.0018f;
   const float cyaw=std::cos(animationYaw_),syaw=std::sin(animationYaw_);
   animationTargetX_-=(-cyaw*io.MouseDelta.x+syaw*io.MouseDelta.y)*pan;
   animationTargetZ_-=(-syaw*io.MouseDelta.x-cyaw*io.MouseDelta.y)*pan;
  }
  if(animationShowVertices_&&hoveredVertex>=0&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!boneRotationStarted&&!boneSelectionClicked&&hoveredBone<0&&!collisionDragStarted&&!(animationCollisionViewer_&&hoveredCollisionIndex>=0)&&!vertexDragStarted&&!ImGui::IsMouseDragging(ImGuiMouseButton_Left,2.0f)){
   const auto selectedIt=std::find(animationSelectedVertices_.begin(),animationSelectedVertices_.end(),hoveredVertex);
   if(io.KeyCtrl){if(selectedIt!=animationSelectedVertices_.end())animationSelectedVertices_.erase(selectedIt);}
   else if(io.KeyShift||boneRigWindowOpen_){if(selectedIt==animationSelectedVertices_.end())animationSelectedVertices_.push_back(hoveredVertex);}
   else{animationSelectedVertices_.clear();animationSelectedVertices_.push_back(hoveredVertex);}
   animationSelectedVertex_=animationSelectedVertices_.empty()?-1:animationSelectedVertices_.back();
   animationPlaybackFrame_=static_cast<double>(poseFrameIndex);animationFrame_=poseFrameIndex;animationPlaying_=false;animationFrameEditorOpen_=true;animationFrameEditorFocus_=true;
  }
  if(vertexBox.pending&&vertexBox.active){
   const ImVec2 a(std::min(vertexBox.start.x,vertexBox.current.x),std::min(vertexBox.start.y,vertexBox.current.y));
   const ImVec2 b(std::max(vertexBox.start.x,vertexBox.current.x),std::max(vertexBox.start.y,vertexBox.current.y));
   const ImU32 color=vertexBox.subtract?IM_COL32(245,95,95,235):(vertexBox.add?IM_COL32(90,175,255,235):IM_COL32(120,205,255,235));
   dl->AddRectFilled(a,b,IM_COL32(90,165,235,28));dl->AddRect(a,b,color,0.0f,0,1.5f);
  }
  int hoveredFace=-1;float nearestFaceDepth=std::numeric_limits<float>::max();
  if(animationFaceEditing_&&hovered&&!viewportToolbarOwnsMouse&&model&&model->polygonsDecoded){
   const ImVec2 mouse=io.MousePos;
   for(std::size_t ti=0;ti<model->triangles.size();++ti){
    const auto&tri=model->triangles[ti];const int offset=static_cast<int>(frame.specialVertexCount);const int ids[3]={tri.a+offset,tri.b+offset,tri.c+offset};
    if(ids[0]<0||ids[1]<0||ids[2]<0||static_cast<std::size_t>(ids[0])>=displayPositions.size()||static_cast<std::size_t>(ids[1])>=displayPositions.size()||static_cast<std::size_t>(ids[2])>=displayPositions.size())continue;
    const auto&p0=displayPositions[static_cast<std::size_t>(ids[0])];const auto&p1=displayPositions[static_cast<std::size_t>(ids[1])];const auto&p2=displayPositions[static_cast<std::size_t>(ids[2])];
    const CameraPoint c0=toCamera(p0.x,p0.y,p0.z),c1=toCamera(p1.x,p1.y,p1.z),c2=toCamera(p2.x,p2.y,p2.z);
    if(c0.depth<=0.1f||c1.depth<=0.1f||c2.depth<=0.1f)continue;
    const ImVec2 a=projectCamera(c0),b=projectCamera(c1),c=projectCamera(c2);
    const float denominator=(b.y-c.y)*(a.x-c.x)+(c.x-b.x)*(a.y-c.y);
    if(std::fabs(denominator)<0.0001f)continue;
    const float wa=((b.y-c.y)*(mouse.x-c.x)+(c.x-b.x)*(mouse.y-c.y))/denominator;
    const float wb=((c.y-a.y)*(mouse.x-c.x)+(a.x-c.x)*(mouse.y-c.y))/denominator;
    const float wc=1.0f-wa-wb;
    if(wa<0.0f||wb<0.0f||wc<0.0f)continue;
    const float depth=wa*c0.depth+wb*c1.depth+wc*c2.depth;
    if(depth<nearestFaceDepth){nearestFaceDepth=depth;hoveredFace=static_cast<int>(ti);}
   }
  }
  animationHoveredFace_=hoveredFace;
  if(animationFaceEditing_&&hoveredFace>=0&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&!ImGui::IsMouseDragging(ImGuiMouseButton_Left,2.0f)&&(!animationShowVertices_||hoveredVertex<0)){
   animationSelectedFace_=hoveredFace;animationPlaying_=false;
  }
  // Keep the compact grid centered on the animation's initial bounds.
  // Its size and spacing remain fixed while the camera moves or zooms.
  constexpr float groundY=0.0f;
  // Keep the viewport reference grid fixed to the camera's initial framing.
  // Editing a frame offset moves only that frame's geometry, never the camera
  // reference or the grid beneath it.
  const float gridStep=std::max(0.25f,animationGridRadius_/4.0f);
  constexpr int gridLines=10;
  const float planeExtent=gridStep*static_cast<float>(gridLines);
  const float planeX=animationGridCenterX_;
  const float planeZ=animationGridCenterZ_;
  if(animationWireframe_){
  // Wireframe mode uses the ground grid as a reference only; no solid face is drawn.
  auto drawGridSegment=[&](float x1,float z1,float x2,float z2,ImU32 color,float width){
   CameraPoint a=toCamera(x1,groundY,z1),b=toCamera(x2,groundY,z2);
   constexpr float nearDepth=0.1f;
   if(a.depth<=nearDepth&&b.depth<=nearDepth)return;
   if(a.depth<=nearDepth||b.depth<=nearDepth){
    const float t=(nearDepth-a.depth)/(b.depth-a.depth);
    CameraPoint clipped{a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,nearDepth};
    if(a.depth<=nearDepth)a=clipped;else b=clipped;
   }
   dl->AddLine(projectCamera(a),projectCamera(b),color,width);
  };
  for(int i=-gridLines;i<=gridLines;++i){
   const float offset=static_cast<float>(i)*gridStep;
   const ImU32 gridColor=i==0?IM_COL32(105,112,124,210):IM_COL32(58,65,76,175);
   const float width=i==0?1.5f:1.0f;
   drawGridSegment(planeX+offset,planeZ-planeExtent,planeX+offset,planeZ+planeExtent,gridColor,width);
   drawGridSegment(planeX-planeExtent,planeZ+offset,planeX+planeExtent,planeZ+offset,gridColor,width);
  }
  }
  if(model&&model->polygonsDecoded&&!model->triangles.empty()){
   if(animationWireframe_){
    std::vector<ImVec2> projected(frame.vertices.size());
    std::vector<bool> visible(frame.vertices.size(),false);
    for(std::size_t i=0;i<frame.vertices.size();++i){const auto p=displayPositions[i];projected[i]=project(p.x,p.y,p.z);visible[i]=projected[i].x>-99999.0f;}
    for(const auto&tri:model->triangles){
     if(tri.a<0||tri.b<0||tri.c<0||static_cast<std::size_t>(tri.a)>=projected.size()||static_cast<std::size_t>(tri.b)>=projected.size()||static_cast<std::size_t>(tri.c)>=projected.size())continue;
     const auto a=static_cast<std::size_t>(tri.a),b=static_cast<std::size_t>(tri.b),c=static_cast<std::size_t>(tri.c);
     if(!visible[a]||!visible[b]||!visible[c])continue;
     ImU32 color=IM_COL32(165,190,220,235);
     if(tri.colorA<model->colors.size()){const auto&col=model->colors[tri.colorA];color=IM_COL32(col.r,col.g,col.b,235);}
     dl->AddLine(projected[a],projected[b],color,1.25f);dl->AddLine(projected[b],projected[c],color,1.25f);dl->AddLine(projected[c],projected[a],color,1.25f);
    }
    if(animationShowVertices_&&frame.verticesDecoded){
     for(std::size_t vi=0;vi<displayPositions.size();++vi){
      if(!visible[vi])continue;
      const bool selected=isAnimationVertexSelected(static_cast<int>(vi));
      const bool isHovered=static_cast<int>(vi)==hoveredVertex;
      const ImU32 color=selected?IM_COL32(40,225,105,255):IM_COL32(255,190,64,255);
      dl->AddCircleFilled(projected[vi],selected?6.5f:5.0f,color,16);
      dl->AddCircle(projected[vi],selected?8.0f:6.5f,IM_COL32(20,24,30,255),16,1.5f);
      if(isHovered)dl->AddCircle(projected[vi],10.0f,IM_COL32(255,65,65,255),20,2.0f);
     }
    }
   }else{
    struct Vertex{float x,y,z,w,r,g,b,a,u,v,noCull;};
    struct Gpu{unsigned int program=0,vao=0,vbo=0,fbo=0,color=0,depth=0;int width=0,height=0;bool ready=false;std::map<std::tuple<const std::vector<std::uint8_t>*,int,int,int>,unsigned int> textures;std::string path;};
    static Gpu gpu;
    auto shader=[](unsigned int type,const char*source){unsigned int id=GL::CreateShader(type);if(!id)return 0U;GL::ShaderSource(id,1,&source,nullptr);GL::CompileShader(id);int ok=0;GL::GetShaderiv(id,0x8B81U,&ok);if(!ok){GL::DeleteShader(id);return 0U;}return id;};
    if(!gpu.ready){
     static const char*vsSource="#version 150\nin vec4 aPosition;in vec4 aColor;in vec2 aUV;in float aNoCull;out vec4 vColor;out vec2 vUV;flat out int vNoCull;void main(){gl_Position=aPosition;gl_PointSize=14.0;vColor=aColor;vUV=aUV;vNoCull=int(aNoCull+0.5);}";
     static const char*fsSource="#version 150\nflat in int vNoCull;in vec4 vColor;in vec2 vUV;out vec4 fragColor;uniform sampler2D uTexture;uniform int uHasTexture;uniform int uBlendMask;uniform int uBlendMode;uniform int uCullMode;uniform int uPointMode;void main(){if(uPointMode!=0){vec2 p=gl_PointCoord-vec2(0.5);if(dot(p,p)>0.25)discard;fragColor=vColor;return;}if(uCullMode!=0&&vNoCull==0){if(uCullMode==1&&!gl_FrontFacing)discard;if(uCullMode==2&&gl_FrontFacing)discard;}if(uHasTexture==0){if(uBlendMask!=3)discard;fragColor=vColor;return;}vec4 t=texture(uTexture,vUV);if(t.a<=0.0)discard;bool stp=t.a<0.999;if(uBlendMask==3){if(stp&&uBlendMode!=3)discard;}else if(uBlendMode!=uBlendMask)discard;float alpha=(uBlendMask==0&&uBlendMode==0&&stp)?0.5:1.0;fragColor=vec4(min(vColor.rgb*t.rgb*2.0,vec3(1.0)),alpha);}";
     unsigned int vs=shader(0x8B31U,vsSource),fs=shader(0x8B30U,fsSource);
     if(vs&&fs){gpu.program=GL::CreateProgram();GL::AttachShader(gpu.program,vs);GL::AttachShader(gpu.program,fs);GL::BindAttribLocation(gpu.program,0,"aPosition");GL::BindAttribLocation(gpu.program,1,"aColor");GL::BindAttribLocation(gpu.program,2,"aUV");GL::BindAttribLocation(gpu.program,3,"aNoCull");GL::LinkProgram(gpu.program);int ok=0;GL::GetProgramiv(gpu.program,0x8B82U,&ok);gpu.ready=ok!=0;}
     if(vs)GL::DeleteShader(vs);if(fs)GL::DeleteShader(fs);
     if(gpu.ready){GL::GenVertexArrays(1,&gpu.vao);GL::GenBuffers(1,&gpu.vbo);GL::BindVertexArray(gpu.vao);GL::BindBuffer(0x8892U,gpu.vbo);GL::EnableVertexAttribArray(0);GL::VertexAttribPointer(0,4,0x1406U,0,sizeof(Vertex),nullptr);GL::EnableVertexAttribArray(1);GL::VertexAttribPointer(1,4,0x1406U,0,sizeof(Vertex),reinterpret_cast<const void*>(4*sizeof(float)));GL::EnableVertexAttribArray(2);GL::VertexAttribPointer(2,2,0x1406U,0,sizeof(Vertex),reinterpret_cast<const void*>(8*sizeof(float)));GL::EnableVertexAttribArray(3);GL::VertexAttribPointer(3,1,0x1406U,0,sizeof(Vertex),reinterpret_cast<const void*>(10*sizeof(float)));GL::BindVertexArray(0);}
    }
    bool rendered=false;
    if(gpu.ready){
     const auto&io=ImGui::GetIO();const int w=std::max(1,int(std::round(canvasSize.x*io.DisplayFramebufferScale.x))),h=std::max(1,int(std::round(canvasSize.y*io.DisplayFramebufferScale.y)));
     int oldFbo=0,oldViewport[4]{},oldTexture=0,oldRenderbuffer=0,oldActive=0,oldDepthMask=1;
     GL::GetIntegerv(0x8CA6U,&oldFbo);GL::GetIntegerv(0x0BA2U,oldViewport);GL::GetIntegerv(0x84E0U,&oldActive);GL::ActiveTexture(0x84C0U);GL::GetIntegerv(0x8069U,&oldTexture);GL::GetIntegerv(0x8CA7U,&oldRenderbuffer);GL::GetIntegerv(0x0B72U,&oldDepthMask);
     if(gpu.path!=nsfPath_.string()){for(const auto&t:gpu.textures)GL::DeleteTextures(1,&t.second);gpu.textures.clear();gpu.path=nsfPath_.string();}
     if(!gpu.fbo){GL::GenFramebuffers(1,&gpu.fbo);GL::GenTextures(1,&gpu.color);GL::GenRenderbuffers(1,&gpu.depth);}
     if(gpu.width!=w||gpu.height!=h){gpu.width=w;gpu.height=h;GL::BindTexture(0x0DE1U,gpu.color);GL::TexParameteri(0x0DE1U,0x2801U,0x2601);GL::TexParameteri(0x0DE1U,0x2800U,0x2601);GL::TexImage2D(0x0DE1U,0,0x8058,w,h,0,0x1908U,0x1401U,nullptr);GL::BindRenderbuffer(0x8D41U,gpu.depth);GL::RenderbufferStorage(0x8D41U,0x81A6U,w,h);GL::BindFramebuffer(0x8D40U,gpu.fbo);GL::FramebufferTexture2D(0x8D40U,0x8CE0U,0x0DE1U,gpu.color,0);GL::FramebufferRenderbuffer(0x8D40U,0x8D00U,0x8D41U,gpu.depth);}
     GL::BindFramebuffer(0x8D40U,gpu.fbo);
     if(GL::CheckFramebufferStatus(0x8D40U)==0x8CD5U){
      using TextureKey=std::tuple<const std::vector<std::uint8_t>*,int,int,int>;
      using BatchKey=std::pair<TextureKey,int>;
      // CrashEdit-RE keeps model triangles in source order in one VAO.
      // Batch only adjacent triangles with identical texture/blend state so
      // texture changes never reorder overlapping polygons.
      std::vector<std::pair<BatchKey,std::vector<Vertex>>> batches;
      std::map<std::uint32_t,const std::vector<std::uint8_t>*> pageLookup;
      for(const auto&chunk:nsf_.chunks())if(chunk.type==1&&chunk.bytes.size()>=65536U){
       const std::uint32_t pageId=std::uint32_t(chunk.bytes[4])|(std::uint32_t(chunk.bytes[5])<<8U)|(std::uint32_t(chunk.bytes[6])<<16U)|(std::uint32_t(chunk.bytes[7])<<24U);
       pageLookup.emplace(pageId,&chunk.bytes);
      }
      for(const auto&tri:model->triangles){
       const bool nocull=tri.triangleSubtype==0||tri.triangleSubtype==2;
       const bool flip=((tri.triangleType==2)^(tri.triangleSubtype==3))&&!nocull;
       const int order[3]={flip?2:0,1,flip?0:2};
       const int frameVertexOffset=static_cast<int>(frame.specialVertexCount);const int baseVertices[3]={tri.a+frameVertexOffset,tri.b+frameVertexOffset,tri.c+frameVertexOffset},baseColors[3]={tri.colorA,tri.colorB,tri.colorC};
       const int vi[3]={baseVertices[order[0]],baseVertices[order[1]],baseVertices[order[2]]};
       const int ci[3]={baseColors[order[0]],baseColors[order[1]],baseColors[order[2]]};
       if(vi[0]<0||vi[1]<0||vi[2]<0||std::size_t(vi[0])>=frame.vertices.size()||std::size_t(vi[1])>=frame.vertices.size()||std::size_t(vi[2])>=frame.vertices.size())continue;
       const Crash::NsfModelTexture*tex=nullptr;
       // Resolve texture animation and descriptor indexing through the shared
       // Model resolver used by the face inspector.
       bool textureValid=true;
       const int textureId=Crash::resolveNsfModelTextureIndex(*model,tri.textureIndex,tri.animated,static_cast<std::uint32_t>(std::floor(ImGui::GetTime()*30.0)),textureValid);
       if(textureValid&&textureId>=0){
        if(static_cast<std::size_t>(textureId)>=model->textures.size())textureValid=false;
        else tex=&model->textures[static_cast<std::size_t>(textureId)];
       }
       if(!textureValid)continue;
       const std::vector<std::uint8_t>*page=nullptr;
       if(tex&&tex->page<model->texturePageEids.size()){const auto found=pageLookup.find(model->texturePageEids[tex->page]);if(found!=pageLookup.end())page=found->second;}
       const int mode=tex?std::clamp<int>(tex->colorMode,0,2):0,clutX=tex?std::clamp<int>(tex->clutX,0,15):0,clutY=tex?std::clamp<int>((tex->clutY2<<2U)|((tex->clutY1>>2U)&3U),0,127):0;
       float ux[3]{},uy[3]{};const int uvOrder=(((tri.triangleType!=2&&!flip)||(tri.triangleType==2&&tri.triangleSubtype==1))?2:0),uvOrder1=1,uvOrder2=(((tri.triangleType!=2&&!flip)||(tri.triangleType==2&&tri.triangleSubtype==1))?0:2);if(tex){const int off=(1<<(2-mode))*64*tex->segment;int x1=int(tex->u1)+off,x2=int(tex->u2)+off,x3=int(tex->u3)+off;int y1=tex->v1,y2=tex->v2,y3=tex->v3;if(x1>x2||x1>x3)++x1;if(x2>x1||x2>x3)++x2;if(x3>x2||x3>x1)++x3;if(y1>y2||y1>y3)++y1;if(y2>y1||y2>y3)++y2;if(y3>y2||y3>y1)++y3;const float u[3]={float(x1),float(x2),float(x3)},v[3]={float(y1),float(y2),float(y3)};const int uv[3]={uvOrder,uvOrder1,uvOrder2};for(int k=0;k<3;++k){ux[k]=u[uv[k]];uy[k]=v[uv[k]];}}
       // Submit complete triangles and let OpenGL clip them against the near
       // plane, as CrashEdit-RE does; one close vertex must not drop a whole face.
       const int blendMode=(!tex||!page)?3:(tex->blendMode==0?0:tex->blendMode==1?2:tex->blendMode==2?1:3);
       const TextureKey textureKey{page,mode,clutX,clutY};
       const BatchKey batchKey{textureKey,blendMode};
       if(batches.empty()||batches.back().first!=batchKey)batches.emplace_back(batchKey,std::vector<Vertex>{});
       auto&out=batches.back().second;
       for(int k=0;k<3;++k){const auto p=displayPositions[std::size_t(vi[k])];const auto cam=toCamera(p.x,p.y,p.z);constexpr float nearP=.05f,farP=200.0f;const float cz=((farP+nearP)/(farP-nearP))*cam.depth-(2.0f*farP*nearP)/(farP-nearP);ImU32 col=IM_COL32(180,180,180,255);if(ci[k]>=0&&std::size_t(ci[k])<model->colors.size()){const auto&v=model->colors[std::size_t(ci[k])];col=IM_COL32(v.r,v.g,v.b,255);}auto channel=[](ImU32 v,int shift){return float((v>>shift)&255U)/255.0f;};const int width=1024>>mode;const float clipX=2.0f*cam.x*focal/canvasSize.x,clipY=2.0f*cam.y*focal/canvasSize.y;out.push_back({clipX,clipY,cz,cam.depth,channel(col,IM_COL32_R_SHIFT),channel(col,IM_COL32_G_SHIFT),channel(col,IM_COL32_B_SHIFT),1.0f,page?ux[k]/float(width):0.0f,page?uy[k]/128.0f:0.0f,nocull?1.0f:0.0f});}
      }
      auto getTexture=[&](const TextureKey&key){const auto*page=std::get<0>(key);if(!page)return 0U;auto it=gpu.textures.find(key);if(it!=gpu.textures.end())return it->second;const int mode=std::get<1>(key),cx=std::get<2>(key),cy=std::get<3>(key),width=1024>>mode;std::vector<std::uint8_t>rgba(std::size_t(width)*128U*4U,0);auto ex=[](unsigned x){return (x*255U+15U)/31U;};for(int y=0;y<128;++y)for(int x=0;x<width;++x){const std::size_t row=std::size_t(y)*512U;std::uint16_t raw=0;if(mode<2){const unsigned idx=mode==0?(((*page)[row+std::size_t(x/2)]>>((x&1)?4:0))&15U):(*page)[row+std::size_t(x)];const std::size_t pos=std::size_t(cy)*512U+std::size_t(cx*16+int(idx))*2U;if(pos+1U>=page->size())continue;raw=std::uint16_t((*page)[pos])|(std::uint16_t((*page)[pos+1U])<<8U);}else{const std::size_t pos=row+std::size_t(x)*2U;if(pos+1U>=page->size())continue;raw=std::uint16_t((*page)[pos])|(std::uint16_t((*page)[pos+1U])<<8U);}const std::size_t o=(std::size_t(y)*std::size_t(width)+std::size_t(x))*4U;rgba[o]=std::uint8_t(ex(raw&31U));rgba[o+1U]=std::uint8_t(ex((raw>>5U)&31U));rgba[o+2U]=std::uint8_t(ex((raw>>10U)&31U));rgba[o+3U]=std::uint8_t((raw&0x7fffU)==0&&!(raw&0x8000U)?0U:((raw&0x8000U)?128U:255U));}unsigned int id=0;GL::GenTextures(1,&id);GL::BindTexture(0x0DE1U,id);GL::TexParameteri(0x0DE1U,0x2801U,0x2600);GL::TexParameteri(0x0DE1U,0x2800U,0x2600);GL::TexImage2D(0x0DE1U,0,0x8058,width,128,0,0x1908U,0x1401U,rgba.data());gpu.textures.emplace(key,id);return id;};
      GL::Viewport(0,0,w,h);GL::Enable(0x0B71U);GL::DepthFunc(0x0201U);GL::DepthMask(1);GL::Enable(0x0BE2U);GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);GL::ClearColor(0,0,0,0);GL::Clear(0x00004000U|0x00000100U);GL::UseProgram(gpu.program);GL::BindVertexArray(gpu.vao);GL::BindBuffer(0x8892U,gpu.vbo);GL::Uniform1i(GL::GetUniformLocation(gpu.program,"uTexture"),0);const int has=GL::GetUniformLocation(gpu.program,"uHasTexture"),blendMask=GL::GetUniformLocation(gpu.program,"uBlendMask"),blendMode=GL::GetUniformLocation(gpu.program,"uBlendMode"),cullMode=GL::GetUniformLocation(gpu.program,"uCullMode");GL::Uniform1i(cullMode,1);
      auto drawPass=[&](int mask){GL::Uniform1i(blendMask,mask);for(const auto&batch:batches){const auto&textureKey=batch.first.first;const int mode=batch.first.second;if(mask!=3&&mode!=mask)continue;const auto*page=std::get<0>(textureKey);GL::BindTexture(0x0DE1U,page&&!animationTexturesDisabled_?getTexture(textureKey):0);GL::Uniform1i(has,page&&!animationTexturesDisabled_?1:0);GL::Uniform1i(blendMode,mode);const auto&v=batch.second;GL::BufferData(0x8892U,GL::SizePtr(v.size()*sizeof(Vertex)),v.data(),0x88E8U);if(!v.empty())GL::DrawArrays(0x0004U,0,int(v.size()));}};
      // Render the ground as real depth-buffer geometry. Models below the
      // selected Y plane are occluded; models above it remain visible.
      auto makePlaneVertex=[&](const CameraPoint&cam,ImU32 color,Vertex&out){
       // Supply homogeneous clip coordinates directly and let OpenGL clip
       // grid segments against the near plane, as CrashEdit-RE's line VAO does.
       constexpr float nearP=.05f,farP=200.0f;
       const float cz=((farP+nearP)/(farP-nearP))*cam.depth-(2.0f*farP*nearP)/(farP-nearP);
       auto channel=[](ImU32 v,int shift){return float((v>>shift)&255U)/255.0f;};
       out={2.0f*cam.x*focal/canvasSize.x,2.0f*cam.y*focal/canvasSize.y,cz,cam.depth,channel(color,IM_COL32_R_SHIFT),channel(color,IM_COL32_G_SHIFT),channel(color,IM_COL32_B_SHIFT),channel(color,IM_COL32_A_SHIFT),0.0f,0.0f,1.0f};
       return true;
      };
      // The ground plane is a reference grid only; no solid face is drawn.
      std::vector<Vertex> planeGrid;
      auto appendPlaneLine=[&](float x1,float z1,float x2,float z2,ImU32 color){
       const CameraPoint a=toCamera(x1,groundY,z1),b=toCamera(x2,groundY,z2);
       Vertex va{},vb{};makePlaneVertex(a,color,va);makePlaneVertex(b,color,vb);
       planeGrid.push_back(va);planeGrid.push_back(vb);
      };
      for(int i=-gridLines;i<=gridLines;++i){
       const float offset=static_cast<float>(i)*gridStep;
       const ImU32 color=i==0?IM_COL32(105,112,124,210):IM_COL32(58,65,76,175);
       appendPlaneLine(planeX+offset,planeZ-planeExtent,planeX+offset,planeZ+planeExtent,color);
       appendPlaneLine(planeX-planeExtent,planeZ+offset,planeX+planeExtent,planeZ+offset,color);
      }
      drawPass(3);
      GL::DepthMask(0);GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);drawPass(0);
      // PS1 blend mode 1 is additive; mode 2 is subtractive. Keep the
      // equations aligned with the original CrashEdit blend-mode mapping.
      GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(1U,1U,0U,1U);drawPass(2);
      GL::BlendEquation(0x800BU);GL::BlendFuncSeparate(1U,1U,0U,1U);drawPass(1);
      if(animationFaceEditing_&&model&&model->polygonsDecoded){
       std::vector<Vertex> faceEdges;faceEdges.reserve(model->triangles.size()*6U);
       auto edgeChannel=[](ImU32 value,int shift){return float((value>>shift)&255U)/255.0f;};
       for(std::size_t ti=0;ti<model->triangles.size();++ti){
        const auto&tri=model->triangles[ti];const int offset=static_cast<int>(frame.specialVertexCount);const int ids[3]={tri.a+offset,tri.b+offset,tri.c+offset};
        const ImU32 color=static_cast<int>(ti)==animationSelectedFace_?IM_COL32(255,185,55,255):(static_cast<int>(ti)==animationHoveredFace_?IM_COL32(255,75,75,255):IM_COL32(90,175,245,225));
        for(int edge=0;edge<3;++edge){
         const int ia=ids[edge],ib=ids[(edge+1)%3];
         if(ia<0||ib<0||static_cast<std::size_t>(ia)>=displayPositions.size()||static_cast<std::size_t>(ib)>=displayPositions.size())continue;
         const auto&pa=displayPositions[static_cast<std::size_t>(ia)];const auto&pb=displayPositions[static_cast<std::size_t>(ib)];
         const CameraPoint ca=toCamera(pa.x,pa.y,pa.z),cb=toCamera(pb.x,pb.y,pb.z);
         if(ca.depth<=0.05f||cb.depth<=0.05f)continue;
         auto append=[&](const CameraPoint&cam){
          constexpr float nearP=.05f,farP=200.0f;
          const float cz=((farP+nearP)/(farP-nearP))*cam.depth-(2.0f*farP*nearP)/(farP-nearP)-0.000015f;
          faceEdges.push_back({2.0f*cam.x*focal/canvasSize.x,2.0f*cam.y*focal/canvasSize.y,cz,cam.depth,edgeChannel(color,IM_COL32_R_SHIFT),edgeChannel(color,IM_COL32_G_SHIFT),edgeChannel(color,IM_COL32_B_SHIFT),edgeChannel(color,IM_COL32_A_SHIFT),0.0f,0.0f,1.0f});
         };
         append(ca);append(cb);
        }
       }
       if(!faceEdges.empty()){
        GL::Uniform1i(has,0);GL::Uniform1i(blendMask,3);GL::Uniform1i(blendMode,3);GL::Uniform1i(cullMode,0);
        GL::DepthFunc(0x0203U);GL::DepthMask(0);GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);
        GL::LineWidth(1.35f);GL::BufferData(0x8892U,GL::SizePtr(faceEdges.size()*sizeof(Vertex)),faceEdges.data(),0x88E8U);
        GL::DrawArrays(0x0001U,0,int(faceEdges.size()));GL::LineWidth(1.0f);GL::DepthFunc(0x0201U);GL::DepthMask(1);
       }
      }

      if(animationFrameBoundsVisible_){
        // CrashEdit-Re's Frame.MakeVertices expands Crash 3 coordinates by 8
        // after decoding. The editor stores those expanded values in frame.vertices,
        // so the guide must use the same coordinate scale as the active pose.
        const int coordinateScale=animation.isCrash3?8:1;
        const float maximumCoordinate=255.0f*static_cast<float>(coordinateScale);
        const bool insideGameRange=std::all_of(frame.vertices.begin(),frame.vertices.end(),[&](const Crash::NsfAnimationVertex&v){
         return v.x>=0&&v.y>=0&&v.z>=0&&v.x<=static_cast<int>(maximumCoordinate)&&v.y<=static_cast<int>(maximumCoordinate)&&v.z<=static_cast<int>(maximumCoordinate);
        });
        const ImU32 boundsColor=insideGameRange?IM_COL32(80,220,125,235):IM_COL32(245,75,75,245);
        const float rawCorners[8][3]={{0,0,0},{maximumCoordinate,0,0},{0,maximumCoordinate,0},{maximumCoordinate,maximumCoordinate,0},{0,0,maximumCoordinate},{maximumCoordinate,0,maximumCoordinate},{0,maximumCoordinate,maximumCoordinate},{maximumCoordinate,maximumCoordinate,maximumCoordinate}};
        const int boundsEdges[12][2]={{0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7}};
        ImVec2 projectedBounds[8];
        for(int i=0;i<8;++i){
         // Match CrashEdit-Re's viewer transform: swap Y/Z, add frame offsets,
         // then apply the linked model's per-axis scale.
         const float x=(rawCorners[i][0]+static_cast<float>(frame.xOffset)/4.0f)*modelScaleX;
         const float y=(rawCorners[i][2]+static_cast<float>(frame.yOffset)/4.0f)*modelScaleY;
         const float z=(rawCorners[i][1]+static_cast<float>(frame.zOffset)/4.0f)*modelScaleZ;
         projectedBounds[i]=project(x,y,z);
        }
        for(const auto&edge:boundsEdges){
         const ImVec2 a=projectedBounds[edge[0]],b=projectedBounds[edge[1]];
         if(a.x>-99999.0f&&b.x>-99999.0f)dl->AddLine(a,b,boundsColor,1.75f);
        }
        // Boundary status is displayed in the viewer header, not over the scene.
       }
       if(animationCollisionViewer_&&!frame.collisions.empty()){
       constexpr float collisionScale=102400.0f;
       const int boxFaces[6][4]={{0,1,3,2},{4,6,7,5},{0,4,5,1},{2,3,7,6},{0,2,6,4},{1,5,7,3}};
       const int boxEdges[12][2]={{0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7}};
       std::vector<Vertex> collisionFaces,collisionLines;
       auto appendCollisionVertex=[&](std::vector<Vertex>&out,const CameraPoint&cam,ImU32 color){
        if(cam.depth<=0.05f)return false;
        const float nx=(cam.x*focal/cam.depth)/canvasSize.x*2.0f;
        const float ny=(cam.y*focal/cam.depth)/canvasSize.y*2.0f;
        constexpr float nearP=.05f,farP=200.0f;
        const float cz=((farP+nearP)/(farP-nearP))*cam.depth-(2.0f*farP*nearP)/(farP-nearP);
        // Pull collision geometry a tiny amount toward the camera in depth
        // space so coincident collision/model surfaces do not z-fight.
        const float collisionDepthBias=0.00001f;
        auto channel=[](ImU32 v,int shift){return float((v>>shift)&255U)/255.0f;};
        out.push_back({nx*cam.depth,ny*cam.depth,cz-collisionDepthBias,cam.depth,channel(color,IM_COL32_R_SHIFT),channel(color,IM_COL32_G_SHIFT),channel(color,IM_COL32_B_SHIFT),channel(color,IM_COL32_A_SHIFT),0.0f,0.0f,1.0f});
        return true;
       };
       for(const auto&collision:frame.collisions){
        const float x1=(float(collision.values[4])+float(collision.values[1]))/collisionScale;
        const float y1=(float(collision.values[5])+float(collision.values[2]))/collisionScale;
        const float z1=(float(collision.values[6])+float(collision.values[3]))/collisionScale;
        const float x2=(float(collision.values[7])+float(collision.values[1]))/collisionScale;
        const float y2=(float(collision.values[8])+float(collision.values[2]))/collisionScale;
        const float z2=(float(collision.values[9])+float(collision.values[3]))/collisionScale;
        const CameraPoint corners[8]={
         toCamera(x1,y1,z1),toCamera(x2,y1,z1),toCamera(x1,y2,z1),toCamera(x2,y2,z1),
         toCamera(x1,y1,z2),toCamera(x2,y1,z2),toCamera(x1,y2,z2),toCamera(x2,y2,z2)
        };
        for(const auto&face:boxFaces){
         const ImU32 fill=IM_COL32(0,255,0,42);
         bool visible=true;
         for(int i=0;i<4;++i)if(corners[face[i]].depth<=0.05f)visible=false;
         if(!visible)continue;
         for(int tri=0;tri<2;++tri){
          const int order[3]={0,tri==0?1:2,tri==0?2:3};
          for(int k:order)appendCollisionVertex(collisionFaces,corners[face[k]],fill);
         }
        }
        for(const auto&edge:boxEdges){
         const auto&a=corners[edge[0]],&b=corners[edge[1]];
         if(a.depth<=0.05f||b.depth<=0.05f)continue;
         appendCollisionVertex(collisionLines,a,IM_COL32(0,255,0,255));
         appendCollisionVertex(collisionLines,b,IM_COL32(0,255,0,255));
        }
       }
       GL::Uniform1i(has,0);GL::Uniform1i(blendMask,3);GL::Uniform1i(blendMode,3);
       GL::DepthFunc(0x0203U);GL::DepthMask(0);GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);
       if(!collisionFaces.empty()){GL::BufferData(0x8892U,GL::SizePtr(collisionFaces.size()*sizeof(Vertex)),collisionFaces.data(),0x88E8U);GL::DrawArrays(0x0004U,0,int(collisionFaces.size()));}
       if(!collisionLines.empty()){
        GL::LineWidth(2.5f);
        GL::BufferData(0x8892U,GL::SizePtr(collisionLines.size()*sizeof(Vertex)),collisionLines.data(),0x88E8U);
        GL::DrawArrays(0x0001U,0,int(collisionLines.size()));
        GL::LineWidth(1.0f);
       }
       GL::DepthFunc(0x0201U);GL::DepthMask(1);
      }
      if(animationShowVertices_&&frame.verticesDecoded&&!displayPositions.empty()){
       std::vector<Vertex> vertexPoints;vertexPoints.reserve(displayPositions.size());
       auto channel=[](ImU32 v,int shift){return float((v>>shift)&255U)/255.0f;};
       for(std::size_t vi=0;vi<displayPositions.size();++vi){
        const auto&position=displayPositions[vi];
        const CameraPoint cam=toCamera(position.x,position.y,position.z);if(cam.depth<=0.05f)continue;
        constexpr float nearP=.05f,farP=200.0f;
        const float cz=((farP+nearP)/(farP-nearP))*cam.depth-(2.0f*farP*nearP)/(farP-nearP);
        const ImU32 color=static_cast<int>(vi)==hoveredVertex?IM_COL32(255,65,65,255):(isAnimationVertexSelected(static_cast<int>(vi))?IM_COL32(40,225,105,255):IM_COL32(255,190,64,255));
        vertexPoints.push_back({2.0f*cam.x*focal/canvasSize.x,2.0f*cam.y*focal/canvasSize.y,cz,cam.depth,channel(color,IM_COL32_R_SHIFT),channel(color,IM_COL32_G_SHIFT),channel(color,IM_COL32_B_SHIFT),1.0f,0.0f,0.0f,1.0f});
       }
       GL::Uniform1i(has,0);GL::Uniform1i(blendMask,3);GL::Uniform1i(blendMode,3);GL::Uniform1i(cullMode,0);
       // The preceding model pass may leave subtractive PS1 blending active.
       // Set the overlay blend state explicitly, independent of Collision Viewer.
       GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);
       const int pointMode=GL::GetUniformLocation(gpu.program,"uPointMode");GL::Uniform1i(pointMode,1);
       GL::DepthFunc(0x0203U);GL::DepthMask(0);GL::PointSize(14.0f);
       if(!vertexPoints.empty()){GL::BufferData(0x8892U,GL::SizePtr(vertexPoints.size()*sizeof(Vertex)),vertexPoints.data(),0x88E8U);GL::DrawArrays(0x0000U,0,int(vertexPoints.size()));}
       GL::PointSize(1.0f);GL::Uniform1i(pointMode,0);GL::DepthFunc(0x0201U);GL::DepthMask(1);
      }
      // CrashEdit-RE draws its world-origin grid after the model passes.
      // Keep depth testing enabled so models occlude the grid, but never let
      // the grid write depth before the animation has been rendered.
      GL::Uniform1i(has,0);GL::Uniform1i(blendMask,3);GL::Uniform1i(blendMode,3);
      GL::DepthFunc(0x0201U);GL::DepthMask(1);
      GL::BlendEquation(0x8006U);GL::BlendFuncSeparate(0x0302U,0x0303U,1U,0x0303U);
      if(!planeGrid.empty()){GL::BufferData(0x8892U,GL::SizePtr(planeGrid.size()*sizeof(Vertex)),planeGrid.data(),0x88E8U);GL::DrawArrays(0x0001U,0,int(planeGrid.size()));}
      GL::BindTexture(0x0DE1U,0);GL::BindVertexArray(0);GL::UseProgram(0);GL::Disable(0x0B71U);rendered=true;
     }
     GL::DepthMask(static_cast<unsigned char>(oldDepthMask!=0));GL::BindFramebuffer(0x8D40U,unsigned(oldFbo));GL::Viewport(oldViewport[0],oldViewport[1],oldViewport[2],oldViewport[3]);GL::ActiveTexture(0x84C0U);GL::BindTexture(0x0DE1U,unsigned(oldTexture));GL::ActiveTexture(unsigned(oldActive));GL::BindRenderbuffer(0x8D41U,unsigned(oldRenderbuffer));
     if(rendered){dl->AddCallback(usePremultipliedAnimationImageBlend,nullptr);dl->AddImage((ImTextureID)(std::intptr_t)gpu.color,canvasMin,canvasMax,ImVec2(0,1),ImVec2(1,0));dl->AddCallback(ImDrawCallback_ResetRenderState,nullptr);}
    }
    if(!rendered)dl->AddText(ImVec2(canvasMin.x+16.0f,canvasMin.y+18.0f),IM_COL32(255,170,100,255),"Hardware renderer unavailable; choose Wireframe in viewport settings.");
   }
  }else{
   const char*message=!model?"No linked Model was found.":!model->polygonError.empty()?model->polygonError.c_str():"No triangles to display.";
   dl->AddText(ImVec2(canvasMin.x+16.0f,canvasMin.y+18.0f),IM_COL32(190,198,210,255),message);
  }
 // Draw each collision as a selectable rectangular volume. Selection is per face,
 // not per corner: a face is one stored min/max boundary shared by four corners.
 if(animationCollisionViewer_&&animationWireframe_&&!frame.collisions.empty()){
  const int boxEdges[12][2]={{0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7}};
  for(std::size_t ci=0;ci<frame.collisions.size();++ci){
   CameraPoint corners[8];for(int corner=0;corner<8;++corner){const auto p=collisionPointPosition(static_cast<int>(ci),corner);corners[corner]=toCamera(p.x,p.y,p.z);}
   for(int face=0;face<6;++face){
    ImVec2 polygon[4];bool visible=true;
    for(int k=0;k<4;++k){const auto&cam=corners[collisionFaceCorners[face][k]];if(cam.depth<=0.1f){visible=false;break;}polygon[k]=projectCamera(cam);}
    if(!visible)continue;
    const bool selected=collisionFaceSelected(static_cast<int>(ci),face),hot=hoveredCollisionIndex==static_cast<int>(ci)&&hoveredCollisionFace==face;
    dl->AddConvexPolyFilled(polygon,4,selected?IM_COL32(35,220,105,105):hot?IM_COL32(255,65,65,90):IM_COL32(0,255,0,32));
    if(selected||hot){const ImU32 outline=selected?IM_COL32(245,255,245,255):IM_COL32(255,100,100,255);for(int k=0;k<4;++k)dl->AddLine(polygon[k],polygon[(k+1)%4],outline,3.0f);}
   }
   for(const auto&edge:boxEdges){const auto&a=corners[edge[0]],&b=corners[edge[1]];if(a.depth>0.1f&&b.depth>0.1f)dl->AddLine(projectCamera(a),projectCamera(b),IM_COL32(0,255,0,255),3.0f);}
  }
 }
 // Textured rendering draws collision geometry inside the GPU framebuffer. Overlay
 // only the active face here so the same selection feedback is available in both modes.
 if(animationCollisionViewer_&&!animationWireframe_&&!frame.collisions.empty()){
  ImDrawList*collisionOverlay=ImGui::GetForegroundDrawList();collisionOverlay->PushClipRect(canvasMin,canvasMax,true);
  for(const auto&q:selectedCollisionFaces){
   if(q.first<0||static_cast<std::size_t>(q.first)>=frame.collisions.size()||q.second<0||q.second>=6)continue;
   ImVec2 polygon[4];bool visible=true;
   for(int k=0;k<4;++k){const auto p=collisionPointPosition(q.first,collisionFaceCorners[q.second][k]);const auto cam=toCamera(p.x,p.y,p.z);if(cam.depth<=0.1f){visible=false;break;}polygon[k]=projectCamera(cam);}
   if(visible){collisionOverlay->AddConvexPolyFilled(polygon,4,IM_COL32(35,220,105,95));for(int k=0;k<4;++k)collisionOverlay->AddLine(polygon[k],polygon[(k+1)%4],IM_COL32(245,255,245,255),3.0f);}
  }
  if(hoveredCollisionIndex>=0&&hoveredCollisionFace>=0&&!collisionFaceSelected(hoveredCollisionIndex,hoveredCollisionFace)){
   ImVec2 polygon[4];bool visible=true;
   for(int k=0;k<4;++k){const auto p=collisionPointPosition(hoveredCollisionIndex,collisionFaceCorners[hoveredCollisionFace][k]);const auto cam=toCamera(p.x,p.y,p.z);if(cam.depth<=0.1f){visible=false;break;}polygon[k]=projectCamera(cam);}
   if(visible){collisionOverlay->AddConvexPolyFilled(polygon,4,IM_COL32(255,65,65,75));for(int k=0;k<4;++k)collisionOverlay->AddLine(polygon[k],polygon[(k+1)%4],IM_COL32(255,100,100,255),2.5f);}
  }
  collisionOverlay->PopClipRect();
 }
 if(animationCollisionViewer_&&!selectedCollisionFaces.empty()&&vertexToolMode!=VertexToolMode::FreeMove){
  const auto pivot=collisionPivot();const auto center=project(pivot.x,pivot.y,pivot.z);
  if(center.x>-99999.0f){
   auto*d=ImGui::GetForegroundDrawList();d->PushClipRect(canvasMin,canvasMax,true);
   const float len=std::clamp(animationGridRadius_*0.18f,0.5f,5.0f);
   if(vertexToolMode==VertexToolMode::AxisMove){
    const ImU32 colors[3]={IM_COL32(245,75,75,255),IM_COL32(80,220,120,255),IM_COL32(90,160,255,255)};const char*names[3]={"X","Y","Z"};
    bool allowed[3]={false,false,false};for(const auto&face:selectedCollisionFaces)allowed[collisionFaceAxis(face.second)]=true;
    for(int axis=0;axis<3;++axis)if(allowed[axis]){const auto v=axisWorldVector(axis);const auto end=project(pivot.x+v.x*len,pivot.y+v.y*len,pivot.z+v.z*len);d->AddLine(center,end,colors[axis],3.0f);d->AddCircleFilled(end,5.0f,colors[axis],12);d->AddText(ImVec2(end.x+5.0f,end.y-7.0f),colors[axis],names[axis]);}
   }else if(collisionScaleReady()){d->AddCircle(center,20.0f,IM_COL32(235,190,70,230),32,2.5f);d->AddCircleFilled(ImVec2(center.x+14.0f,center.y-14.0f),5.0f,IM_COL32(255,205,80,255),12);}
   d->PopClipRect();
  }
 }
 // Transform handles are a true viewport overlay: draw them after the model,
 // collision geometry, and depth-tested GPU image so they remain unobscured.
 if((animationShowVertices_||boneRigWindowOpen_)&&!animationSelectedVertices_.empty()&&vertexToolMode!=VertexToolMode::FreeMove&&
    (vertexToolMode!=VertexToolMode::Scale||animationSelectedVertices_.size()>=2U)){
  const auto pivot=selectedVertexPivot();const ImVec2 center=project(pivot.x,pivot.y,pivot.z);
  if(center.x>-99999.0f){
   ImDrawList* gizmoOverlay=ImGui::GetForegroundDrawList();
   gizmoOverlay->PushClipRect(canvasMin,canvasMax,true);
   const float axisLength=std::clamp(animationGridRadius_*0.28f,0.8f,8.0f);
   if(vertexToolMode==VertexToolMode::AxisMove){
    const ImU32 colors[3]={IM_COL32(245,75,75,255),IM_COL32(80,220,120,255),IM_COL32(90,160,255,255)};
    const char*axisNames[3]={"X","Y","Z"};
    for(int axis=0;axis<3;++axis){const auto direction=axisWorldVector(axis);const ImVec2 end=project(pivot.x+direction.x*axisLength,pivot.y+direction.y*axisLength,pivot.z+direction.z*axisLength);gizmoOverlay->AddLine(center,end,colors[axis],5.5f);gizmoOverlay->AddCircleFilled(end,12.0f,colors[axis],20);gizmoOverlay->AddCircle(end,15.0f,IM_COL32(15,18,24,255),20,2.0f);gizmoOverlay->AddText(ImVec2(end.x+7.0f,end.y-8.0f),colors[axis],axisNames[axis]);}
    gizmoOverlay->AddCircleFilled(center,4.0f,IM_COL32(240,240,240,255),12);
   }else{
    gizmoOverlay->AddCircle(center,20.0f,IM_COL32(235,190,70,230),32,2.5f);
    gizmoOverlay->AddCircleFilled(ImVec2(center.x+14.0f,center.y-14.0f),5.0f,IM_COL32(255,205,80,255),12);
   }
   gizmoOverlay->PopClipRect();
  }
 }

 if(boneRigWindowOpen_){
 ImDrawList*boneOverlay=ImGui::GetWindowDrawList();
 boneOverlay->PushClipRect(canvasMin,canvasMax,true);
 if(selectedBoneValid()){
   const AnimationPoint pivot=bonePivotWorld();const float radius=std::clamp(animationGridRadius_*0.28f,0.25f,2.0f);
   const ImU32 colors[3]={IM_COL32(245,75,75,235),IM_COL32(80,220,120,235),IM_COL32(90,160,255,235)};
   for(int axis=0;axis<3;++axis){
    ImVec2 previous=project(boneRingPoint(pivot,axis,0.0f,radius).x,boneRingPoint(pivot,axis,0.0f,radius).y,boneRingPoint(pivot,axis,0.0f,radius).z);
    for(int segment=1;segment<=64;++segment){const float angle=6.28318530718f*static_cast<float>(segment)/64.0f;const auto point=boneRingPoint(pivot,axis,angle,radius);const ImVec2 current=project(point.x,point.y,point.z);boneOverlay->AddLine(previous,current,colors[axis],4.0f);previous=current;}
   }
   const ImVec2 center=project(pivot.x,pivot.y,pivot.z);
   boneOverlay->AddCircleFilled(center,5.0f,IM_COL32(245,245,245,255),16);
   boneOverlay->AddCircle(center,7.0f,IM_COL32(20,24,30,255),16,1.5f);
   if(boneRigRotateMode_)boneOverlay->AddText(ImVec2(center.x+10.0f,center.y-20.0f),IM_COL32(245,245,245,255),"Rotate");
  }
  auto boneJointWorld=[&](std::size_t boneIndex){
   if(boneIndex>=boneRigBones_.size())return AnimationPoint{0.0f,0.0f,0.0f};
   const auto&joint=boneRigBones_[boneIndex];
   return AnimationPoint((joint.pivotX+static_cast<float>(frame.xOffset)/4.0f)*modelScaleX,(joint.pivotZ+static_cast<float>(frame.yOffset)/4.0f)*modelScaleY,(joint.pivotY+static_cast<float>(frame.zOffset)/4.0f)*modelScaleZ);
  };
  // Draw each named shared joint once at its exact connected endpoint.
  for(const auto&joint:boneRigJoints_){
   if(joint.boneA<0||joint.boneB<0||joint.endpointA<0||joint.endpointA>1||joint.endpointB<0||joint.endpointB>1)continue;
   const auto a=static_cast<std::size_t>(joint.boneA),b=static_cast<std::size_t>(joint.boneB);
   if(a>=fittedBoneEnds.size()||b>=fittedBoneEnds.size()||!fittedBoneEndsValid[a]||!fittedBoneEndsValid[b])continue;
   const auto&p=fittedBoneEnds[a][static_cast<std::size_t>(joint.endpointA)];const ImVec2 q=project(p.x,p.y,p.z);
   boneOverlay->AddCircleFilled(q,6.0f,IM_COL32(245,205,105,245),20);boneOverlay->AddCircle(q,8.0f,IM_COL32(18,22,28,250),20,1.5f);
  }
  // Do not draw pivot-to-pivot hierarchy lines: they create a stray line
  // outside the fitted bone bodies. Connections are shown by snapped fitted endpoints.
  // Fit a bone-like indicator to the assigned vertex region. The principal
  // covariance axis supplies its direction; projected bounds supply length
  // and width. This is a display fit, independent of the pivot gizmo.
  for(std::size_t bi=0;bi<boneRigBones_.size();++bi){
   const auto&bone=boneRigBones_[bi];
   std::vector<AnimationPoint> points;points.reserve(bone.vertices.size());
   AnimationPoint center{0.0f,0.0f,0.0f};
   for(const int vi:bone.vertices)if(vi>=0&&static_cast<std::size_t>(vi)<displayPositions.size()){
    const auto&p=displayPositions[static_cast<std::size_t>(vi)];points.push_back(p);
    center.x+=p.x;center.y+=p.y;center.z+=p.z;
   }
   if(points.empty())continue;
   const float inv=1.0f/static_cast<float>(points.size());
   center.x*=inv;center.y*=inv;center.z*=inv;
   float covariance[3][3]{};
   for(const auto&p:points){
    const float d[3]{p.x-center.x,p.y-center.y,p.z-center.z};
    for(int r=0;r<3;++r)for(int c=0;c<3;++c)covariance[r][c]+=d[r]*d[c];
   }
   int seedAxis=0;if(covariance[1][1]>covariance[seedAxis][seedAxis])seedAxis=1;
   if(covariance[2][2]>covariance[seedAxis][seedAxis])seedAxis=2;
   float axis[3]{0.0f,0.0f,0.0f};axis[seedAxis]=1.0f;
   for(int iteration=0;iteration<32;++iteration){
    float next[3]{};
    for(int r=0;r<3;++r)for(int c=0;c<3;++c)next[r]+=covariance[r][c]*axis[c];
    const float norm=std::sqrt(next[0]*next[0]+next[1]*next[1]+next[2]*next[2]);
    if(norm<1.0e-6f)break;
    for(int k=0;k<3;++k)axis[k]=next[k]/norm;
   }
   float minAlong=std::numeric_limits<float>::max(),maxAlong=-std::numeric_limits<float>::max();
   float maxRadial=0.0f;
   for(const auto&p:points){
    const float d[3]{p.x-center.x,p.y-center.y,p.z-center.z};
    const float along=d[0]*axis[0]+d[1]*axis[1]+d[2]*axis[2];
    minAlong=std::min(minAlong,along);maxAlong=std::max(maxAlong,along);
    const float rx=d[0]-along*axis[0],ry=d[1]-along*axis[1],rz=d[2]-along*axis[2];
    maxRadial=std::max(maxRadial,std::sqrt(rx*rx+ry*ry+rz*rz));
   }
   const float span=maxAlong-minAlong;
   if(span<1.0e-4f)continue;
   AnimationPoint head{center.x+axis[0]*minAlong,center.y+axis[1]*minAlong,center.z+axis[2]*minAlong};
   AnimationPoint tail{center.x+axis[0]*maxAlong,center.y+axis[1]*maxAlong,center.z+axis[2]*maxAlong};
   if(bi<fittedBoneEnds.size()&&fittedBoneEndsValid[bi]){head=fittedBoneEnds[bi][0];tail=fittedBoneEnds[bi][1];}
   const ImVec2 a=project(head.x,head.y,head.z),b=project(tail.x,tail.y,tail.z);
   const float dx=b.x-a.x,dy=b.y-a.y,screenLength=std::hypot(dx,dy);
   if(screenLength<2.0f)continue;
   const float nx=-dy/screenLength,ny=dx/screenLength;
   float projectedRadius=0.0f;
   for(const auto&p:points){const ImVec2 q=project(p.x,p.y,p.z);projectedRadius=std::max(projectedRadius,std::abs((q.x-a.x)*nx+(q.y-a.y)*ny));}
   // Build the indicator as a real 3D tapered mesh around the fitted
   // endpoint axis, then project each vertex. Unlike a screen-space ribbon,
   // this cross-section rotates with the camera and remains volumetric.
   const bool selected=std::find(boneRigSelectedBones_.begin(),boneRigSelectedBones_.end(),static_cast<int>(bi))!=boneRigSelectedBones_.end();
   const ImU32 fill=selected?IM_COL32(255,190,75,245):IM_COL32(75,175,225,230);
   const ImU32 outline=IM_COL32(18,22,28,250);
   const ImU32 sideA=selected?IM_COL32(190,112,38,235):IM_COL32(35,105,160,235);
   const ImU32 sideB=selected?IM_COL32(255,218,145,235):IM_COL32(135,215,250,235);
   float axis3[3]{tail.x-head.x,tail.y-head.y,tail.z-head.z};
   const float axisLength=std::sqrt(axis3[0]*axis3[0]+axis3[1]*axis3[1]+axis3[2]*axis3[2]);
   if(axisLength<1.0e-5f)continue;
   for(int k=0;k<3;++k)axis3[k]/=axisLength;
   auto cross3=[](const float u[3],const float v[3],float out[3]){
    out[0]=u[1]*v[2]-u[2]*v[1];out[1]=u[2]*v[0]-u[0]*v[2];out[2]=u[0]*v[1]-u[1]*v[0];
   };
   auto normalize3=[](float v[3]){
    const float n=std::sqrt(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);
    if(n>1.0e-6f)for(int k=0;k<3;++k)v[k]/=n;
    return n;
   };
   // Pick a reference not parallel to the bone axis, then derive an
   // orthonormal cross-section frame in model space.
   float reference[3]{0.0f,1.0f,0.0f};
   if(std::abs(axis3[1])>0.92f){reference[0]=1.0f;reference[1]=0.0f;reference[2]=0.0f;}
   float side1[3]{},side2[3]{};cross3(axis3,reference,side1);normalize3(side1);cross3(axis3,side1,side2);normalize3(side2);
   const float radius=std::clamp(maxRadial*0.48f,0.018f,0.14f);
   constexpr int ringCount=3,ringSides=4;
   const float ringT[ringCount]{0.30f,0.50f,0.70f};
   const float ringScale[ringCount]{0.62f,1.0f,0.62f};
   AnimationPoint ring[ringCount][ringSides]{
    {AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0)},
    {AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0)},
    {AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0),AnimationPoint(0,0,0)}
   };
   ImVec2 projected[ringCount][ringSides];
   for(int ri=0;ri<ringCount;++ri)for(int si=0;si<ringSides;++si){
    const float angle=static_cast<float>(si)*1.57079632679f+0.78539816339f;
    const float u=std::cos(angle)*radius*ringScale[ri],v=std::sin(angle)*radius*ringScale[ri];
    ring[ri][si]=AnimationPoint(head.x+axis3[0]*axisLength*ringT[ri]+side1[0]*u+side2[0]*v,
                                head.y+axis3[1]*axisLength*ringT[ri]+side1[1]*u+side2[1]*v,
                                head.z+axis3[2]*axisLength*ringT[ri]+side1[2]*u+side2[2]*v);
    projected[ri][si]=project(ring[ri][si].x,ring[ri][si].y,ring[ri][si].z);
   }
   const ImVec2 tipA=project(head.x,head.y,head.z),tipB=project(tail.x,tail.y,tail.z);
   auto tri=[&](const ImVec2&p0,const ImVec2&p1,const ImVec2&p2,ImU32 color){boneOverlay->AddTriangleFilled(p0,p1,p2,color);};
   // Pointed end caps and the three 3D cross-section rings.
   for(int si=0;si<ringSides;++si){
    const int sj=(si+1)%ringSides;
    tri(tipA,projected[0][si],projected[0][sj],sideB);
    for(int ri=0;ri<ringCount-1;++ri){
     tri(projected[ri][si],projected[ri+1][si],projected[ri+1][sj],(si&1)?sideA:fill);
     tri(projected[ri][si],projected[ri+1][sj],projected[ri][sj],(si&1)?fill:sideB);
    }
    tri(projected[ringCount-1][si],tipB,projected[ringCount-1][sj],sideA);
   }
   // Wire the actual projected mesh, including depth-dependent edges.
   for(int ri=0;ri<ringCount;++ri)for(int si=0;si<ringSides;++si){
    const int sj=(si+1)%ringSides;
    boneOverlay->AddLine(projected[ri][si],projected[ri][sj],outline,selected?2.4f:1.7f);
    if(ri<ringCount-1)boneOverlay->AddLine(projected[ri][si],projected[ri+1][si],outline,selected?2.4f:1.7f);
   }
   for(int si=0;si<ringSides;++si){
    boneOverlay->AddLine(tipA,projected[0][si],outline,1.5f);
    boneOverlay->AddLine(projected[ringCount-1][si],tipB,outline,1.5f);
   }
   boneOverlay->AddLine(tipA,tipB,IM_COL32(255,245,220,190),1.5f);
   const bool headSelected=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),std::pair<int,int>{static_cast<int>(bi),0})!=boneRigSelectedEndpoints_.end();
   const bool tailSelected=std::find(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),std::pair<int,int>{static_cast<int>(bi),1})!=boneRigSelectedEndpoints_.end();
   boneOverlay->AddCircleFilled(a,headSelected?7.0f:5.0f,headSelected?IM_COL32(255,205,95,255):fill,20);
   boneOverlay->AddCircle(a,headSelected?10.0f:7.5f,outline,20,1.5f);
   boneOverlay->AddCircleFilled(b,tailSelected?7.0f:4.5f,tailSelected?IM_COL32(255,205,95,255):fill,20);
   boneOverlay->AddCircle(b,tailSelected?10.0f:6.5f,outline,20,1.5f);
   if(headSelected)boneOverlay->AddCircle(a,12.0f,IM_COL32(255,245,215,240),24,1.5f);
   if(tailSelected)boneOverlay->AddCircle(b,12.0f,IM_COL32(255,245,215,240),24,1.5f);
  }
  boneOverlay->PopClipRect();
 }

 }
 
dl->PopClipRect();
 // Draw the panel on the viewport draw list, clipped to the 3D canvas.
 // This prevents it from appearing over neighboring editor windows.
 ImDrawList*cameraOverlay=ImGui::GetWindowDrawList();
 cameraOverlay->PushClipRect(canvasMin,canvasMax,true);
 const ImU32 guideButtonColor=ImGui::GetColorU32(cameraGuideButtonHover?ImGuiCol_ButtonHovered:ImGuiCol_Button);
 cameraOverlay->AddRectFilled(cameraGuideButtonMin,cameraGuideButtonMax,guideButtonColor,5.0f);
 cameraOverlay->AddRect(cameraGuideButtonMin,cameraGuideButtonMax,IM_COL32(115,130,150,210),5.0f);
 cameraOverlay->AddText(ImVec2(cameraGuideButtonMin.x+12.0f,cameraGuideButtonMin.y+6.0f),IM_COL32(240,244,250,255),cameraPanelOpen?"Camera Guide  >":"Camera Guide  <");
 if(cameraPanelProgress>0.01f){
  cameraOverlay->AddRectFilled(cameraPanelMin,cameraPanelMax,IM_COL32(24,30,40,250),0.0f);
  cameraOverlay->AddRect(cameraPanelMin,cameraPanelMax,IM_COL32(105,125,150,230),0.0f);
  cameraOverlay->AddLine(ImVec2(cameraPanelMin.x,cameraPanelMin.y+54.0f),ImVec2(cameraPanelMax.x,cameraPanelMin.y+54.0f),IM_COL32(90,110,135,210),1.0f);
  cameraOverlay->AddText(ImVec2(cameraPanelMin.x+16.0f,cameraPanelMin.y+17.0f),IM_COL32(245,248,255,255),"CAMERA CONTROLS");
  cameraOverlay->AddText(ImVec2(cameraPanelMax.x-28.0f,cameraPanelMin.y+17.0f),IM_COL32(215,225,238,255),"X");
  cameraOverlay->AddText(ImVec2(cameraPanelMin.x+16.0f,cameraPanelMin.y+40.0f),IM_COL32(165,185,210,255),"Choose a view");
  for(int pi=0;pi<6;++pi){
   const int col=pi%2,row=pi/2;
   const ImVec2 mn(cameraPresetStart.x+float(col)*(cameraPresetW+10.0f),cameraPresetStart.y+float(row)*38.0f);
   const ImVec2 mx(mn.x+cameraPresetW,mn.y+30.0f);
   const bool hot=cameraPanelIo.MousePos.x>=mn.x&&cameraPanelIo.MousePos.x<=mx.x&&cameraPanelIo.MousePos.y>=mn.y&&cameraPanelIo.MousePos.y<=mx.y;
   cameraOverlay->AddRectFilled(mn,mx,IM_COL32(55,70,91,hot?255:225),5.0f);
   cameraOverlay->AddRect(mn,mx,IM_COL32(115,140,170,210),5.0f);
   const ImVec2 ts=ImGui::CalcTextSize(cameraPresetNames[pi]);
   cameraOverlay->AddText(ImVec2(mn.x+(cameraPresetW-ts.x)*0.5f,mn.y+7.0f),IM_COL32(245,248,252,255),cameraPresetNames[pi]);
  }
  const float infoY=cameraPresetStart.y+3.0f*38.0f+18.0f;
  cameraOverlay->AddLine(ImVec2(cameraPanelMin.x+14.0f,infoY-8.0f),ImVec2(cameraPanelMax.x-14.0f,infoY-8.0f),IM_COL32(90,110,135,180),1.0f);
  const char*guideLines[]={
   "Numpad 1 / Ctrl+1    Front / Back",
   "Numpad 3 / Ctrl+3    Right / Left",
   "Numpad 7 / Ctrl+7    Top / Bottom",
   "Numpad 2 / 4 / 6 / 8    Orbit",
   "Numpad 9    Turn 180 degrees",
   "Numpad 0 or R    Reset and frame",
   "Middle Mouse drag    Orbit",
   "Left Mouse drag    Vertex / box selection",
   "Left drag    Orbit when vertex selection is off",
   "Shift + Left drag    Orbit in vertex / collision modes",
   "Right Mouse drag    Pan",
   "Mouse Wheel    Zoom",
   "W / A / S / D    Move camera",
   "Q / E    Move down / up",
   "Shift + W/A/S/D    World-axis movement",
   "Projection    Perspective"
  };
  float gy=infoY+8.0f;
  const float textWidth=std::max(1.0f,cameraPanelWidth-32.0f);
  for(const char*line:guideLines){
   const ImVec2 lineSize=ImGui::CalcTextSize(line,nullptr,false,textWidth);
   if(gy+lineSize.y>cameraPanelMax.y-10.0f)break;
   cameraOverlay->AddText(ImGui::GetFont(),ImGui::GetFontSize(),ImVec2(cameraPanelMin.x+16.0f,gy),IM_COL32(220,228,240,245),line,nullptr,textWidth);
   gy+=lineSize.y+ImGui::GetStyle().ItemSpacing.y;
  }
 }
 // Keep the viewport settings control above the camera panel and all scene overlays.
 const ImU32 settingsButtonColor=ImGui::GetColorU32(toolbarHovered?ImGuiCol_ButtonHovered:ImGuiCol_Button);
 cameraOverlay->AddRectFilled(toolbarMin,toolbarMax,settingsButtonColor,4.0f);
 cameraOverlay->AddRect(toolbarMin,toolbarMax,ImGui::GetColorU32(ImGuiCol_Border),4.0f);
 const ImVec2 settingsCenter((toolbarMin.x+toolbarMax.x)*0.5f,(toolbarMin.y+toolbarMax.y)*0.5f);
 const ImU32 settingsIconColor=ImGui::GetColorU32(ImGuiCol_Text);
 cameraOverlay->AddCircle(settingsCenter,6.0f,settingsIconColor,16,1.8f);
 cameraOverlay->AddCircleFilled(settingsCenter,2.0f,settingsIconColor,12);
 for(int spoke=0;spoke<8;++spoke){
  const float angle=float(spoke)*0.785398163f;
  const ImVec2 a(settingsCenter.x+std::cos(angle)*7.0f,settingsCenter.y+std::sin(angle)*7.0f);
  const ImVec2 b(settingsCenter.x+std::cos(angle)*9.0f,settingsCenter.y+std::sin(angle)*9.0f);
  cameraOverlay->AddLine(a,b,settingsIconColor,1.8f);
 }
 cameraOverlay->PopClipRect();
 if(animationFaceEditing_)drawFaceTextureSelector();
 ImGui::End();
}


void EditorUI::drawFaceEditor(){
 if(!animationFaceEditing_||animationSelectedFace_<0||animationViewerChunk_<0||static_cast<std::size_t>(animationViewerChunk_)>=nsf_.chunks().size())return;
 const auto&ac=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
 if(ac.type!=0||animationViewerEntry_<0||static_cast<std::size_t>(animationViewerEntry_)>=ac.entries.size())return;
 const auto&ae=ac.entries[static_cast<std::size_t>(animationViewerEntry_)];
 if(!ae.valid||ae.type!=1||!ae.animation.decoded||ae.animation.frames.empty())return;
 const auto&animation=ae.animation;
 const auto&frame=animation.frames[std::min<std::size_t>(static_cast<std::size_t>(std::max(0,animationFrame_)),animation.frames.size()-1U)];
 const std::uint32_t eid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
 std::size_t mc=0,me=0;const Crash::NsfModel*model=nullptr;
 for(std::size_t ci=0;ci<nsf_.chunks().size()&&!model;++ci){
  const auto&ch=nsf_.chunks()[ci];if(ch.type!=0||!ch.entryTableValid)continue;
  for(std::size_t ei=0;ei<ch.entries.size();++ei){
   const auto&e=ch.entries[ei];
   if(e.valid&&e.type==2&&e.eid==eid&&e.model.decoded){model=&e.model;mc=ci;me=ei;break;}
  }
 }
 if(!model||!model->polygonsDecoded||static_cast<std::size_t>(animationSelectedFace_)>=model->triangles.size())return;
 ImGui::Begin("Face Editor");
 const auto triangleIndex=static_cast<std::size_t>(animationSelectedFace_);
 const auto tri=model->triangles[triangleIndex];
 ImGui::Text("Face %d",animationSelectedFace_);
 ImGui::SameLine();ImGui::TextDisabled("| %s",Crash::eidToEName(eid).c_str());
 ImGui::Separator();
 const float fieldWidth=std::max(80.0f,ImGui::GetContentRegionAvail().x);
 auto labeledInt=[&](const char*label,const char*id,int&value,int minValue,int maxValue){
  ImGui::TextUnformatted(label);
  ImGui::SetNextItemWidth(fieldWidth);
  if(ImGui::InputInt(id,&value)){value=std::clamp(value,minValue,maxValue);return true;}
  return false;
 };
 bool currentTextureValid=true;
 const int currentDescriptor=Crash::resolveNsfModelTextureIndex(*model,tri.textureIndex,tri.animated,
  static_cast<std::uint32_t>(std::floor(ImGui::GetTime()*30.0)),currentTextureValid);
 ImGui::TextUnformatted("Currently Used Texture");
 if(currentTextureValid&&currentDescriptor>=0&&static_cast<std::size_t>(currentDescriptor)<model->textures.size()){
  const auto&current=model->textures[static_cast<std::size_t>(currentDescriptor)];
  const std::uint32_t pageEid=current.page<model->texturePageEids.size()?model->texturePageEids[current.page]:0U;
  ImGui::TextWrapped("Descriptor %d | TPAG slot %u | Page %s (%08X)",currentDescriptor,
   static_cast<unsigned>(current.page),Crash::eidToEName(pageEid).c_str(),pageEid);
  ImGui::Text("CLUT X %u | Y1 %u | Y2 %u",static_cast<unsigned>(current.clutX),
   static_cast<unsigned>(current.clutY1),static_cast<unsigned>(current.clutY2));
  ImGui::TextDisabled("UV: (%u,%u)  (%u,%u)  (%u,%u)  (%u,%u)",
   static_cast<unsigned>(current.u1),static_cast<unsigned>(current.v1),
   static_cast<unsigned>(current.u2),static_cast<unsigned>(current.v2),
   static_cast<unsigned>(current.u3),static_cast<unsigned>(current.v3),
   static_cast<unsigned>(current.u4),static_cast<unsigned>(current.v4));
 }else ImGui::TextDisabled("This face currently has no resolved texture descriptor.");
 ImGui::TextUnformatted("Face Texture Binding");
 int textureReference=tri.textureIndex;bool animatedTexture=tri.animated;
 if(labeledInt("Texture reference","##FaceTextureReference",textureReference,0,255)){
  if(!nsf_.setModelTriangleTexture(mc,me,triangleIndex,static_cast<std::uint8_t>(textureReference),animatedTexture))
   status_="Texture reference is outside the available descriptor or animation-record range.";
 }
 if(ImGui::Checkbox("Animated texture##FaceAnimatedTexture",&animatedTexture)){
  if(!nsf_.setModelTriangleTexture(mc,me,triangleIndex,static_cast<std::uint8_t>(textureReference),animatedTexture))
   status_="Could not change the selected face's animated texture binding.";
 }
 ImGui::Separator();
 ImGui::Separator();
 ImGui::TextUnformatted("Corner colors");
 ImGui::TextWrapped("Each corner points to a shared color record. Faces that reference the same record will share edits to that record.");
 const std::size_t colors[3]={tri.colorA,tri.colorB,tri.colorC};
 const char*names[3]={"Corner A","Corner B","Corner C"};
 for(std::size_t c=0;c<3;++c){
  ImGui::PushID(static_cast<int>(c));
  ImGui::Separator();
  ImGui::TextUnformatted(names[c]);
  int index=static_cast<int>(colors[c]);
  if(labeledInt("Color record index","##ColorIndex",index,0,127)){
   if(nsf_.setModelTriangleColorIndex(mc,me,triangleIndex,c,static_cast<std::uint8_t>(index)))status_="Updated selected face corner color reference.";
  }
  if(static_cast<std::size_t>(index)<model->colors.size()){
   std::size_t useCount=0,faceCount=0;
   for(const auto&other:model->triangles){
    const std::size_t refs[3]={other.colorA,other.colorB,other.colorC};
    bool faceUses=false;
    for(const auto ref:refs)if(ref==static_cast<std::size_t>(index)){++useCount;faceUses=true;}
    if(faceUses)++faceCount;
   }
   auto color=model->colors[static_cast<std::size_t>(index)];
   float rgb[3]={color.r/255.0f,color.g/255.0f,color.b/255.0f};
   ImGui::Text("Record %d | RGB %u, %u, %u",index,static_cast<unsigned>(color.r),static_cast<unsigned>(color.g),static_cast<unsigned>(color.b));
   ImGui::SetNextItemWidth(fieldWidth);
   if(ImGui::ColorEdit3("Color##CornerColor",rgb,ImGuiColorEditFlags_NoInputs|ImGuiColorEditFlags_AlphaBar)){
    color.r=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[0]*255.0f)),0,255));
    color.g=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[1]*255.0f)),0,255));
    color.b=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[2]*255.0f)),0,255));
    nsf_.setModelColor(mc,me,static_cast<std::size_t>(index),color);
   }
   ImGui::TextDisabled("Referenced by %zu corner(s) across %zu face(s).",useCount,faceCount);
  }else ImGui::TextDisabled("This corner references an unavailable color record.");
  ImGui::PopID();
 }
 ImGui::End();
}
void EditorUI::drawFaceTextureSelector(){
 if(!animationFaceEditing_)return;
 static float slideProgress=0.0f;
 slideProgress=ImLerp(slideProgress,animationTextureSelectorOpen_?1.0f:0.0f,
  std::clamp(ImGui::GetIO().DeltaTime*14.0f,0.0f,1.0f));
 if(!animationTextureSelectorOpen_&&slideProgress<0.01f)return;
 if(animationViewerChunk_<0||static_cast<std::size_t>(animationViewerChunk_)>=nsf_.chunks().size())return;
 const auto&ac=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
 if(ac.type!=0||animationViewerEntry_<0||static_cast<std::size_t>(animationViewerEntry_)>=ac.entries.size())return;
 const auto&ae=ac.entries[static_cast<std::size_t>(animationViewerEntry_)];
 if(!ae.valid||ae.type!=1||!ae.animation.decoded||ae.animation.frames.empty())return;
 const auto&animation=ae.animation;
 const auto&frame=animation.frames[std::min<std::size_t>(static_cast<std::size_t>(std::max(0,animationFrame_)),animation.frames.size()-1U)];
 const std::uint32_t eid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
 std::size_t mc=0,me=0;const Crash::NsfModel*model=nullptr;
 for(std::size_t ci=0;ci<nsf_.chunks().size()&&!model;++ci){
  const auto&ch=nsf_.chunks()[ci];if(ch.type!=0||!ch.entryTableValid)continue;
  for(std::size_t ei=0;ei<ch.entries.size();++ei){
   const auto&e=ch.entries[ei];
   if(e.valid&&e.type==2&&e.eid==eid&&e.model.decoded){model=&e.model;mc=ci;me=ei;break;}
  }
 }
 if(!model||!model->polygonsDecoded||animationSelectedFace_<0||static_cast<std::size_t>(animationSelectedFace_)>=model->triangles.size())return;
 const ImVec2 viewerPos=ImGui::GetWindowPos();
 const ImVec2 contentMin=ImGui::GetWindowContentRegionMin();
 const ImVec2 contentMax=ImGui::GetWindowContentRegionMax();
 const float contentWidth=std::max(1.0f,contentMax.x-contentMin.x);
 const float contentHeight=std::max(1.0f,contentMax.y-contentMin.y);
 const float panelWidth=contentWidth;
 const float panelHeight=std::min(contentHeight-8.0f,std::clamp(contentHeight*0.42f,240.0f,380.0f));
 const float slideOffset=(1.0f-slideProgress)*panelHeight;
 const ImVec2 panelPos(viewerPos.x+contentMin.x,
  viewerPos.y+contentMax.y-panelHeight+slideOffset);
 const ImVec2 savedCursor=ImGui::GetCursorScreenPos();
 ImGui::SetCursorScreenPos(panelPos);
 // Reserve the overlay's bounds in the parent before creating the overlapping child.
 ImGui::Dummy(ImVec2(panelWidth,panelHeight));
 ImGui::SetCursorScreenPos(panelPos);
 ImGui::SetNextWindowBgAlpha(0.98f);
 ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,5.0f);
 ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize,1.0f);
 ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(0.075f,0.085f,0.105f,0.98f));
 if(!ImGui::BeginChild("FaceTextureSelectorOverlay",ImVec2(panelWidth,panelHeight),true,ImGuiWindowFlags_NoSavedSettings)){
  ImGui::EndChild();ImGui::PopStyleColor();ImGui::PopStyleVar(2);ImGui::SetCursorScreenPos(savedCursor);ImGui::Dummy(ImVec2(1.0f,1.0f));return;
 }
 ImGui::TextUnformatted("FACE TEXTURE SELECTOR");
 ImGui::SameLine();
 ImGui::SetCursorPosX(ImGui::GetWindowWidth()-ImGui::CalcTextSize("Close").x-ImGui::GetStyle().FramePadding.x*2.0f-8.0f);
 if(ImGui::SmallButton("Close"))animationTextureSelectorOpen_=false;
 ImGui::Separator();
 ImGui::TextDisabled("Face %d  |  Model %s",animationSelectedFace_,Crash::eidToEName(eid).c_str());
 const auto triangleIndex=static_cast<std::size_t>(animationSelectedFace_);
 const auto tri=model->triangles[triangleIndex];
 bool currentTextureValid=true;
 const int currentDescriptor=Crash::resolveNsfModelTextureIndex(*model,tri.textureIndex,tri.animated,static_cast<std::uint32_t>(std::floor(ImGui::GetTime()*30.0)),currentTextureValid);
 static std::uint32_t selectorModelEid=0;
 static int selectorFace=-1,selectedDescriptor=-1;
 if(selectorModelEid!=eid||selectorFace!=animationSelectedFace_){
  selectorModelEid=eid;selectorFace=animationSelectedFace_;
  selectedDescriptor=(currentTextureValid&&currentDescriptor>=0&&static_cast<std::size_t>(currentDescriptor)<model->textures.size())?
   currentDescriptor:(model->textures.empty()?-1:0);
 }
 if(selectedDescriptor>=static_cast<int>(model->textures.size())||selectedDescriptor>=255)selectedDescriptor=-1;
 if(model->textures.empty()||model->texturePageEids.empty()){
  ImGui::TextDisabled("This Model has no texture descriptors or TPAG pages.");
 }else{
  if(selectedDescriptor<0)selectedDescriptor=0;
  auto descriptorLabel=[&](int index){
   const auto&d=model->textures[static_cast<std::size_t>(index)];
   char label[128];std::snprintf(label,sizeof(label),"Descriptor %d | Page %u | %u-bit",index,
    static_cast<unsigned>(d.page),d.colorMode==0?4U:d.colorMode==1?8U:16U);return std::string(label);
  };
  Crash::NsfModelTexture edited=model->textures[static_cast<std::size_t>(selectedDescriptor)];
  bool descriptorChanged=false;
  const int colorMode=std::clamp<int>(edited.colorMode,0,2);
  int clutX=edited.clutX,clutY1=edited.clutY1,clutY2=edited.clutY2;
  const std::uint32_t pageEid=edited.page<model->texturePageEids.size()?model->texturePageEids[edited.page]:0U;
  const std::vector<std::uint8_t>*pageBytes=nullptr;
  for(const auto&chunk:nsf_.chunks()){
   if(chunk.type!=1||chunk.bytes.size()<65536U)continue;
   const std::uint32_t chunkEid=std::uint32_t(chunk.bytes[4])|(std::uint32_t(chunk.bytes[5])<<8U)|
    (std::uint32_t(chunk.bytes[6])<<16U)|(std::uint32_t(chunk.bytes[7])<<24U);
   if(chunkEid==pageEid){pageBytes=&chunk.bytes;break;}
  }
  const int textureWidth=1024>>colorMode;
  const int segmentWidth=256>>colorMode;
  const int clutY=std::clamp((static_cast<int>(edited.clutY2)<<2)|((static_cast<int>(edited.clutY1)>>2)&3),0,127);
  struct FaceTexturePreviewCache{
   std::string path;
   std::map<std::tuple<const std::vector<std::uint8_t>*,int,int,int>,unsigned int> textures;
  };
  static FaceTexturePreviewCache previewCache;
  if(previewCache.path!=nsfPath_.string()){
   for(const auto&cached:previewCache.textures)GL::DeleteTextures(1,&cached.second);
   previewCache.textures.clear();previewCache.path=nsfPath_.string();
  }
  unsigned int previewTexture=0;
  if(pageBytes){
   const auto key=std::make_tuple(pageBytes,colorMode,static_cast<int>(edited.clutX),clutY);
   auto found=previewCache.textures.find(key);
   if(found!=previewCache.textures.end())previewTexture=found->second;
   else{
    std::vector<std::uint8_t>rgba(static_cast<std::size_t>(textureWidth)*128U*4U,0);
    auto expand5=[](unsigned value){return (value*255U+15U)/31U;};
    for(int y=0;y<128;++y)for(int x=0;x<textureWidth;++x){
     const std::size_t row=static_cast<std::size_t>(y)*512U;
     std::uint16_t raw=0;
     if(colorMode<2){
      const unsigned index=colorMode==0?
       ((pageBytes->at(row+static_cast<std::size_t>(x/2))>>((x&1)?4:0))&15U):
       pageBytes->at(row+static_cast<std::size_t>(x));
      const std::size_t paletteOffset=static_cast<std::size_t>(clutY)*512U+
       (static_cast<std::size_t>(edited.clutX)*16U+index)*2U;
      if(paletteOffset+1U>=pageBytes->size())continue;
      raw=std::uint16_t((*pageBytes)[paletteOffset])|(std::uint16_t((*pageBytes)[paletteOffset+1U])<<8U);
     }else{
      const std::size_t offset=row+static_cast<std::size_t>(x)*2U;
      if(offset+1U>=pageBytes->size())continue;
      raw=std::uint16_t((*pageBytes)[offset])|(std::uint16_t((*pageBytes)[offset+1U])<<8U);
     }
     const std::size_t out=(static_cast<std::size_t>(y)*static_cast<std::size_t>(textureWidth)+static_cast<std::size_t>(x))*4U;
     rgba[out]=static_cast<std::uint8_t>(expand5(raw&31U));
     rgba[out+1U]=static_cast<std::uint8_t>(expand5((raw>>5U)&31U));
     rgba[out+2U]=static_cast<std::uint8_t>(expand5((raw>>10U)&31U));
     rgba[out+3U]=static_cast<std::uint8_t>((raw&0x7fffU)==0U&&!(raw&0x8000U)?0U:((raw&0x8000U)?128U:255U));
    }
    int oldTexture=0,oldActive=0;GL::GetIntegerv(0x84E0U,&oldActive);GL::ActiveTexture(0x84C0U);
    GL::GetIntegerv(0x8069U,&oldTexture);
    GL::GenTextures(1,&previewTexture);GL::BindTexture(0x0DE1U,previewTexture);
    GL::TexParameteri(0x0DE1U,0x2801U,0x2600);GL::TexParameteri(0x0DE1U,0x2800U,0x2600);
    GL::TexParameteri(0x0DE1U,0x2802U,0x812F);GL::TexParameteri(0x0DE1U,0x2803U,0x812F);
    GL::TexImage2D(0x0DE1U,0,0x8058,textureWidth,128,0,0x1908U,0x1401U,rgba.data());
    previewCache.textures.emplace(key,previewTexture);
    GL::BindTexture(0x0DE1U,static_cast<unsigned int>(oldTexture));GL::ActiveTexture(static_cast<unsigned int>(oldActive));
   }
  }
  ImGui::Text("Texture atlas  |  %d x 128 pixels  |  Click to position the current selection",textureWidth);
  int selectionX=0,selectionY=0,selectionWidth=1,selectionHeight=1;
  if(pageBytes&&previewTexture){
   // Fit the complete atlas inside the selector viewport. A fixed minimum width
   // or width-only sizing can push part of 16-bit TPAGs outside the child clip rect;
   // those pixels are visible only partially and cannot receive ImGui hit tests.
   const ImVec2 atlasAvail=ImGui::GetContentRegionAvail();
   const float displayWidth=std::max(1.0f,std::min(atlasAvail.x,
    atlasAvail.y*static_cast<float>(textureWidth)/128.0f));
   const ImVec2 atlasSize(displayWidth,displayWidth*128.0f/static_cast<float>(textureWidth));
   const ImVec2 atlasMin=ImGui::GetCursorScreenPos();
   ImGui::InvisibleButton("##TextureAtlasPicker",atlasSize);
   const bool atlasHovered=ImGui::IsItemHovered();
   ImDrawList*draw=ImGui::GetWindowDrawList();
   const ImVec2 atlasMax(atlasMin.x+atlasSize.x,atlasMin.y+atlasSize.y);
   draw->AddImage((ImTextureID)(std::intptr_t)previewTexture,atlasMin,atlasMax,ImVec2(0,0),ImVec2(1,1));
   // The first three UV corners define the current face region, matching CrashEdit:Re.
   int regionX0=std::clamp(static_cast<int>(edited.segment)*segmentWidth+
    std::min(edited.u1,std::min(edited.u2,edited.u3)),0,textureWidth-1);
   int regionX1=std::clamp(static_cast<int>(edited.segment)*segmentWidth+
    std::max(edited.u1,std::max(edited.u2,edited.u3))+1,regionX0+1,textureWidth);
   int regionY0=std::clamp(static_cast<int>(std::min(edited.v1,std::min(edited.v2,edited.v3))),0,127);
   int regionY1=std::clamp(static_cast<int>(std::max(edited.v1,std::max(edited.v2,edited.v3)))+1,regionY0+1,128);
   selectionX=regionX0;selectionY=regionY0;
   selectionWidth=regionX1-regionX0;selectionHeight=regionY1-regionY0;
   // Move the existing UV mapping as a unit. Keep its four corner offsets
   // intact so selecting a new atlas position cannot flatten a skewed or
   // otherwise non-rectangular face mapping into a rectangle.
   auto moveUvRegion=[&](int targetX,int targetY){
    const int oldU[4]={edited.u1,edited.u2,edited.u3,edited.u4};
    const int oldV[4]={edited.v1,edited.v2,edited.v3,edited.v4};
    const int oldSegment=static_cast<int>(edited.segment);
    const int oldSegmentStart=oldSegment*segmentWidth;
    const int oldAbsoluteX[4]={
     oldSegmentStart+oldU[0],oldSegmentStart+oldU[1],
     oldSegmentStart+oldU[2],oldSegmentStart+oldU[3]};
    const int oldMinX=oldSegmentStart+std::min(oldU[0],std::min(oldU[1],oldU[2]));
    const int oldMinY=std::min(oldV[0],std::min(oldV[1],oldV[2]));
    const int requestedDeltaX=targetX-oldMinX;
    const int requestedDeltaY=targetY-oldMinY;

    // UV1-UV3 define the selected triangle. UV4 is auxiliary quad data and
    // must not restrict where that triangle can be placed on the TPAG.
    // Segment is a base offset; more than one segment can sometimes encode
    // the same absolute coordinates, so prefer the segment nearest the target.
    // The selected triangle's visible atlas bounds come from UV1-UV3.
    // UV4 is still translated and kept byte-representable below, but it must
    // not clamp where this triangle can be positioned on the TPAG.
    const int globalMinDelta=-std::min(oldAbsoluteX[0],
     std::min(oldAbsoluteX[1],oldAbsoluteX[2]));
    const int globalMaxDelta=textureWidth-1-std::max(oldAbsoluteX[0],
     std::max(oldAbsoluteX[1],oldAbsoluteX[2]));
    const int targetSegment=std::clamp(targetX/segmentWidth,0,3);
    int chosenSegment=-1,chosenMinDelta=0,chosenMaxDelta=-1;
    int bestDistance=std::numeric_limits<int>::max();
    for(int candidate=0;candidate<4;++candidate){
     const int candidateStart=candidate*segmentWidth;
     int minDelta=globalMinDelta,maxDelta=globalMaxDelta;
     for(int i=0;i<3;++i){
      minDelta=std::max(minDelta,candidateStart-oldAbsoluteX[i]);
      maxDelta=std::min(maxDelta,candidateStart+255-oldAbsoluteX[i]);
     }
     if(minDelta>maxDelta)continue;
     const int distance=std::abs(candidate-targetSegment);
     const int oldDistance=std::abs(candidate-oldSegment);
     const int bestOldDistance=chosenSegment<0?std::numeric_limits<int>::max():
      std::abs(chosenSegment-oldSegment);
     if(distance<bestDistance||(distance==bestDistance&&oldDistance<bestOldDistance)){
      chosenSegment=candidate;chosenMinDelta=minDelta;chosenMaxDelta=maxDelta;
      bestDistance=distance;
     }
    }
    if(chosenSegment<0)return;
    const int deltaX=std::clamp(requestedDeltaX,chosenMinDelta,chosenMaxDelta);

    // The first three corners define the visible triangle region. Keep those
    // inside the 128-row preview while allowing the fourth (quad) corner to
    // retain any valid byte-sized V coordinate.
    int minDeltaY=-255,maxDeltaY=255;
    for(int i=0;i<3;++i){
     minDeltaY=std::max(minDeltaY,-oldV[i]);
     maxDeltaY=std::min(maxDeltaY,255-oldV[i]);
    }
    int visibleMinDeltaY=minDeltaY,visibleMaxDeltaY=maxDeltaY;
    for(int i=0;i<3;++i){
     visibleMinDeltaY=std::max(visibleMinDeltaY,-oldV[i]);
     visibleMaxDeltaY=std::min(visibleMaxDeltaY,127-oldV[i]);
    }
    if(visibleMinDeltaY<=visibleMaxDeltaY){
     minDeltaY=visibleMinDeltaY;maxDeltaY=visibleMaxDeltaY;
    }
    const int deltaY=std::clamp(requestedDeltaY,minDeltaY,maxDeltaY);
    const int newSegmentStart=chosenSegment*segmentWidth;
    edited.segment=static_cast<std::uint8_t>(chosenSegment);
    edited.u1=static_cast<std::uint8_t>(oldAbsoluteX[0]+deltaX-newSegmentStart);
    edited.u2=static_cast<std::uint8_t>(oldAbsoluteX[1]+deltaX-newSegmentStart);
    edited.u3=static_cast<std::uint8_t>(oldAbsoluteX[2]+deltaX-newSegmentStart);
    edited.u4=static_cast<std::uint8_t>(oldAbsoluteX[3]+deltaX-newSegmentStart);
    edited.v1=static_cast<std::uint8_t>(oldV[0]+deltaY);
    edited.v2=static_cast<std::uint8_t>(oldV[1]+deltaY);
    edited.v3=static_cast<std::uint8_t>(oldV[2]+deltaY);
    const int translatedU4=oldAbsoluteX[3]+deltaX-newSegmentStart;
    const int translatedV4=oldV[3]+deltaY;
    // Keep the auxiliary fourth corner translated when its byte fields can
    // represent it; otherwise retain its previous raw values instead of
    // letting this unused triangle corner block UV1-UV3.
    edited.u4=translatedU4>=0&&translatedU4<=255?
     static_cast<std::uint8_t>(translatedU4):oldU[3];
    edited.v4=translatedV4>=0&&translatedV4<=255?
     static_cast<std::uint8_t>(translatedV4):oldV[3];
    descriptorChanged=descriptorChanged||deltaX!=0||deltaY!=0||chosenSegment!=oldSegment;

    regionX0=std::clamp(chosenSegment*segmentWidth+
     std::min(edited.u1,std::min(edited.u2,edited.u3)),0,textureWidth-1);
    regionX1=std::clamp(chosenSegment*segmentWidth+
     std::max(edited.u1,std::max(edited.u2,edited.u3))+1,regionX0+1,textureWidth);
    regionY0=std::clamp(static_cast<int>(std::min(edited.v1,std::min(edited.v2,edited.v3))),0,127);
    regionY1=std::clamp(static_cast<int>(std::max(edited.v1,std::max(edited.v2,edited.v3)))+1,regionY0+1,128);
    selectionX=regionX0;selectionY=regionY0;
    selectionWidth=regionX1-regionX0;selectionHeight=regionY1-regionY0;
   };
   if(atlasHovered&&ImGui::IsMouseClicked(ImGuiMouseButton_Left)){
    const ImVec2 mouse=ImGui::GetIO().MousePos;
    const int clickedX=std::clamp(static_cast<int>((mouse.x-atlasMin.x)/atlasSize.x*textureWidth),0,textureWidth-1);
    const int clickedY=std::clamp(static_cast<int>((mouse.y-atlasMin.y)/atlasSize.y*128.0f),0,127);
    moveUvRegion(std::clamp(clickedX-selectionWidth/2,0,textureWidth-1),
     std::clamp(clickedY-selectionHeight/2,0,127));
   }
   const ImVec2 regionMin(atlasMin.x+atlasSize.x*static_cast<float>(regionX0)/static_cast<float>(textureWidth),
    atlasMin.y+atlasSize.y*static_cast<float>(regionY0)/128.0f);
   const ImVec2 regionMax(atlasMin.x+atlasSize.x*static_cast<float>(regionX1)/static_cast<float>(textureWidth),
    atlasMin.y+atlasSize.y*static_cast<float>(regionY1)/128.0f);
   draw->AddRect(regionMin,regionMax,IM_COL32(65,210,245,230),0.0f,0,1.5f);
   selectionX=regionX0;selectionY=regionY0;
   selectionWidth=regionX1-regionX0;selectionHeight=regionY1-regionY0;
   ImGui::TextUnformatted("Texture region");
   if(ImGui::BeginTable("##FaceTextureRegionFields",4,ImGuiTableFlags_SizingStretchSame,ImVec2(0,0))){
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted("X offset");ImGui::SetNextItemWidth(-FLT_MIN);
    const bool xChanged=ImGui::InputInt("##FaceTextureRegionX",&selectionX);
    ImGui::TableSetColumnIndex(1);ImGui::TextUnformatted("Y offset");ImGui::SetNextItemWidth(-FLT_MIN);
    const bool yChanged=ImGui::InputInt("##FaceTextureRegionY",&selectionY);
    ImGui::TableSetColumnIndex(2);ImGui::TextUnformatted("UV width");
    ImGui::Text("%d px",selectionWidth);
    ImGui::TableSetColumnIndex(3);ImGui::TextUnformatted("UV height");
    ImGui::Text("%d px",selectionHeight);
    ImGui::EndTable();
    if(xChanged||yChanged)
     moveUvRegion(std::clamp(selectionX,0,textureWidth-1),std::clamp(selectionY,0,127));
   }
   ImGui::TextDisabled("Offsets move every UV corner together; the existing UV shape and dimensions are preserved.");
  }else ImGui::TextDisabled("The selected TPAG page is not present in this NSF.");
  if(pageBytes&&colorMode<2){
   const int paletteCount=colorMode==0?16:256;
   const float swatchSize=std::max(5.0f,std::min(14.0f,(ImGui::GetContentRegionAvail().x-15.0f)/16.0f));
   ImGui::Text("CLUT palette (%d colors)",paletteCount);
   ImDrawList*draw=ImGui::GetWindowDrawList();const ImVec2 origin=ImGui::GetCursorScreenPos();
   for(int i=0;i<paletteCount;++i){
    const std::size_t offset=static_cast<std::size_t>(clutY)*512U+
     (static_cast<std::size_t>(edited.clutX)*16U+static_cast<std::size_t>(i))*2U;
    ImU32 color=IM_COL32(255,0,255,255);
    if(offset+1U<pageBytes->size()){
     const std::uint16_t raw=std::uint16_t((*pageBytes)[offset])|(std::uint16_t((*pageBytes)[offset+1U])<<8U);
     const auto expand=[](unsigned value){return static_cast<int>((value*255U+15U)/31U);};
     color=IM_COL32(expand(raw&31U),expand((raw>>5U)&31U),expand((raw>>10U)&31U),
      (raw&0x7fffU)==0U&&!(raw&0x8000U)?0:((raw&0x8000U)?128:255));
    }
    const int column=i%16,row=i/16;
    const ImVec2 a(origin.x+static_cast<float>(column)*(swatchSize+1.0f),origin.y+static_cast<float>(row)*(swatchSize+1.0f));
    draw->AddRectFilled(a,ImVec2(a.x+swatchSize,a.y+swatchSize),color);
    draw->AddRect(a,ImVec2(a.x+swatchSize,a.y+swatchSize),IM_COL32(20,24,30,220));
   }
   const int rows=(paletteCount+15)/16;
   ImGui::Dummy(ImVec2(16.0f*(swatchSize+1.0f),static_cast<float>(rows)*(swatchSize+1.0f)));
  }
  ImGui::Separator();
  ImGui::TextUnformatted("Texture settings");
  if(ImGui::BeginTable("##FaceTextureSettings",2,ImGuiTableFlags_SizingStretchSame|ImGuiTableFlags_BordersInnerV,ImVec2(0,0))){
   ImGui::TableNextRow();
   ImGui::TableSetColumnIndex(0);
   ImGui::TextUnformatted("Texture descriptor");
   ImGui::SetNextItemWidth(-FLT_MIN);
   const std::string activeDescriptorLabel=descriptorLabel(selectedDescriptor);
   if(ImGui::BeginCombo("##SelectorTextureDescriptor",activeDescriptorLabel.c_str())){
    const int count=static_cast<int>(std::min<std::size_t>(model->textures.size(),255U));
    for(int i=0;i<count;++i){
     const std::string label=descriptorLabel(i);
     if(ImGui::Selectable(label.c_str(),selectedDescriptor==i))selectedDescriptor=i;
     if(selectedDescriptor==i)ImGui::SetItemDefaultFocus();
    }
    ImGui::EndCombo();
   }
   ImGui::TableSetColumnIndex(1);
   ImGui::TextUnformatted("Color depth");
   ImGui::SetNextItemWidth(-FLT_MIN);
   const char*colorModeNames[]={"4-bit indexed","8-bit indexed","16-bit direct"};
   int selectedColorMode=colorMode;
   if(ImGui::Combo("##SelectorColorDepth",&selectedColorMode,colorModeNames,3)){
    edited.colorMode=static_cast<std::uint8_t>(selectedColorMode);descriptorChanged=true;
   }
   ImGui::TableNextRow();
   ImGui::TableSetColumnIndex(0);
   ImGui::TextUnformatted("TPAG slot");
   ImGui::SetNextItemWidth(-FLT_MIN);
   const std::string currentPageName=edited.page<model->texturePageEids.size()?
    Crash::eidToEName(model->texturePageEids[edited.page]):"Invalid page";
   if(ImGui::BeginCombo("##SelectorTpagSlot",currentPageName.c_str())){
    for(std::size_t pageIndex=0;pageIndex<model->texturePageEids.size();++pageIndex){
     const std::string pageName=Crash::eidToEName(model->texturePageEids[pageIndex])+" | Slot "+std::to_string(pageIndex);
     if(ImGui::Selectable(pageName.c_str(),edited.page==pageIndex)){
      edited.page=static_cast<std::uint8_t>(pageIndex);descriptorChanged=true;
     }
    }
    ImGui::EndCombo();
   }
   ImGui::TableSetColumnIndex(1);
   ImGui::TextUnformatted("Texture chunk");
   ImGui::SetNextItemWidth(-FLT_MIN);
   std::uint32_t assignedPageEid=edited.page<model->texturePageEids.size()?model->texturePageEids[edited.page]:0U;
   std::string assignedChunkLabel="Unresolved texture chunk";
   for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
    const auto&candidate=nsf_.chunks()[ci];if(candidate.type!=1||candidate.bytes.size()<8U)continue;
    const std::uint32_t candidateEid=std::uint32_t(candidate.bytes[4])|(std::uint32_t(candidate.bytes[5])<<8U)|(std::uint32_t(candidate.bytes[6])<<16U)|(std::uint32_t(candidate.bytes[7])<<24U);
    if(candidateEid==assignedPageEid){assignedChunkLabel="Texture Chunk "+std::to_string(ci)+" | "+Crash::eidToEName(candidateEid);break;}
   }
   if(ImGui::BeginCombo("##SelectorTextureChunk",assignedChunkLabel.c_str())){
    for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){
     const auto&candidate=nsf_.chunks()[ci];if(candidate.type!=1||candidate.bytes.size()<8U)continue;
     const std::uint32_t candidateEid=std::uint32_t(candidate.bytes[4])|(std::uint32_t(candidate.bytes[5])<<8U)|(std::uint32_t(candidate.bytes[6])<<16U)|(std::uint32_t(candidate.bytes[7])<<24U);
     const std::string label="Texture Chunk "+std::to_string(ci)+" | "+Crash::eidToEName(candidateEid);
     if(ImGui::Selectable(label.c_str(),candidateEid==assignedPageEid)){
      if(nsf_.setModelTexturePageEid(mc,me,edited.page,candidateEid))
       status_="Reassigned TPAG slot "+std::to_string(edited.page)+" to Texture Chunk "+std::to_string(ci)+".";
      else status_="Could not assign the selected Texture Chunk to this TPAG slot.";
     }
    }
    ImGui::EndCombo();
   }
   ImGui::EndTable();
  }
  ImGui::TextUnformatted("CLUT coordinates");
  if(ImGui::BeginTable("##FaceTextureClutControls",4,ImGuiTableFlags_SizingStretchSame,ImVec2(0,0))){
   ImGui::TableNextRow();
   ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted("CLUT X");ImGui::SetNextItemWidth(-FLT_MIN);
   const bool clutXChanged=ImGui::InputInt("##SelectorClutX",&clutX,1,4);
   ImGui::TableSetColumnIndex(1);ImGui::TextUnformatted("CLUT Y1");ImGui::SetNextItemWidth(-FLT_MIN);
   const bool clutY1Changed=ImGui::InputInt("##SelectorClutY1",&clutY1,1,4);
   ImGui::TableSetColumnIndex(2);ImGui::TextUnformatted("CLUT Y2");ImGui::SetNextItemWidth(-FLT_MIN);
   const bool clutY2Changed=ImGui::InputInt("##SelectorClutY2",&clutY2,1,4);
   ImGui::TableSetColumnIndex(3);ImGui::TextUnformatted("Face");if(ImGui::Button("Apply to Face",ImVec2(-FLT_MIN,0))){
    if(nsf_.setModelTriangleTexture(mc,me,triangleIndex,static_cast<std::uint8_t>(selectedDescriptor+1),false))
     status_="Applied the selected texture descriptor to this face.";
    else status_="Could not assign the selected texture descriptor to this face.";
   }
   ImGui::EndTable();
   clutX=std::clamp(clutX,0,15);edited.clutX=static_cast<std::uint8_t>(clutX);
   clutY1=std::clamp(clutY1,0,255);edited.clutY1=static_cast<std::uint8_t>(clutY1);
   clutY2=std::clamp(clutY2,0,15);edited.clutY2=static_cast<std::uint8_t>(clutY2);
   descriptorChanged=descriptorChanged||clutXChanged||clutY1Changed||clutY2Changed;
  }
  std::size_t descriptorUseCount=0;
  for(const auto&other:model->triangles){
   bool otherValid=true;
   const int resolved=Crash::resolveNsfModelTextureIndex(*model,other.textureIndex,other.animated,
    static_cast<std::uint32_t>(std::floor(ImGui::GetTime()*30.0)),otherValid);
   if(otherValid&&resolved==selectedDescriptor)++descriptorUseCount;
  }
  ImGui::TextDisabled("Descriptor referenced by %zu face(s). Editing its page, region or CLUT also changes every face using this descriptor.",descriptorUseCount);
  if(descriptorChanged){
   if(nsf_.setModelTexture(mc,me,static_cast<std::size_t>(selectedDescriptor),edited))
    status_="Updated texture descriptor. Faces sharing this descriptor use the same region and CLUT.";
   else status_="Texture descriptor update was rejected; its values exceed supported ranges.";
  }
  ImGui::SameLine();ImGui::TextDisabled("Applying a static descriptor disables animated texture playback for this face.");
 }

 ImGui::EndChild();
 ImGui::PopStyleColor();
 ImGui::PopStyleVar(2);
 ImGui::SetCursorScreenPos(savedCursor);
 // Complete the parent layout after restoring the cursor to avoid Dear ImGui boundary warnings.
 ImGui::Dummy(ImVec2(1.0f,1.0f));
}


void EditorUI::drawBoneRigEditor(){
 if(!nsfValid_||animationViewerChunk_<0||static_cast<std::size_t>(animationViewerChunk_)>=nsf_.chunks().size())return;
 const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(animationViewerChunk_)];
 if(chunk.type!=0||animationViewerEntry_<0||static_cast<std::size_t>(animationViewerEntry_)>=chunk.entries.size())return;
 const auto&entry=chunk.entries[static_cast<std::size_t>(animationViewerEntry_)];
 if(!entry.valid||entry.type!=1||!entry.animation.decoded||entry.animation.frames.empty())return;
 const auto&animation=entry.animation;
 const std::size_t frameIndex=static_cast<std::size_t>(std::clamp(animationFrame_,0,static_cast<int>(animation.frames.size()-1U)));
 const auto&frame=animation.frames[frameIndex];
 const std::uint32_t modelEid=animation.isCrash3?frame.linkedModelEid:frame.modelEid;
 if(!Crash::isValidEid(modelEid)||!frame.verticesDecoded)return;
 if(boneRigModelEid_!=modelEid||boneRigAnimationEid_!=entry.eid){
  boneRigModelEid_=modelEid;boneRigAnimationEid_=entry.eid;boneRigBones_.clear();boneRigJoints_.clear();boneRigSelectedEndpoints_.clear();boneRigSelectedBones_.clear();boneRigSelectedBone_=-1;boneRigConnectSourceBone_=-1;boneRigConnectSourceEndpoint_=-1;boneRigRotateMode_=false;
  const auto dataDirectory=std::filesystem::current_path()/"data";
  const auto bonePath=dataDirectory/(Crash::eidToEName(entry.eid)+"-bones.txt");
  std::ifstream input(bonePath);
  std::string signature;unsigned version=0;std::uint32_t storedAnimation=0,storedModel=0;std::size_t boneCount=0;
  if(input>>signature>>version>>storedAnimation>>storedModel>>boneCount&&signature=="CRASHEDIT_BONES"&&(version==1U||version==2U||version==3U)&&storedAnimation==entry.eid&&storedModel==modelEid&&boneCount<=4096U){
   bool valid=true;std::vector<BoneRigBone>loaded;loaded.reserve(boneCount);
   for(std::size_t i=0;i<boneCount&&valid;++i){
    BoneRigBone bone;std::size_t vertexCount=0,rotationCount=0;
    if(!(input>>std::quoted(bone.name)>>bone.parentBone>>bone.pivotX>>bone.pivotY>>bone.pivotZ>>bone.pivotInitialized>>vertexCount)||vertexCount>65536U||bone.parentBone< -1||!std::isfinite(bone.pivotX)||!std::isfinite(bone.pivotY)||!std::isfinite(bone.pivotZ)){valid=false;break;}
    for(std::size_t v=0;v<vertexCount;++v){int index=-1;if(!(input>>index)||index<0||static_cast<std::size_t>(index)>=frame.vertices.size()){valid=false;break;}bone.vertices.push_back(index);}
    if(!valid||!(input>>rotationCount)||rotationCount>65536U){valid=false;break;}
    for(std::size_t r=0;r<rotationCount;++r){
     std::uint64_t key=0;std::array<float,3>rotation{};
     if(!(input>>key>>rotation[0]>>rotation[1]>>rotation[2])||(key>>32U)!=entry.eid||static_cast<std::uint32_t>(key)>=animation.frames.size()||!std::isfinite(rotation[0])||!std::isfinite(rotation[1])||!std::isfinite(rotation[2])){valid=false;break;}
     bone.frameRotations.emplace(key,rotation);
    }
    if(valid&&version>=2U){
     std::size_t restCount=0;
     if(!(input>>restCount)||restCount>65536U){valid=false;break;}
     for(std::size_t r=0;r<restCount&&valid;++r){
      std::uint64_t key=0;std::size_t count=0;std::array<std::int16_t,3>offsets{};
      if(!(input>>key>>count>>offsets[0]>>offsets[1]>>offsets[2])||(key>>32U)!=entry.eid||static_cast<std::uint32_t>(key)>=animation.frames.size()||count!=bone.vertices.size()){valid=false;break;}
      std::vector<Crash::NsfAnimationVertex>rest;rest.reserve(count);
      for(std::size_t v=0;v<count;++v){
       Crash::NsfAnimationVertex value;
       const int maximumRestCoordinate=animation.isCrash3?2040:255;
       if(!(input>>value.x>>value.y>>value.z)||value.x<0||value.x>maximumRestCoordinate||value.y<0||value.y>maximumRestCoordinate||value.z<0||value.z>maximumRestCoordinate){valid=false;break;}
       rest.push_back(value);
      }
      if(valid){bone.frameRestVertices.emplace(key,std::move(rest));bone.frameRestOffsets.emplace(key,offsets);}
     }
    }
    // Legacy v1/v2 parentBone values are prototype hierarchy metadata, not joints.
    bone.parentBone=-1;
    loaded.push_back(std::move(bone));
   }
   std::vector<BoneRigJoint>loadedJoints;
   if(valid&&version>=3U){
    std::size_t jointCount=0;if(!(input>>jointCount)||jointCount>16384U)valid=false;
    for(std::size_t ji=0;ji<jointCount&&valid;++ji){
     BoneRigJoint joint;if(!(input>>std::quoted(joint.name)>>joint.boneA>>joint.endpointA>>joint.boneB>>joint.endpointB)){valid=false;break;}
     if(joint.name.empty()||joint.boneA<0||joint.boneB<0||joint.boneA==joint.boneB||static_cast<std::size_t>(joint.boneA)>=loaded.size()||static_cast<std::size_t>(joint.boneB)>=loaded.size()||joint.endpointA<0||joint.endpointA>1||joint.endpointB<0||joint.endpointB>1){valid=false;break;}
     loadedJoints.push_back(std::move(joint));
    }
   }
   if(valid){
    std::vector<int>assignedVertices;
    for(std::size_t i=0;i<loaded.size();++i){
     const int parent=loaded[i].parentBone;
     if(parent>=static_cast<int>(loaded.size())||parent==static_cast<int>(i)){valid=false;break;}
     for(const int vertex:loaded[i].vertices){
      if(std::find(assignedVertices.begin(),assignedVertices.end(),vertex)!=assignedVertices.end()){valid=false;break;}
      assignedVertices.push_back(vertex);
     }
     int ancestor=parent;
     for(std::size_t depth=0;depth<loaded.size()&&ancestor>=0;++depth){
      if(ancestor==static_cast<int>(i)||static_cast<std::size_t>(ancestor)>=loaded.size()){valid=false;break;}
      ancestor=loaded[static_cast<std::size_t>(ancestor)].parentBone;
     }
     if(ancestor>=0)valid=false;
     if(!valid)break;
    }
   }
   if(valid){boneRigBones_=std::move(loaded);boneRigJoints_=std::move(loadedJoints);status_="Loaded editor bone rig: "+bonePath.filename().string();}
   else status_="Bone rig file is invalid; starting with an empty rig.";
  }
 }
 for(auto&bone:boneRigBones_)bone.vertices.erase(std::remove_if(bone.vertices.begin(),bone.vertices.end(),[&](int index){return index<0||static_cast<std::size_t>(index)>=frame.vertices.size();}),bone.vertices.end());
 if(boneRigSelectedBone_>=static_cast<int>(boneRigBones_.size()))boneRigSelectedBone_=-1;
 if(ImGuiWindow*properties=ImGui::FindWindowByName("Properties"))if(properties->DockNode)ImGui::SetNextWindowDockID(properties->DockNode->ID,ImGuiCond_FirstUseEver);
 if(!ImGui::Begin("Bone List",&boneRigWindowOpen_)){ImGui::End();return;}
 ImGui::PushTextWrapPos(ImGui::GetCursorPosX()+ImGui::GetContentRegionAvail().x);
 ImGui::Text("%s | %s",Crash::eidToEName(entry.eid).c_str(),Crash::eidToEName(modelEid).c_str());
 ImGui::TextDisabled("Editor-only vertex groups and named endpoint joints. Saved separately from the NSF.");
 const auto boneDataDirectory=std::filesystem::current_path()/"data";
 const auto boneFile=boneDataDirectory/(Crash::eidToEName(entry.eid)+"-bones.txt");
 if(ImGui::Button("Save Bones")){
  std::error_code ec;std::filesystem::create_directories(boneDataDirectory,ec);
  const std::filesystem::path temporaryBoneFile=boneFile.string()+".tmp";
  std::ofstream output(temporaryBoneFile,std::ios::trunc);
  bool saved=static_cast<bool>(output);
  if(saved){
   output<<"CRASHEDIT_BONES 3 "<<entry.eid<<" "<<modelEid<<" "<<boneRigBones_.size()<<"\n";
   for(const auto&savedBone:boneRigBones_){
    output<<std::quoted(savedBone.name)<<" "<<-1<<" "<<savedBone.pivotX<<" "<<savedBone.pivotY<<" "<<savedBone.pivotZ<<" "<<savedBone.pivotInitialized<<" "<<savedBone.vertices.size();
    for(const int vertex:savedBone.vertices)output<<" "<<vertex;
    output<<" "<<savedBone.frameRotations.size()<<"\n";
    for(const auto&[key,rotation]:savedBone.frameRotations)output<<key<<" "<<rotation[0]<<" "<<rotation[1]<<" "<<rotation[2]<<"\n";
    output<<savedBone.frameRestVertices.size()<<"\n";
    for(const auto&[key,rest]:savedBone.frameRestVertices){
     const auto offsetIt=savedBone.frameRestOffsets.find(key);
     const std::array<std::int16_t,3>offsets=offsetIt==savedBone.frameRestOffsets.end()?std::array<std::int16_t,3>{0,0,0}:offsetIt->second;
     output<<key<<" "<<rest.size()<<" "<<offsets[0]<<" "<<offsets[1]<<" "<<offsets[2];
     for(const auto&vertex:rest)output<<" "<<vertex.x<<" "<<vertex.y<<" "<<vertex.z;
     output<<"\n";
    }
   }
   output<<boneRigJoints_.size()<<"\n";
   for(const auto&joint:boneRigJoints_)output<<std::quoted(joint.name)<<" "<<joint.boneA<<" "<<joint.endpointA<<" "<<joint.boneB<<" "<<joint.endpointB<<"\n";
   output.flush();saved=static_cast<bool>(output);output.close();
  }
  if(saved){
#ifdef _WIN32
   saved=MoveFileExW(temporaryBoneFile.c_str(),boneFile.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
   std::error_code renameError;std::filesystem::rename(temporaryBoneFile,boneFile,renameError);saved=!renameError;
#endif
  }
  if(!saved){std::error_code cleanupError;std::filesystem::remove(temporaryBoneFile,cleanupError);}
  status_=saved?"Saved bone rig: "+boneFile.filename().string():"Could not save bone rig: "+boneFile.string();
 }
 ImGui::SameLine();
 if(ImGui::Button("Reload Bones")){
  boneRigAnimationEid_=0;boneRigModelEid_=0;status_="Bone rig will reload from its sidecar file.";
 }
 ImGui::TextDisabled("Sidecar: data/%s",boneFile.filename().string().c_str());
 ImGui::Separator();
  ImGui::TextDisabled("Use the viewport's Vertex Mode (V) to show and select vertices. Create a bone from the current vertex selection with Create From Selection.");
  ImGui::TextUnformatted("New Bone");ImGui::SetNextItemWidth(-1.0f);ImGui::InputText("##BoneName",boneRigName_,sizeof(boneRigName_));
 if(ImGui::Button("Create Empty Bone",ImVec2(-1.0f,0.0f))){
  std::string name=boneRigName_;if(name.empty())name="Bone "+std::to_string(boneRigBones_.size()+1U);
  boneRigBones_.push_back(BoneRigBone{name,{}});boneRigSelectedBone_=static_cast<int>(boneRigBones_.size()-1U);std::snprintf(boneRigName_,sizeof(boneRigName_),"Bone");
 }
 if(ImGui::Button("Create From Selection",ImVec2(-1.0f,0.0f))){
  if(animationSelectedVertices_.empty()){
   status_="Select one or more vertices in the viewport before creating a bone.";
  }else{
   BoneRigBone created;created.name=boneRigName_;if(created.name.empty())created.name="Bone "+std::to_string(boneRigBones_.size()+1U);
   double px=0.0,py=0.0,pz=0.0;std::size_t count=0;
   for(const int index:animationSelectedVertices_){
    if(index<0||static_cast<std::size_t>(index)>=frame.vertices.size()||std::find(created.vertices.begin(),created.vertices.end(),index)!=created.vertices.end())continue;
    for(auto&other:boneRigBones_){
     auto&members=other.vertices;const auto oldSize=members.size();
     members.erase(std::remove(members.begin(),members.end(),index),members.end());
     if(members.size()!=oldSize){other.frameRotations.clear();other.frameRestVertices.clear();other.frameRestOffsets.clear();}
    }
    created.vertices.push_back(index);
    const auto&vertex=frame.vertices[static_cast<std::size_t>(index)];px+=vertex.x;py+=vertex.y;pz+=vertex.z;++count;
   }
   if(count){
    created.pivotX=static_cast<float>(px/count);created.pivotY=static_cast<float>(py/count);created.pivotZ=static_cast<float>(pz/count);created.pivotInitialized=true;
    boneRigBones_.push_back(std::move(created));boneRigSelectedBone_=static_cast<int>(boneRigBones_.size()-1U);
    animationSelectedVertices_=boneRigBones_.back().vertices;animationSelectedVertex_=animationSelectedVertices_.front();animationShowVertices_=true;
    std::snprintf(boneRigName_,sizeof(boneRigName_),"Bone");
    status_="Created bone from "+std::to_string(count)+" selected vertices.";
   }else status_="The current vertex selection contains no valid vertices for this frame.";
  }
 }
 ImGui::Separator();ImGui::Text("Bones (%zu)",boneRigBones_.size());
 if(ImGui::BeginChild("BoneRigList",ImVec2(0.0f,130.0f),true)){
  for(std::size_t i=0;i<boneRigBones_.size();++i){
   ImGui::PushID(static_cast<int>(i));const auto&bone=boneRigBones_[i];const std::string label=bone.name+"  ("+std::to_string(bone.vertices.size())+" vertices)";   if(ImGui::Selectable(label.c_str(),boneRigSelectedBone_==static_cast<int>(i))){
    boneRigSelectedBone_=static_cast<int>(i);
   }
   ImGui::PopID();
  }
 }
 ImGui::EndChild();
 if(!boneRigJoints_.empty()){
  ImGui::Separator();ImGui::Text("Named Joints (%zu)",boneRigJoints_.size());
  for(std::size_t ji=0;ji<boneRigJoints_.size();++ji){ImGui::PushID(static_cast<int>(ji));auto&joint=boneRigJoints_[ji];char jointName[128]{};std::snprintf(jointName,sizeof(jointName),"%s",joint.name.c_str());ImGui::SetNextItemWidth(-1.0f);if(ImGui::InputText("##JointName",jointName,sizeof(jointName)))joint.name=jointName;ImGui::PopID();}
 }
 if(boneRigSelectedBone_>=0&&static_cast<std::size_t>(boneRigSelectedBone_)<boneRigBones_.size()){
  auto&bone=boneRigBones_[static_cast<std::size_t>(boneRigSelectedBone_)];
  ImGui::Separator();ImGui::Text("Selected Bone");
  char nameBuffer[128]{};
   std::snprintf(nameBuffer,sizeof(nameBuffer),"%s",bone.name.c_str());
   ImGui::SetNextItemWidth(-1.0f);
   if(ImGui::InputText("##RenameBone",nameBuffer,sizeof(nameBuffer)))bone.name=nameBuffer;
   ImGui::TextDisabled("Use endpoint context menus to create or disconnect named joints.");
   if(ImGui::Button("Assign Selected Vertices")){
   for(const int index:animationSelectedVertices_){
    if(index<0||static_cast<std::size_t>(index)>=frame.vertices.size())continue;
    for(std::size_t other=0;other<boneRigBones_.size();++other){
     if(other==static_cast<std::size_t>(boneRigSelectedBone_))continue;
     auto&otherBone=boneRigBones_[other];auto&members=otherBone.vertices;
     const auto oldSize=members.size();members.erase(std::remove(members.begin(),members.end(),index),members.end());
     if(members.size()!=oldSize){otherBone.frameRotations.clear();otherBone.frameRestVertices.clear();otherBone.frameRestOffsets.clear();}
    }
    if(std::find(bone.vertices.begin(),bone.vertices.end(),index)==bone.vertices.end()){
     bone.vertices.push_back(index);bone.frameRotations.clear();bone.frameRestVertices.clear();bone.frameRestOffsets.clear();
    }
   }
   if(!bone.pivotInitialized&&!bone.vertices.empty()){
    double px=0.0,py=0.0,pz=0.0;std::size_t count=0;
    for(const int index:bone.vertices)if(index>=0&&static_cast<std::size_t>(index)<frame.vertices.size()){
     const auto&v=frame.vertices[static_cast<std::size_t>(index)];px+=v.x;py+=v.y;pz+=v.z;++count;
    }
    if(count){bone.pivotX=static_cast<float>(px/count);bone.pivotY=static_cast<float>(py/count);bone.pivotZ=static_cast<float>(pz/count);bone.pivotInitialized=true;}
   }
  }
  ImGui::SameLine();
  if(ImGui::Button("Remove Selected")){
   const auto oldSize=bone.vertices.size();
   for(const int index:animationSelectedVertices_)bone.vertices.erase(std::remove(bone.vertices.begin(),bone.vertices.end(),index),bone.vertices.end());
   if(bone.vertices.size()!=oldSize){bone.frameRotations.clear();bone.frameRestVertices.clear();}
  }
  if(ImGui::Button("Select Bone Vertices")){
   animationSelectedVertices_.clear();for(const int index:bone.vertices)if(index>=0&&static_cast<std::size_t>(index)<frame.vertices.size())animationSelectedVertices_.push_back(index);
   animationSelectedVertex_=animationSelectedVertices_.empty()?-1:animationSelectedVertices_.front();animationShowVertices_=true;
   animationPlaying_=false;animationPlaybackFrame_=static_cast<double>(frameIndex);animationFrame_=static_cast<int>(frameIndex);
  }
  ImGui::SameLine();
  
  ImGui::SameLine();
  if(ImGui::Button(boneRigLocalSpace_?"Local":"World"))boneRigLocalSpace_=!boneRigLocalSpace_;
  float editablePivot[3]={bone.pivotX,bone.pivotY,bone.pivotZ};
  if(ImGui::InputFloat3("Pivot (raw vertex X/Y/Z)",editablePivot,"%.3f")){
   if(std::isfinite(editablePivot[0])&&std::isfinite(editablePivot[1])&&std::isfinite(editablePivot[2])){
    bone.pivotX=editablePivot[0];bone.pivotY=editablePivot[1];bone.pivotZ=editablePivot[2];bone.pivotInitialized=true;
    bone.frameRotations.clear();bone.frameRestVertices.clear();
   }
  }
  ImGui::Checkbox("Use bone pivot for Move / Scale gizmos", &boneRigUsePivot_);
  if(!bone.vertices.empty()&&ImGui::Button("Set Pivot From Assigned Vertices")){
   double px=0.0,py=0.0,pz=0.0;std::size_t count=0;
   for(const int index:bone.vertices)if(index>=0&&static_cast<std::size_t>(index)<frame.vertices.size()){
    const auto&v=frame.vertices[static_cast<std::size_t>(index)];px+=v.x;py+=v.y;pz+=v.z;++count;
   }
   if(count){bone.pivotX=static_cast<float>(px/count);bone.pivotY=static_cast<float>(py/count);bone.pivotZ=static_cast<float>(pz/count);bone.pivotInitialized=true;bone.frameRotations.clear();bone.frameRestVertices.clear();}
  }
  ImGui::TextDisabled("In Bone mode, select only Head/Tail points. Ctrl-click removes a point; selecting both endpoints highlights and edits the whole segment. Right-click a point to connect or disconnect a named joint. Shift-drag orbits; middle-drag always orbits.");
  ImGui::TextDisabled("The viewport Rotate tool works on selected vertices with or without bones. Rotation edits the current frame; bones remain editor-only.");
  ImGui::Text("Assigned vertex indices");
  if(ImGui::BeginChild("BoneRigMembers",ImVec2(0.0f,90.0f),true)){if(bone.vertices.empty())ImGui::TextDisabled("No vertices assigned.");else{std::string members;for(std::size_t i=0;i<bone.vertices.size();++i){if(i)members+=", ";members+=std::to_string(bone.vertices[i]);}ImGui::TextWrapped("%s",members.c_str());}}
  ImGui::EndChild();
  if(ImGui::Button("Delete Bone")){const int removed=boneRigSelectedBone_;boneRigBones_.erase(boneRigBones_.begin()+removed);for(auto&other:boneRigBones_){if(other.parentBone==removed)other.parentBone=-1;else if(other.parentBone>removed)--other.parentBone;}boneRigJoints_.erase(std::remove_if(boneRigJoints_.begin(),boneRigJoints_.end(),[&](const BoneRigJoint&j){return j.boneA==removed||j.boneB==removed;}),boneRigJoints_.end());for(auto&j:boneRigJoints_){if(j.boneA>removed)--j.boneA;if(j.boneB>removed)--j.boneB;}boneRigSelectedEndpoints_.erase(std::remove_if(boneRigSelectedEndpoints_.begin(),boneRigSelectedEndpoints_.end(),[&](const auto&p){return p.first==removed;}),boneRigSelectedEndpoints_.end());for(auto&p:boneRigSelectedEndpoints_)if(p.first>removed)--p.first;boneRigSelectedBone_=boneRigBones_.empty()?-1:std::min(removed,static_cast<int>(boneRigBones_.size()-1U));boneRigSelectedBones_.clear();boneRigRotateMode_=false;}
 }else ImGui::TextDisabled("Create a bone, select vertices in the viewport, then assign them here.");
 ImGui::PopTextWrapPos();ImGui::End();
}

void EditorUI::drawModelEditor(){
 if(!nsfValid_||selectedChunk_<0||static_cast<std::size_t>(selectedChunk_)>=nsf_.chunks().size())return;
 const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
 if(chunk.type!=0||selectedEntry_<0||static_cast<std::size_t>(selectedEntry_)>=chunk.entries.size())return;
 const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
 if(!entry.valid||entry.type!=2||!entry.model.decoded)return;
 if(ImGuiWindow* properties=ImGui::FindWindowByName("Properties"))
  if(properties->DockNode)ImGui::SetNextWindowDockID(properties->DockNode->ID,ImGuiCond_FirstUseEver);
 ImGui::Begin("Model Editor");
 ImGui::PushTextWrapPos(ImGui::GetCursorPosX()+ImGui::GetContentRegionAvail().x);
 const auto&model=entry.model;
 auto labeledInt=[&](const char*label,const char*id,int&value,float width=180.0f){ImGui::TextUnformatted(label);ImGui::SameLine();ImGui::SetNextItemWidth(width);return ImGui::InputInt(id,&value);};
 ImGui::Text("%s | %zu vertices | %zu triangles",Crash::eidToEName(entry.eid).c_str(),model.vertexCount,model.triangles.size());
 if(!model.error.empty())ImGui::TextColored(ImVec4(1.0f,.45f,.35f,1.0f),"%s",model.error.c_str());
 if(!model.polygonError.empty())ImGui::TextColored(ImVec4(1.0f,.65f,.30f,1.0f),"%s",model.polygonError.c_str());
 if(ImGui::BeginTabBar("ModelEditorTabs")){
  if(ImGui::BeginTabItem("General")){
   int scaleX=model.scaleX,scaleY=model.scaleY,scaleZ=model.scaleZ;
   if(labeledInt("Scale X","##ScaleX",scaleX))nsf_.setModelScale(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),0,scaleX);
   if(labeledInt("Scale Y","##ScaleY",scaleY))nsf_.setModelScale(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),1,scaleY);
   if(labeledInt("Scale Z","##ScaleZ",scaleZ))nsf_.setModelScale(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),2,scaleZ);
   ImGui::Separator();ImGui::Text("Texture page references");
   for(std::size_t i=0;i<model.texturePageEids.size();++i){
    std::uint32_t eid=model.texturePageEids[i];ImGui::PushID(static_cast<int>(i));
    ImGui::Text("TPAG %zu",i);ImGui::SameLine();ImGui::SetNextItemWidth(180.0f);
    if(ImGui::InputScalar("##TPAGEID",ImGuiDataType_U32,&eid,nullptr,nullptr,"%08X",ImGuiInputTextFlags_CharsHexadecimal))nsf_.setModelTexturePageEid(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),i,eid);
    ImGui::SameLine();ImGui::TextDisabled("%s",Crash::eidToEName(eid).c_str());
    bool pageResolved=false;
    for(std::size_t textureChunk=0;textureChunk<nsf_.chunks().size();++textureChunk){const auto&candidate=nsf_.chunks()[textureChunk];if(candidate.type==1&&static_cast<std::uint32_t>(candidate.chunkId)==eid){pageResolved=true;break;}}
    ImGui::SameLine();if(pageResolved)ImGui::TextDisabled("Resolved");else ImGui::TextColored(ImVec4(1.0f,.55f,.35f,1.0f),"Missing page");
    ImGui::PopID();
   }
   ImGui::TextDisabled("Compressed positions: %zu | Special vertices: %u",model.positions.size(),model.specialVertexCount);
   ImGui::EndTabItem();
  }
  if(ImGui::BeginTabItem("Polygons")){
   ImGui::Text("Polygon words: %u | Reconstructed triangles: %zu | Header polygon count: %u",model.polygonWordCount,model.triangles.size(),model.polygonCount);
   static int triangleIndex=0;triangleIndex=std::clamp(triangleIndex,0,model.triangles.empty()?0:static_cast<int>(model.triangles.size()-1U));
   if(!model.triangles.empty()){
    ImGui::TextUnformatted("Triangle");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##Triangle",&triangleIndex,0,static_cast<int>(model.triangles.size()-1U));
    const auto tri=model.triangles[static_cast<std::size_t>(triangleIndex)];
    ImGui::Text("Vertices: %d, %d, %d",tri.a,tri.b,tri.c);
    ImGui::Text("Corner colors: %u, %u, %u",tri.colorA,tri.colorB,tri.colorC);
    int colorA=tri.colorA,colorB=tri.colorB,colorC=tri.colorC;
    if(labeledInt("Color A index","##ColorAIndex",colorA)){colorA=std::clamp(colorA,0,127);nsf_.setModelTriangleColorIndex(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(triangleIndex),0,static_cast<std::uint8_t>(colorA));}
    if(labeledInt("Color B index","##ColorBIndex",colorB)){colorB=std::clamp(colorB,0,127);nsf_.setModelTriangleColorIndex(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(triangleIndex),1,static_cast<std::uint8_t>(colorB));}
    if(labeledInt("Color C index","##ColorCIndex",colorC)){colorC=std::clamp(colorC,0,127);nsf_.setModelTriangleColorIndex(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(triangleIndex),2,static_cast<std::uint8_t>(colorC));}
    ImGui::Text("Command word: %zu | Raw: %08X",tri.commandWordIndex,model.polygonWords[tri.commandWordIndex]);
    int texture=tri.textureIndex;bool animated=tri.animated;
    if(labeledInt("Texture reference","##TextureReference",texture)){texture=std::clamp(texture,0,255);nsf_.setModelTriangleTexture(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(triangleIndex),static_cast<std::uint8_t>(texture),animated);}
    ImGui::TextUnformatted("Animated texture");ImGui::SameLine();if(ImGui::Checkbox("##AnimatedTexture",&animated))nsf_.setModelTriangleTexture(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(triangleIndex),tri.textureIndex,animated);
   }
   ImGui::Separator();ImGui::Text("Raw command stream");
   static int rawWordIndex=0;rawWordIndex=std::clamp(rawWordIndex,0,model.polygonWords.empty()?0:static_cast<int>(model.polygonWords.size()-1U));
   if(!model.polygonWords.empty()){ImGui::TextUnformatted("Raw word index");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##RawWordIndex",&rawWordIndex,0,static_cast<int>(model.polygonWords.size()-1U));ImGui::Text("Word %d: %08X",rawWordIndex,model.polygonWords[static_cast<std::size_t>(rawWordIndex)]);}
   if(ImGui::BeginTable("ModelRawPolygonWords",2,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit,ImVec2(0,220))){
    ImGui::TableSetupColumn("Word");ImGui::TableSetupColumn("Raw value");ImGui::TableHeadersRow();
    const std::size_t count=std::min<std::size_t>(model.polygonWords.size(),256U);
    for(std::size_t i=0;i<count;++i){ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",i);ImGui::TableSetColumnIndex(1);ImGui::Text("%08X",model.polygonWords[i]);}
    ImGui::EndTable();
   }
   ImGui::EndTabItem();
  }
  if(ImGui::BeginTabItem("Colors")){
   static int colorIndex=0;colorIndex=std::clamp(colorIndex,0,model.colors.empty()?0:static_cast<int>(model.colors.size()-1U));
   if(!model.colors.empty()){
    ImGui::TextUnformatted("Color record");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##ColorRecordSlider",&colorIndex,0,static_cast<int>(model.colors.size()-1U));
    auto color=model.colors[static_cast<std::size_t>(colorIndex)];float rgb[3]={color.r/255.0f,color.g/255.0f,color.b/255.0f};
    ImGui::TextUnformatted("RGB");ImGui::SameLine();if(ImGui::ColorEdit3("##RGB",rgb)){color.r=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[0]*255.0f)),0,255));color.g=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[1]*255.0f)),0,255));color.b=static_cast<std::uint8_t>(std::clamp(static_cast<int>(std::lround(rgb[2]*255.0f)),0,255));nsf_.setModelColor(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(colorIndex),color);}
    int extra=color.extra;if(labeledInt("Extra","##ColorExtra",extra)){color.extra=static_cast<std::uint8_t>(std::clamp(extra,0,255));nsf_.setModelColor(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(colorIndex),color);}
   }
   ImGui::Text("Color records: %zu",model.colors.size());ImGui::EndTabItem();
  }
  if(ImGui::BeginTabItem("Textures")){
   static int textureIndex=0;textureIndex=std::clamp(textureIndex,0,model.textures.empty()?0:static_cast<int>(model.textures.size()-1U));
   if(!model.textures.empty()){
    ImGui::TextUnformatted("Texture descriptor");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##TextureDescriptorSlider",&textureIndex,0,static_cast<int>(model.textures.size()-1U));
    auto texture=model.textures[static_cast<std::size_t>(textureIndex)];
    auto byteInput=[&](const char*label,std::uint8_t&value){int v=value;ImGui::TextUnformatted(label);ImGui::SameLine();ImGui::SetNextItemWidth(110.0f);ImGui::PushID(label);const bool changed=ImGui::InputInt("##Value",&v);ImGui::PopID();if(changed){value=static_cast<std::uint8_t>(std::clamp(v,0,255));return true;}return false;};
    bool changed=false;
    changed|=byteInput("U1",texture.u1);changed|=byteInput("V1",texture.v1);changed|=byteInput("U2",texture.u2);changed|=byteInput("V2",texture.v2);
    changed|=byteInput("U3",texture.u3);changed|=byteInput("V3",texture.v3);changed|=byteInput("U4",texture.u4);changed|=byteInput("V4",texture.v4);
    changed|=byteInput("CLUT X",texture.clutX);changed|=byteInput("CLUT Y1",texture.clutY1);changed|=byteInput("CLUT Y2",texture.clutY2);
    changed|=byteInput("Color mode",texture.colorMode);changed|=byteInput("Blend mode",texture.blendMode);changed|=byteInput("Segment",texture.segment);changed|=byteInput("TPAG slot",texture.page);
    if(changed&&!nsf_.setModelTexture(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(textureIndex),texture))ImGui::TextColored(ImVec4(1,.4f,.3f,1),"Descriptor values exceed supported bit ranges.");
   }
   ImGui::Text("Texture descriptors: %zu",model.textures.size());ImGui::EndTabItem();
  }
  if(ImGui::BeginTabItem("Extended Textures")){
   static int extendedIndex=0;extendedIndex=std::clamp(extendedIndex,0,model.extendedTextureWords.empty()?0:static_cast<int>(model.extendedTextureWords.size()-1U));
   if(!model.extendedTextureWords.empty()){
    ImGui::TextUnformatted("Extended texture record");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##ExtendedTextureRecordSlider",&extendedIndex,0,static_cast<int>(model.extendedTextureWords.size()-1U));
    std::uint32_t raw=model.extendedTextureWords[static_cast<std::size_t>(extendedIndex)];
    ImGui::TextUnformatted("Raw word");ImGui::SameLine();ImGui::SetNextItemWidth(180.0f);if(ImGui::InputScalar("##RawWord",ImGuiDataType_U32,&raw,nullptr,nullptr,"%08X",ImGuiInputTextFlags_CharsHexadecimal))nsf_.setModelExtendedTextureWord(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(extendedIndex),raw);
    auto record=model.extendedTextures[static_cast<std::size_t>(extendedIndex)];
    ImGui::Text("Offset: %u | %s",record.offset,record.isLod?"LOD selectors":"Flipbook sequence");
    bool changed=false;int offset=record.offset;bool isLod=record.isLod;
    if(labeledInt("Texture offset","##TextureOffset",offset)){offset=std::clamp(offset,0,2047);raw=(raw&~0x7ffU)|static_cast<std::uint32_t>(offset);changed=true;}
    ImGui::TextUnformatted("LOD selector record");ImGui::SameLine();if(ImGui::Checkbox("##LodSelectorRecord",&isLod)){raw=isLod?(raw|0x80000000U):(raw&~0x80000000U);changed=true;}
    static int previewLodLevel=0;
    if(isLod){
     ImGui::TextUnformatted("LOD level");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##LodLevel",&previewLodLevel,0,7);
     int lodSelector=static_cast<int>((raw>>(29U-static_cast<unsigned>(previewLodLevel)*2U))&3U);
     if(labeledInt("LOD selection","##LodSelection",lodSelector,110.0f)){lodSelector=std::clamp(lodSelector,0,3);const unsigned shift=29U-static_cast<unsigned>(previewLodLevel)*2U;raw=(raw&~(3U<<shift))|(static_cast<std::uint32_t>(lodSelector)<<shift);changed=true;}
     for(std::size_t level=0;level<8U;++level)ImGui::Text("LOD %zu: %u",level,record.lod[level]);
    }else{
     bool leap=record.leap;int mask=record.mask,delay=record.delay,latency=record.latency;
     ImGui::TextUnformatted("Leap to following record");ImGui::SameLine();if(ImGui::Checkbox("##LeapToFollowingRecord",&leap)){raw=(raw&~(1U<<11U))|(leap?(1U<<11U):0U);changed=true;}
     if(labeledInt("Frame mask","##FrameMask",mask,110.0f)){mask=std::clamp(mask,0,127);raw=(raw&~(0x7fU<<12U))|(static_cast<std::uint32_t>(mask)<<12U);changed=true;}
     if(labeledInt("Delay","##Delay",delay,110.0f)){delay=std::clamp(delay,0,127);raw=(raw&~(0x7fU<<19U))|(static_cast<std::uint32_t>(delay)<<19U);changed=true;}
     if(labeledInt("Latency","##Latency",latency,110.0f)){latency=std::clamp(latency,0,31);raw=(raw&~(0x1fU<<26U))|(static_cast<std::uint32_t>(latency)<<26U);changed=true;}
    }
    if(changed)nsf_.setModelExtendedTextureWord(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(extendedIndex),raw);
    const int animatedFaceCount=static_cast<int>(std::count_if(model.triangles.begin(),model.triangles.end(),[&](const auto&tri){return tri.animated&&tri.textureIndex==static_cast<std::uint8_t>(extendedIndex);}));
    ImGui::Text("Animated faces using this record: %d",animatedFaceCount);
    static int previewFrame=0;ImGui::TextUnformatted("Preview clock (30 Hz)");ImGui::SameLine();ImGui::SetNextItemWidth(220.0f);ImGui::SliderInt("##PreviewClock",&previewFrame,0,255);
    bool previewValid=true;const int previewDescriptor=Crash::resolveNsfModelTextureIndex(model,static_cast<std::uint8_t>(extendedIndex),true,static_cast<std::uint32_t>(previewFrame),previewValid,static_cast<std::uint8_t>(previewLodLevel));
    if(previewValid&&previewDescriptor>=0&&static_cast<std::size_t>(previewDescriptor)<model.textures.size()){
     const auto&previewTexture=model.textures[static_cast<std::size_t>(previewDescriptor)];
     ImGui::Text("Resolved descriptor: %d | TPAG slot: %u",previewDescriptor,static_cast<unsigned>(previewTexture.page));
     if(previewTexture.page<model.texturePageEids.size())ImGui::TextDisabled("Texture page: %s (%08X)",Crash::eidToEName(model.texturePageEids[previewTexture.page]).c_str(),model.texturePageEids[previewTexture.page]);
    }else ImGui::TextDisabled("This clock position resolves to no valid texture descriptor.");
    ImGui::Separator();ImGui::Text("Sequence samples");
    if(ImGui::BeginTable("ExtendedTextureSequence",3,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_SizingFixedFit)){
     ImGui::TableSetupColumn("30 Hz tick");ImGui::TableSetupColumn("Descriptor");ImGui::TableSetupColumn("TPAG slot");ImGui::TableHeadersRow();
     for(int tick=0;tick<16;++tick){
      bool valid=true;const int descriptor=Crash::resolveNsfModelTextureIndex(model,static_cast<std::uint8_t>(extendedIndex),true,static_cast<std::uint32_t>(tick*(static_cast<int>(record.latency)+1)),valid,static_cast<std::uint8_t>(previewLodLevel));
      ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%d",tick);
      ImGui::TableSetColumnIndex(1);if(valid&&descriptor>=0&&static_cast<std::size_t>(descriptor)<model.textures.size())ImGui::Text("%d",descriptor);else ImGui::TextDisabled("—");
      ImGui::TableSetColumnIndex(2);if(valid&&descriptor>=0&&static_cast<std::size_t>(descriptor)<model.textures.size())ImGui::Text("%u",static_cast<unsigned>(model.textures[static_cast<std::size_t>(descriptor)].page));else ImGui::TextDisabled("—");
     }
     ImGui::EndTable();
    }
   }
   ImGui::Text("Extended records: %zu",model.extendedTextureWords.size());ImGui::EndTabItem();
  }
  if(model.compressed&&ImGui::BeginTabItem("Positions")){
   ImGui::Text("Compressed position records: %zu",model.positions.size());
   if(ImGui::BeginTable("ModelPositions",7,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_ScrollY|ImGuiTableFlags_SizingFixedFit,ImVec2(0,240))){
    ImGui::TableSetupColumn("#");ImGui::TableSetupColumn("X");ImGui::TableSetupColumn("Z");ImGui::TableSetupColumn("Y");ImGui::TableSetupColumn("X bits");ImGui::TableSetupColumn("Z bits");ImGui::TableSetupColumn("Y bits");ImGui::TableHeadersRow();
    for(std::size_t i=0;i<model.positions.size();++i){const auto&p=model.positions[i];ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::Text("%zu",i);ImGui::TableSetColumnIndex(1);ImGui::Text("%u",p.x);ImGui::TableSetColumnIndex(2);ImGui::Text("%u",p.z);ImGui::TableSetColumnIndex(3);ImGui::Text("%u",p.y);ImGui::TableSetColumnIndex(4);ImGui::Text("%u",p.xBits);ImGui::TableSetColumnIndex(5);ImGui::Text("%u",p.zBits);ImGui::TableSetColumnIndex(6);ImGui::Text("%u",p.yBits);}
    ImGui::EndTable();
   }
   ImGui::EndTabItem();
  }
  ImGui::EndTabBar();
 }
 ImGui::PopTextWrapPos();
 ImGui::End();
}


static std::vector<std::vector<std::int32_t>> cameraListRows(const Crash::NsfEntityProperty*property){
 std::vector<std::vector<std::int32_t>>rows;if(!property||!property->valid)return rows;
 if(property->rowValueCounts.empty()){if(!property->intValues.empty())rows.push_back(property->intValues);return rows;}
 rows.reserve(property->rowValueCounts.size());std::size_t offset=0;
 for(const auto count:property->rowValueCounts){std::vector<std::int32_t>row;const std::size_t available=offset<property->intValues.size()?property->intValues.size()-offset:0U;const std::size_t take=std::min<std::size_t>(count,available);row.insert(row.end(),property->intValues.begin()+static_cast<std::ptrdiff_t>(offset),property->intValues.begin()+static_cast<std::ptrdiff_t>(offset+take));rows.push_back(std::move(row));offset+=count;}
 return rows;
}
static std::int16_t cameraListMeta(const Crash::NsfEntityProperty*property,std::size_t row){return property&&property->hasMetaValues&&row<property->metaValues.size()?property->metaValues[row]:0;}
static std::string formatCameraListRowText(const Crash::NsfEntityProperty*property,std::size_t row,bool drawlist){
 const auto rows=cameraListRows(property);if(row>=rows.size())return {};std::ostringstream out;
 for(const auto value:rows[row]){const auto raw=static_cast<std::uint32_t>(value);if(drawlist)out<<((raw>>8U)&0xffffU);else if(Crash::isValidEid(raw))out<<Crash::eidToEName(raw);else out<<"0x"<<std::hex<<std::uppercase<<std::setw(8)<<std::setfill('0')<<raw<<std::dec;out<<'\n';}
 return out.str();
}
static const Crash::NsfEntityProperty* findCameraProperty(const Crash::NsfEntity&entity,std::uint16_t id){
 const auto it=std::find_if(entity.properties.begin(),entity.properties.end(),[&](const auto&p){return static_cast<std::uint16_t>(p.id)==id;});
 return it==entity.properties.end()?nullptr:&*it;
}

void EditorUI::drawCameraExtrasSelector(){
 if(!nsfValid_||selectedChunk_<0||static_cast<std::size_t>(selectedChunk_)>=nsf_.chunks().size()||selectedChunk_!=viewerChunk_||selectedEntry_!=viewerEntry_){cameraExtrasOpen_=false;return;}
 const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];if(chunk.type!=0U||selectedEntry_<0||static_cast<std::size_t>(selectedEntry_)>=chunk.entries.size()){cameraExtrasOpen_=false;return;}
 const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];if(!entry.valid||entry.type!=7U||!entry.zone.decoded||selectedEntity_<0||static_cast<std::size_t>(selectedEntity_)>=entry.zone.entities.size()){cameraExtrasOpen_=false;return;}
 const auto&entity=entry.zone.entities[static_cast<std::size_t>(selectedEntity_)];if(!entity.hasCameraIndex||!entity.hasCameraSubIndex){cameraExtrasOpen_=false;return;}
 const auto cameraExtrasPropertyName=[](std::uint16_t id)->const char*{
  switch(id){
   case 0x0119U:return "Camera panning (lead)";
   case 0x0131U:return "Camera field 0x131 (unknown)";
   case 0x016eU:return "Camera field 0x16E (unknown)";
   case 0x0183U:return "Camera field 0x183 (unknown)";
   case 0x01aaU:return "Camera field 0x1AA (unknown)";
   case 0x0185U:return "Camera flags (partial evidence)";
   case 0x0186U:return "Camera water settings (unverified)";
   case 0x01b5U:return "Camera particles 1 (unverified)";
   case 0x01b6U:return "Camera particles 2 (unverified)";
   case 0x01b7U:return "Camera field 0x1B7 (unknown)";
   case 0x01b8U:return "Camera FX control (unverified)";
   case 0x01deU:return "Camera fog distance (unverified)";
   case 0x01f9U:return "Camera field 0x1F9 (unknown)";
   case 0x01faU:return "Camera backgrounds (unverified)";
   case 0x0252U:return "Camera field 0x252 (unknown)";
   case 0x0254U:return "Camera field 0x254 (unknown)";
   default:return entityPropertyName(id);
  }
 };
 const auto cameraExtrasResearchNote=[](std::uint16_t id)->const char*{
  switch(id){
   case 0x0119U:return "Existing label: Camera panning. Its exact Extras payload and relationship to the already-supported Camera path controls are not established.";
   case 0x0162U:return "Existing label only. The field's meaning and individual values remain unknown.";
   case 0x016dU:return "Existing label: Camera setting. Valid modes and value meanings remain unknown.";
   case 0x0185U:return "PARTIAL SCRIPT EVIDENCE: DistanceFog/DistanceUnfog scripts set and clear bit 0x20; NoDarkness clears bit 0x04. WaterFXScript also modifies mask 0x0B, whose individual bit meanings are not decoded. Other bits and the full flag meaning remain unknown.";
   case 0x0186U:return "UNVERIFIED LEAD: previously labelled Water settings. The payload structure and value meanings have not been established; do not infer them from the WaterFXScript flag operation.";
   case 0x01b5U:case 0x01b6U:return "UNVERIFIED LEAD: particle-related label only. The stored rows and individual values have not yet been mapped to particle parameters.";
   case 0x01b8U:return "UNVERIFIED LEAD: FX control label only. Modes, flags, and relationships to other effects remain unknown.";
   case 0x01deU:return "UNVERIFIED LEAD: fog-distance label only. Encoding, units, thresholds, and relationship to flag 0x185 are not established.";
   case 0x01faU:return "UNVERIFIED LEAD: backgrounds label only. Color format, channel order, record layout, and relationship to Zone data are not established.";
   case 0x0198U:return "Existing label: event sender. Record structure and event/target semantics still need confirmation.";
   case 0x01a8U:return "Existing label: transitions. Record structure and individual transition values still need confirmation.";
   case 0x027fU:return "Existing label: scenery updates. Record structure and referenced resources still need confirmation.";
   case 0x0297U:return "Existing label: mirrors. Modes and rendering behavior still need confirmation.";
   case 0x02aaU:return "Existing label: stars. Record structure and individual values still need confirmation.";
   default:return "No field-level meaning has been confirmed yet. Treat the decoded/raw data below as authoritative; names are research leads, not a decoded specification.";
  }
 };
 static float slideProgress=0.0f;static int lastChunk=-1,lastEntry=-1,lastEntity=-1,selectedProperty=-1;
 static int addPropertyId=0,addRawType=0,addElementSize=0,addRowCount=0,rawBufferChunk=-1,rawBufferEntry=-1,rawBufferEntity=-1,rawBufferProperty=-1,rawTypeDraft=0,rawSizeDraft=0,rawRowsDraft=0;static std::array<char,32768> rawHexBuffer{};
 if(lastChunk!=selectedChunk_||lastEntry!=selectedEntry_||lastEntity!=selectedEntity_){lastChunk=selectedChunk_;lastEntry=selectedEntry_;lastEntity=selectedEntity_;selectedProperty=entity.properties.empty()?-1:0;rawBufferProperty=-1;}
 slideProgress=ImLerp(slideProgress,cameraExtrasOpen_?1.0f:0.0f,std::clamp(ImGui::GetIO().DeltaTime*14.0f,0.0f,1.0f));if(!cameraExtrasOpen_&&slideProgress<0.01f)return;
 const ImVec2 viewerPos=ImGui::GetWindowPos(),contentMin=ImGui::GetWindowContentRegionMin(),contentMax=ImGui::GetWindowContentRegionMax();
 const float contentWidth=std::max(1.0f,contentMax.x-contentMin.x),contentHeight=std::max(1.0f,contentMax.y-contentMin.y);
 const float panelWidth=contentWidth,panelHeight=std::max(1.0f,std::min(std::max(1.0f,contentHeight-8.0f),std::clamp(contentHeight*0.58f,320.0f,560.0f)));
 const ImVec2 panelPos(viewerPos.x+contentMin.x,viewerPos.y+contentMax.y-panelHeight+(1.0f-slideProgress)*panelHeight),savedCursor=ImGui::GetCursorScreenPos();
 ImGui::SetCursorScreenPos(panelPos);ImGui::Dummy(ImVec2(panelWidth,panelHeight));ImGui::SetCursorScreenPos(panelPos);ImGui::SetNextWindowBgAlpha(0.98f);ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,5.0f);ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize,1.0f);ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(0.075f,0.085f,0.105f,0.98f));
 if(!ImGui::BeginChild("CameraExtrasOverlay",ImVec2(panelWidth,panelHeight),true,ImGuiWindowFlags_NoSavedSettings)){ImGui::EndChild();ImGui::PopStyleColor();ImGui::PopStyleVar(2);ImGui::SetCursorScreenPos(savedCursor);ImGui::Dummy(ImVec2(1,1));return;}
 ImGui::TextUnformatted("Camera Extras");ImGui::SameLine();ImGui::SetCursorPosX(ImGui::GetWindowWidth()-ImGui::CalcTextSize("Close").x-ImGui::GetStyle().FramePadding.x*2.0f-8.0f);if(ImGui::SmallButton("Close"))cameraExtrasOpen_=false;
 ImGui::TextDisabled("Camera %d / %d  ·  %zu properties",entity.cameraIndex,entity.cameraSubIndex,entity.properties.size());ImGui::Separator();
 const float listWidth=std::clamp(panelWidth*0.30f,210.0f,300.0f);bool structureChanged=false;
 if(ImGui::BeginChild("CameraExtrasPropertyList",ImVec2(listWidth,0),true)){
  ImGui::Text("Properties (%zu)",entity.properties.size());if(entity.properties.empty())ImGui::TextDisabled("No Extra properties are present.");
  for(std::size_t i=0;i<entity.properties.size();++i){const auto&p=entity.properties[i];char label[128];const auto propertyId=static_cast<std::uint16_t>(p.id);std::snprintf(label,sizeof(label),"%s  ·  0x%04X",cameraExtrasPropertyName(propertyId),static_cast<unsigned>(propertyId));ImGui::PushID(static_cast<int>(i));if(ImGui::Selectable(label,selectedProperty==static_cast<int>(i),ImGuiSelectableFlags_SpanAvailWidth))selectedProperty=static_cast<int>(i);ImGui::PopID();}
  ImGui::Separator();if(ImGui::CollapsingHeader("Add property")){ImGui::TextDisabled("Create an empty property record.");ImGui::SetNextItemWidth(92);ImGui::InputInt("ID (decimal)",&addPropertyId,1,16);ImGui::SetNextItemWidth(92);ImGui::InputInt("Raw type",&addRawType,1,4);ImGui::SetNextItemWidth(92);ImGui::InputInt("Element bytes",&addElementSize,1,4);ImGui::SetNextItemWidth(92);ImGui::InputInt("Rows",&addRowCount,1,4);
  addPropertyId=std::clamp(addPropertyId,0,65535);addRawType=std::clamp(addRawType,0,127);addElementSize=std::clamp(addElementSize,0,255);addRowCount=std::clamp(addRowCount,0,32767);
  if(ImGui::Button("Create property",ImVec2(-1,0))){if(nsf_.addCameraEntityProperty(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),static_cast<std::uint16_t>(addPropertyId),static_cast<std::uint8_t>(addRawType),static_cast<std::uint8_t>(addElementSize),static_cast<std::int16_t>(addRowCount))){selectedProperty=static_cast<int>(entity.properties.size());structureChanged=true;entityDataChanged_=true;}else Diagnostics::log(DiagnosticLevel::Warning,"Camera Extras: property add failed (duplicate ID or invalid archive layout).");} }
  if(selectedProperty>=0&&static_cast<std::size_t>(selectedProperty)<entity.properties.size()){
   if(ImGui::Button("Remove selected property",ImVec2(-1,0)))ImGui::OpenPopup("Confirm Camera property removal");
   if(ImGui::BeginPopupModal("Confirm Camera property removal",nullptr,ImGuiWindowFlags_AlwaysAutoResize)){ImGui::Text("Remove property 0x%04X?",static_cast<unsigned>(static_cast<std::uint16_t>(entity.properties[static_cast<std::size_t>(selectedProperty)].id)));ImGui::TextWrapped("The property record and payload will be removed from this Camera entity.");
    if(ImGui::Button("Remove",ImVec2(100,0))){if(nsf_.removeCameraEntityProperty(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),static_cast<std::size_t>(selectedProperty))){selectedProperty=-1;structureChanged=true;entityDataChanged_=true;}else Diagnostics::log(DiagnosticLevel::Error,"Camera Extras: selected property could not be removed safely.");ImGui::CloseCurrentPopup();}
    ImGui::SameLine();if(ImGui::Button("Cancel",ImVec2(100,0)))ImGui::CloseCurrentPopup();ImGui::EndPopup();}
  }
 }
 ImGui::EndChild();if(structureChanged){ImGui::EndChild();ImGui::PopStyleColor();ImGui::PopStyleVar(2);ImGui::SetCursorScreenPos(savedCursor);ImGui::Dummy(ImVec2(1,1));return;}ImGui::SameLine();
 if(ImGui::BeginChild("CameraExtrasPropertyDetails",ImVec2(0,0),true)){
  if(selectedProperty<0||static_cast<std::size_t>(selectedProperty)>=entity.properties.size())ImGui::TextDisabled("Select a property to inspect or add data.");
  else{const auto&p=entity.properties[static_cast<std::size_t>(selectedProperty)];const auto id=static_cast<std::uint16_t>(p.id);
   auto typeName=[](std::uint8_t t)->const char*{switch(t){case 1:return "UInt8";case 3:return "UInt32";case 4:return "T4";case 5:return "Setting";case 6:return "Position";case 18:return "Int16";case 19:return "Int32";default:return "Unknown / raw";}};
   ImGui::TextWrapped("%s",cameraExtrasPropertyName(id));ImGui::TextDisabled("ID 0x%04X  ·  Type %u (%s)",static_cast<unsigned>(id),static_cast<unsigned>(p.type),typeName(p.type));ImGui::Separator();
   ImGui::TextDisabled("RESEARCH STATUS");
   ImGui::TextWrapped("%s",cameraExtrasResearchNote(id));
   ImGui::Separator();
   ImGui::TextWrapped("Element size: %u bytes  |  Rows: %d  |  Payload: %zu bytes",static_cast<unsigned>(p.elementSize),static_cast<int>(p.rowCount),p.dataSize);
   ImGui::TextWrapped("Raw type: 0x%02X  |  Sparse: %s  |  Metadata: %s  |  Last: %s  |  Valid: %s",static_cast<unsigned>(p.rawType),p.sparse?"Yes":"No",p.hasMetaValues?"Yes":"No",p.last?"Yes":"No",p.valid?"Yes":"No");if(!p.error.empty())ImGui::TextWrapped("Decode note: %s",p.error.c_str());
   const bool numeric=p.type==1U||p.type==3U||p.type==4U||p.type==5U||p.type==18U||p.type==19U;std::vector<std::vector<std::int32_t>> rows;std::size_t flat=0;bool layout=numeric&&p.rowCount>=0&&p.rowValueCounts.size()==static_cast<std::size_t>(p.rowCount);
   if(layout){for(const auto count:p.rowValueCounts){if(flat+count>p.intValues.size()){layout=false;break;}rows.emplace_back(p.intValues.begin()+static_cast<std::ptrdiff_t>(flat),p.intValues.begin()+static_cast<std::ptrdiff_t>(flat+count));flat+=count;}if(flat!=p.intValues.size())layout=false;}
   std::vector<std::int16_t> meta=p.metaValues;if(p.hasMetaValues&&meta.size()!=rows.size())meta.assign(rows.size(),0);
   if(layout){ImGui::Separator();ImGui::TextUnformatted("STRUCTURED ROW EDITOR");bool changed=false;
    if(ImGui::Button("Add row")){rows.emplace_back();if(p.hasMetaValues)meta.push_back(0);changed=true;}ImGui::SameLine();if(ImGui::Button("Remove last row")&&!rows.empty()){rows.pop_back();if(p.hasMetaValues&&!meta.empty())meta.pop_back();changed=true;}
    bool removedRow=false;
    for(std::size_t r=0;r<rows.size();++r){ImGui::Separator();ImGui::Text("Row %zu  |  %zu value(s)",r+1U,rows[r].size());ImGui::SameLine();ImGui::PushID(static_cast<int>(r));if(ImGui::SmallButton("Add value")){rows[r].push_back(0);changed=true;}ImGui::SameLine();if(ImGui::SmallButton("Remove row")){rows.erase(rows.begin()+static_cast<std::ptrdiff_t>(r));if(p.hasMetaValues&&r<meta.size())meta.erase(meta.begin()+static_cast<std::ptrdiff_t>(r));changed=true;removedRow=true;}ImGui::PopID();if(removedRow)break;if(p.hasMetaValues&&r<meta.size()){ImGui::SameLine();ImGui::SetNextItemWidth(120);int m=meta[r];ImGui::PushID(static_cast<int>(r));if(ImGui::InputInt("Metadata",&m)){meta[r]=static_cast<std::int16_t>(std::clamp(m,-32768,32767));changed=true;}ImGui::PopID();}
     for(std::size_t c=0;c<rows[r].size();++c){ImGui::PushID(static_cast<int>(r*65536U+c));ImGui::Text("Value %zu",c+1U);ImGui::SameLine();int v=rows[r][c];ImGui::SetNextItemWidth(std::max(70.0f,ImGui::GetContentRegionAvail().x-150.0f));if(ImGui::InputInt("##rowvalue",&v)){if(p.type==1U)v=std::clamp(v,0,255);if(p.type==18U)v=std::clamp(v,-32768,32767);rows[r][c]=v;changed=true;}ImGui::SameLine();ImGui::TextDisabled("0x%X",static_cast<unsigned>(rows[r][c]));ImGui::SameLine();const bool removeValue=ImGui::SmallButton("X");ImGui::PopID();if(removeValue){rows[r].erase(rows[r].begin()+static_cast<std::ptrdiff_t>(c));changed=true;break;}}}
    if(changed){if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,p.type,rows,p.hasMetaValues?meta:std::vector<std::int16_t>{})){entityDataChanged_=true;structureChanged=true;rawBufferProperty=-1;}else Diagnostics::log(DiagnosticLevel::Error,"Camera Extras: row edit could not be serialized safely.");}
   }else if(p.type==6U&&!p.positions.empty()){ImGui::Separator();ImGui::TextUnformatted("Position values");for(std::size_t i=0;i<p.positions.size();++i){const auto pos=p.positions[i];int xyz[3]={pos.x,pos.y,pos.z};ImGui::PushID(static_cast<int>(i));ImGui::Text("Position %zu",i+1U);const char*axes[3]={"X","Y","Z"};for(std::size_t a=0;a<3U;++a){ImGui::SameLine();ImGui::SetNextItemWidth(90);if(ImGui::InputInt(axes[a],&xyz[a])){xyz[a]=std::clamp(xyz[a],-32768,32767);if(nsf_.setEntityPropertyPosition(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,a,xyz[a])){entityDataChanged_=true;rawBufferProperty=-1;}}}ImGui::PopID();}}
   else if(!p.intValues.empty()){ImGui::TextDisabled("Decoded values are read-only for this property layout.");for(std::size_t i=0;i<p.intValues.size();++i)ImGui::Text("Value %zu: %d (0x%08X)",i+1U,p.intValues[i],static_cast<unsigned>(p.intValues[i]));}
   if(id==0x0185U&&p.elementSize==4U&&!p.intValues.empty()&&
      (p.type==3U||p.type==4U||p.type==5U||p.type==19U)){
    ImGui::Separator();ImGui::TextUnformatted("RESEARCHED FLAG CONTROLS");
    ImGui::TextDisabled("Script-linked bits; this is not a complete flag definition.");
    std::uint32_t flags=static_cast<std::uint32_t>(p.intValues.front());
    bool bit20=(flags&0x20U)!=0U;
    if(ImGui::Checkbox("Raw bit 0x20 (DistanceFog / DistanceUnfog scripts)",&bit20)){
     flags=bit20?(flags|0x20U):(flags&~0x20U);
     if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,0,static_cast<std::int32_t>(flags))){entityDataChanged_=true;rawBufferProperty=-1;}
    }
    bool bit04=(flags&0x04U)!=0U;
    if(ImGui::Checkbox("Raw bit 0x04 (cleared by NoDarkness script)",&bit04)){
     flags=bit04?(flags|0x04U):(flags&~0x04U);
     if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,0,static_cast<std::int32_t>(flags))){entityDataChanged_=true;rawBufferProperty=-1;}
    }
    ImGui::TextDisabled("WaterFXScript modifies mask 0x0B; the exact operation and independent meanings of those bits still need verification.");
   }
   if(!structureChanged&&ImGui::CollapsingHeader("Advanced raw data")){ImGui::TextDisabled("Edit the stored descriptor and payload directly. Use only when needed.");
    ImGui::SetNextItemWidth(100);ImGui::InputInt("Raw type byte",&rawTypeDraft,1,4);ImGui::SetNextItemWidth(100);ImGui::InputInt("Element size",&rawSizeDraft,1,4);ImGui::SetNextItemWidth(100);ImGui::InputInt("Row count",&rawRowsDraft,1,4);
    rawTypeDraft=std::clamp(rawTypeDraft,0,127);rawSizeDraft=std::clamp(rawSizeDraft,0,255);rawRowsDraft=std::clamp(rawRowsDraft,0,32767);
    ImGui::TextUnformatted("RAW PAYLOAD (HEX)");const bool keyChanged=rawBufferChunk!=selectedChunk_||rawBufferEntry!=selectedEntry_||rawBufferEntity!=selectedEntity_||rawBufferProperty!=selectedProperty;
    if(keyChanged){rawTypeDraft=static_cast<int>(p.rawType&0x7fU);rawSizeDraft=p.elementSize;rawRowsDraft=p.rowCount;std::string hex;char bt[4];if(p.dataOffset<=chunk.bytes.size()&&p.dataSize<=chunk.bytes.size()-p.dataOffset)for(std::size_t i=0;i<p.dataSize;++i){std::snprintf(bt,sizeof(bt),"%02X ",static_cast<unsigned>(chunk.bytes[p.dataOffset+i]));hex+=bt;}const std::size_t n=std::min(hex.size(),rawHexBuffer.size()-1U);std::memcpy(rawHexBuffer.data(),hex.data(),n);rawHexBuffer[n]='\0';rawBufferChunk=selectedChunk_;rawBufferEntry=selectedEntry_;rawBufferEntity=selectedEntity_;rawBufferProperty=selectedProperty;}
    if(p.dataSize*3U>=rawHexBuffer.size())ImGui::TextDisabled("Payload too large for inline hex editor; bytes are preserved.");else{ImGui::InputTextMultiline("##camera-extra-raw-hex",rawHexBuffer.data(),rawHexBuffer.size(),ImVec2(-1,76));if(ImGui::Button("Apply raw bytes")){std::vector<std::uint8_t>payload;std::istringstream in(rawHexBuffer.data());std::string token;bool valid=true;while(in>>token){if(token.rfind("0x",0)==0||token.rfind("0X",0)==0)token.erase(0,2);try{std::size_t used=0;const auto v=std::stoul(token,&used,16);if(used!=token.size()||v>255U)throw std::out_of_range("byte");payload.push_back(static_cast<std::uint8_t>(v));}catch(...){valid=false;break;}}
      if(valid&&nsf_.setCameraEntityPropertyRaw(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),static_cast<std::size_t>(selectedProperty),static_cast<std::uint8_t>(rawTypeDraft),static_cast<std::uint8_t>(rawSizeDraft),static_cast<std::int16_t>(rawRowsDraft),payload)){entityDataChanged_=true;structureChanged=true;rawBufferProperty=-1;}else Diagnostics::log(DiagnosticLevel::Error,"Camera Extras: raw payload invalid or could not be serialized safely.");}}
    ImGui::TextDisabled("Hexadecimal bytes separated by spaces. Type, element size and row metadata are retained.");
   }
  }
 }
 ImGui::EndChild();if(structureChanged){ImGui::EndChild();ImGui::PopStyleColor();ImGui::PopStyleVar(2);ImGui::SetCursorScreenPos(savedCursor);ImGui::Dummy(ImVec2(1,1));return;}
 ImGui::EndChild();ImGui::PopStyleColor();ImGui::PopStyleVar(2);ImGui::SetCursorScreenPos(savedCursor);ImGui::Dummy(ImVec2(1,1));
}

void EditorUI::drawCameraInspector(){
 if(!nsfValid_||selectedChunk_<0||static_cast<std::size_t>(selectedChunk_)>=nsf_.chunks().size()){ImGui::TextDisabled("Select a Camera entity in a loaded Zone.");return;}
 const auto&chunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
 if(selectedEntry_<0||static_cast<std::size_t>(selectedEntry_)>=chunk.entries.size()){ImGui::TextDisabled("Select a Camera entity in a loaded Zone.");return;}
 const auto&entry=chunk.entries[static_cast<std::size_t>(selectedEntry_)];
 if(!entry.valid||entry.type!=7U||!entry.zone.decoded||selectedEntity_<0||static_cast<std::size_t>(selectedEntity_)>=entry.zone.entities.size()){ImGui::TextDisabled("Select a Camera entity in the Zone hierarchy to edit its data.");return;}
 const auto&entity=entry.zone.entities[static_cast<std::size_t>(selectedEntity_)];if(!entity.hasCameraIndex||!entity.hasCameraSubIndex){ImGui::TextDisabled("The selected entity is not a Camera record.");return;}
 ImGui::PushTextWrapPos(ImGui::GetCursorPosX()+ImGui::GetContentRegionAvail().x);
 ImGui::BeginChild("CameraInspectorContent",ImVec2(0,0),false,ImGuiWindowFlags_AlwaysVerticalScrollbar);
 ImGui::TextWrapped("Camera positions identify the numbered positions used by Drawlists and Loadlists. Each list editor below shows one selected position-row as a plain text list, one entry per line.");
 if(cameraListChunk_!=selectedChunk_||cameraListEntry_!=selectedEntry_||cameraListEntity_!=selectedEntity_){cameraListChunk_=selectedChunk_;cameraListEntry_=selectedEntry_;cameraListEntity_=selectedEntity_;cameraListBufferReady_.fill(false);cameraListLoadedRow_.fill(-1);cameraListRowIndex_.fill(0);cameraListMetaValue_.fill(0);cameraPayloadPosition_=0;}
 auto loadCameraListRow=[&](std::size_t bufferIndex,std::uint16_t id,bool drawlist){const auto*property=findCameraProperty(entity,id);const auto rows=cameraListRows(property);int&row=cameraListRowIndex_[bufferIndex];if(rows.empty()){row=0;cameraListMetaValue_[bufferIndex]=std::clamp(cameraPayloadPosition_,0,std::max(0,static_cast<int>(entity.positions.size())-1));cameraListText_[bufferIndex][0]='\0';}else{row=std::clamp(row,0,static_cast<int>(rows.size()-1U));cameraListMetaValue_[bufferIndex]=cameraListMeta(property,static_cast<std::size_t>(row));const std::string text=formatCameraListRowText(property,static_cast<std::size_t>(row),drawlist);std::snprintf(cameraListText_[bufferIndex].data(),cameraListText_[bufferIndex].size(),"%s",text.c_str());}cameraListLoadedRow_[bufferIndex]=row;cameraListBufferReady_[bufferIndex]=true;};
 for(std::size_t i=0;i<4U;++i){const std::array<std::uint16_t,4>ids={0x13BU,0x13CU,0x208U,0x209U};if(!cameraListBufferReady_[i]||cameraListLoadedRow_[i]!=cameraListRowIndex_[i])loadCameraListRow(i,ids[i],i<2U);}
 auto propertyTypeName=[](std::uint8_t type)->const char*{
  switch(type){case 1:return "UInt8";case 3:return "UInt32";case 4:return "T4";case 5:return "Setting";case 6:return "Position";case 18:return "Value";case 19:return "Int32";default:return "Unknown";}
 };
 auto drawProperty=[&](std::uint16_t id,const char*label){
  const auto*property=findCameraProperty(entity,id);if(!property)return;
  ImGui::PushID(static_cast<int>(id));
  if(id==0x0103U){
   ImGui::AlignTextToFramePadding();ImGui::TextUnformatted("Sort List:");ImGui::SameLine();
   if(!property->valid){ImGui::TextWrapped("Could not decode SLST: %s",property->error.c_str());ImGui::PopID();return;}
   for(std::size_t i=0;i<property->intValues.size();++i){const auto raw=static_cast<std::uint32_t>(property->intValues[i]);ImGui::PushID(static_cast<int>(i));static std::map<std::string,std::array<char,16>> slstNameBuffers;const std::string bufferKey=std::to_string(selectedChunk_)+":"+std::to_string(selectedEntry_)+":"+std::to_string(selectedEntity_)+":"+std::to_string(i);auto bufferIt=slstNameBuffers.find(bufferKey);if(bufferIt==slstNameBuffers.end()){std::array<char,16> initial{};if(Crash::isValidEid(raw)){const auto currentName=Crash::eidToEName(raw);std::snprintf(initial.data(),initial.size(),"%s",currentName.c_str());}bufferIt=slstNameBuffers.emplace(bufferKey,initial).first;}ImGui::SetNextItemWidth(92.0f);if(ImGui::InputText("##slst",bufferIt->second.data(),bufferIt->second.size(),ImGuiInputTextFlags_EnterReturnsTrue)){try{const auto eid=Crash::eNameToEid(bufferIt->second.data());if(Crash::isValidEid(eid)&&nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,static_cast<std::int32_t>(eid)))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Warning,"SLST: enter a valid EName.");}catch(...){Diagnostics::log(DiagnosticLevel::Warning,"SLST: enter a valid five-character EName.");}}ImGui::PopID();ImGui::SameLine();}
   ImGui::NewLine();ImGui::PopID();return;
  }
  if(id==0x0109U){ImGui::Separator();ImGui::TextUnformatted("Neighbors");}
  else if(id==0x0130U||id==0x0142U){ImGui::Separator();}
  else{ImGui::Separator();ImGui::TextWrapped("%s",label);ImGui::TextDisabled("[0x%03X]  %s  ·  %d row(s)",static_cast<unsigned>(id),propertyTypeName(property->type),static_cast<int>(property->rowCount));}
  if(!property->valid){ImGui::TextWrapped("Could not decode this property: %s",property->error.c_str());ImGui::PopID();return;}
  if(id==0x0130U&&(property->type==18U||property->type==3U||property->type==19U)){
   ImGui::TextUnformatted("Field-of-View Timeline");
   std::vector<std::vector<std::int32_t>> rows;std::vector<std::int16_t> meta;std::size_t flat=0;bool safe=true;
   for(std::size_t ri=0;ri<property->rowValueCounts.size();++ri){const auto count=property->rowValueCounts[ri];if(flat+count>property->intValues.size()){safe=false;break;}rows.emplace_back(property->intValues.begin()+static_cast<std::ptrdiff_t>(flat),property->intValues.begin()+static_cast<std::ptrdiff_t>(flat+count));flat+=count;meta.push_back(property->hasMetaValues&&ri<property->metaValues.size()?property->metaValues[ri]:0);}
   if(flat!=property->intValues.size()||rows.size()!=property->rowValueCounts.size())safe=false;
   if(!safe)ImGui::TextDisabled("Camera position timeline cannot be edited safely; raw data is preserved.");
   else{
    static int timelinePositionSelection=0,timelineChunk=-1,timelineEntry=-1,timelineEntity=-1;
    if(timelineChunk!=selectedChunk_||timelineEntry!=selectedEntry_||timelineEntity!=selectedEntity_){timelineChunk=selectedChunk_;timelineEntry=selectedEntry_;timelineEntity=selectedEntity_;timelinePositionSelection=0;}
    const std::size_t count=property->intValues.size();timelinePositionSelection=count?std::clamp(timelinePositionSelection,0,static_cast<int>(count)-1):0;
    if(count){if(ImGui::SmallButton("Previous##camera-position-prev")&&timelinePositionSelection>0)--timelinePositionSelection;ImGui::SameLine();if(ImGui::SmallButton("Next##camera-position-next")&&timelinePositionSelection+1<static_cast<int>(count))++timelinePositionSelection;ImGui::Text("%d / %zu",timelinePositionSelection+1,count);}
    auto writeTimeline=[&](){if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0130U,property->type,rows,meta))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"Camera position timeline: edit could not be serialized safely.");};
    if(count){int position=property->intValues[static_cast<std::size_t>(timelinePositionSelection)];ImGui::TextUnformatted("Position");ImGui::SameLine();ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt("##camera-position-value",&position)){if(property->type==18U)position=std::clamp(position,-32768,32767);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,static_cast<std::size_t>(timelinePositionSelection),position))entityDataChanged_=true;}ImGui::NewLine();}
    else ImGui::TextDisabled("No Camera positions.");
    if(count&&ImGui::SmallButton("Remove##camera-position-value")){std::size_t base=0;for(auto&row:rows){if(timelinePositionSelection>=static_cast<int>(base+row.size())){base+=row.size();continue;}row.erase(row.begin()+static_cast<std::ptrdiff_t>(static_cast<std::size_t>(timelinePositionSelection)-base));break;}writeTimeline();timelinePositionSelection=count<=1U?0:std::min(timelinePositionSelection,static_cast<int>(count-2U));ImGui::PopID();return;}
    ImGui::SameLine();if(ImGui::SmallButton("Insert##camera-position-value")){if(rows.empty())rows.emplace_back();std::size_t base=0;bool inserted=false;for(auto&row:rows){if(timelinePositionSelection<=static_cast<int>(base+row.size())){const auto local=std::min(row.size(),static_cast<std::size_t>(std::max(0,timelinePositionSelection-static_cast<int>(base))));row.insert(row.begin()+static_cast<std::ptrdiff_t>(local),0);inserted=true;break;}base+=row.size();}if(!inserted)rows.back().push_back(0);writeTimeline();ImGui::PopID();return;}
   }
  }else if(id==0x0130U&&property->type==6U){
   static int fovTimelineSelection=0,fovTimelineChunk=-1,fovTimelineEntry=-1,fovTimelineEntity=-1;
   if(fovTimelineChunk!=selectedChunk_||fovTimelineEntry!=selectedEntry_||fovTimelineEntity!=selectedEntity_){fovTimelineChunk=selectedChunk_;fovTimelineEntry=selectedEntry_;fovTimelineEntity=selectedEntity_;fovTimelineSelection=0;}
   const std::size_t positionCount=property->positions.size();fovTimelineSelection=positionCount?std::clamp(fovTimelineSelection,0,static_cast<int>(positionCount)-1):0;
   ImGui::TextUnformatted("Field-of-View Timeline");
   if(positionCount){
    if(ImGui::SmallButton("<##fov-prev")&&fovTimelineSelection>0)--fovTimelineSelection;
    ImGui::SameLine();ImGui::Text("%d / %zu",fovTimelineSelection+1,positionCount);ImGui::SameLine();
    if(ImGui::SmallButton(">##fov-next")&&fovTimelineSelection+1<static_cast<int>(positionCount))++fovTimelineSelection;
    if(ImGui::SmallButton("Remove##fov-position")){auto positions=property->positions;positions.erase(positions.begin()+fovTimelineSelection);if(nsf_.setEntityPropertyPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0130U,positions)){entityDataChanged_=true;fovTimelineSelection=positions.empty()?0:std::min(fovTimelineSelection,static_cast<int>(positions.size())-1);ImGui::PopID();return;}}
    ImGui::SameLine();if(ImGui::SmallButton("Insert##fov-position")){auto positions=property->positions;const auto at=static_cast<std::size_t>(fovTimelineSelection);positions.insert(positions.begin()+fovTimelineSelection,positions[at]);if(nsf_.setEntityPropertyPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0130U,positions)){entityDataChanged_=true;++fovTimelineSelection;ImGui::PopID();return;}}
    const auto position=property->positions[static_cast<std::size_t>(fovTimelineSelection)];int xyz[3]={position.x,position.y,position.z};const char*axes[3]={"X","Y","Z"};
    if(ImGui::BeginTable("FovTimelinePosition",3,ImGuiTableFlags_SizingStretchProp)){for(std::size_t axis=0;axis<3U;++axis){ImGui::TableNextColumn();ImGui::TextUnformatted(axes[axis]);ImGui::SetNextItemWidth(-FLT_MIN);ImGui::PushID(static_cast<int>(axis));if(ImGui::InputInt("##fov-axis",&xyz[axis])){xyz[axis]=std::clamp(xyz[axis],-32768,32767);if(nsf_.setEntityPropertyPosition(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,static_cast<std::size_t>(fovTimelineSelection),axis,xyz[axis]))entityDataChanged_=true;}ImGui::PopID();}ImGui::EndTable();}
   }else if(ImGui::SmallButton("Add position##fov-position")){std::vector<Crash::NsfEntityProperty::Position> positions(1);if(nsf_.setEntityPropertyPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0130U,positions)){entityDataChanged_=true;ImGui::PopID();return;}}
  }else if(id==0x0142U&&(property->type==18U||property->type==3U||property->type==19U)){
   std::vector<std::vector<std::int32_t>> rows;std::vector<std::int16_t> meta;std::size_t flat=0;bool safe=true;
   for(std::size_t ri=0;ri<property->rowValueCounts.size();++ri){const auto count=property->rowValueCounts[ri];if(flat+count>property->intValues.size()){safe=false;break;}rows.emplace_back(property->intValues.begin()+static_cast<std::ptrdiff_t>(flat),property->intValues.begin()+static_cast<std::ptrdiff_t>(flat+count));flat+=count;meta.push_back(property->hasMetaValues&&ri<property->metaValues.size()?property->metaValues[ri]:0);}
   if(flat!=property->intValues.size()||rows.size()!=property->rowValueCounts.size())safe=false;
   if(!safe)ImGui::TextDisabled("Field-of-View values cannot be edited safely; raw data is preserved.");
   else{
    static int fovValueSelection=0,fovValueChunk=-1,fovValueEntry=-1,fovValueEntity=-1;
    if(fovValueChunk!=selectedChunk_||fovValueEntry!=selectedEntry_||fovValueEntity!=selectedEntity_){fovValueChunk=selectedChunk_;fovValueEntry=selectedEntry_;fovValueEntity=selectedEntity_;fovValueSelection=0;}
    const std::size_t count=property->intValues.size();fovValueSelection=count?std::clamp(fovValueSelection,0,static_cast<int>(count)-1):0;
    ImGui::TextUnformatted("Field-of-View");
    if(count){if(ImGui::SmallButton("Previous##fov-value-prev")&&fovValueSelection>0)--fovValueSelection;ImGui::SameLine();if(ImGui::SmallButton("Next##fov-value-next")&&fovValueSelection+1<static_cast<int>(count))++fovValueSelection;ImGui::Text("%d / %zu",fovValueSelection+1,count);}
    auto writeFovValues=[&](){if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0142U,property->type,rows,meta))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"Camera Field-of-View: keyframe edit could not be serialized safely.");};
    if(count&&ImGui::SmallButton("Remove##fov-value")){std::size_t base=0;for(auto&row:rows){if(fovValueSelection>=static_cast<int>(base+row.size())){base+=row.size();continue;}row.erase(row.begin()+static_cast<std::ptrdiff_t>(static_cast<std::size_t>(fovValueSelection)-base));break;}writeFovValues();fovValueSelection=count<=1U?0:std::min(fovValueSelection,static_cast<int>(count-2U));ImGui::PopID();return;}
    ImGui::SameLine();if(ImGui::SmallButton("Insert##fov-value")){if(rows.empty())rows.emplace_back();std::size_t base=0;bool inserted=false;for(auto&row:rows){if(fovValueSelection<=static_cast<int>(base+row.size())){const auto local=std::min(row.size(),static_cast<std::size_t>(std::max(0,fovValueSelection-static_cast<int>(base))));row.insert(row.begin()+static_cast<std::ptrdiff_t>(local),0);inserted=true;break;}base+=row.size();}if(!inserted)rows.back().push_back(0);writeFovValues();ImGui::PopID();return;}
    if(count){ImGui::NewLine();ImGui::TextUnformatted("FOV");ImGui::SameLine();const int fov=property->intValues[static_cast<std::size_t>(fovValueSelection)];int editableFov=fov;ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt("##camera-fov",&editableFov)){editableFov=std::clamp(editableFov,-32768,32767);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,static_cast<std::size_t>(fovValueSelection),editableFov))entityDataChanged_=true;}}
    else ImGui::TextDisabled("No Field-of-View keyframes. Insert one to begin.");
   }
  }else if(property->type==6U&&!property->positions.empty()){
   ImGui::TextUnformatted(label);
   for(std::size_t i=0;i<property->positions.size();++i){const auto p=property->positions[i];int xyz[3]={p.x,p.y,p.z};ImGui::PushID(static_cast<int>(i));ImGui::Text("Position %zu",i+1U);for(std::size_t axis=0;axis<3U;++axis){ImGui::SameLine();ImGui::SetNextItemWidth(75.0f);const char*hidden=axis==0U?"##X":axis==1U?"##Y":"##Z";if(ImGui::InputInt(hidden,&xyz[axis])){xyz[axis]=std::clamp(xyz[axis],-32768,32767);if(nsf_.setEntityPropertyPosition(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,axis,xyz[axis]))entityDataChanged_=true;}}ImGui::PopID();}
  }else if(id==0x0109U){
   if(property->type!=3U||property->elementSize!=4U){ImGui::TextDisabled("Unexpected Neighbors storage; raw data is preserved.");}
   else{
    std::vector<std::vector<std::int32_t>> rows;std::vector<std::int16_t> meta;std::size_t flat=0;bool safe=true;
    for(std::size_t ri=0;ri<property->rowValueCounts.size();++ri){const std::size_t count=property->rowValueCounts[ri];if(flat+count>property->intValues.size()){safe=false;break;}rows.emplace_back(property->intValues.begin()+static_cast<std::ptrdiff_t>(flat),property->intValues.begin()+static_cast<std::ptrdiff_t>(flat+count));flat+=count;meta.push_back(property->hasMetaValues&&ri<property->metaValues.size()?property->metaValues[ri]:0);}
    if(flat!=property->intValues.size()||rows.size()!=property->rowValueCounts.size())safe=false;
    if(!safe)ImGui::TextColored(ImVec4(1.0f,.38f,.34f,1.0f),"Neighbor data could not be decoded safely; raw values are preserved.");
    else{
     static int neighborRowSelection=0,neighborConnectionSelection=0,neighborChunk=-1,neighborEntry=-1,neighborEntity=-1;
     if(neighborChunk!=selectedChunk_||neighborEntry!=selectedEntry_||neighborEntity!=selectedEntity_){neighborChunk=selectedChunk_;neighborEntry=selectedEntry_;neighborEntity=selectedEntity_;neighborRowSelection=0;neighborConnectionSelection=0;}
     auto writeNeighborRows=[&](){if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0109U,3U,rows,meta))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"Camera Neighbors: row edit could not be serialized safely.");};
      if(rows.empty()){ImGui::TextDisabled("No positions");}
      else{
       neighborRowSelection=std::clamp(neighborRowSelection,0,static_cast<int>(rows.size()-1U));
       if(ImGui::SmallButton("Previous##neighbor-prev-pos")&&neighborRowSelection>0){--neighborRowSelection;neighborConnectionSelection=0;}
       ImGui::SameLine();if(ImGui::SmallButton("Next##neighbor-next-pos")&&neighborRowSelection+1<static_cast<int>(rows.size())){++neighborRowSelection;neighborConnectionSelection=0;}
       ImGui::Text("%d / %zu",neighborRowSelection+1,rows.size());
       ImGui::TextUnformatted("Position");ImGui::SameLine();int path=meta[static_cast<std::size_t>(neighborRowSelection)];ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt("##neighbor-path",&path)){meta[static_cast<std::size_t>(neighborRowSelection)]=static_cast<std::int16_t>(std::clamp(path,-32768,32767));writeNeighborRows();}ImGui::NewLine();
       if(ImGui::SmallButton("Remove##neighbor-position")){rows.erase(rows.begin()+neighborRowSelection);meta.erase(meta.begin()+neighborRowSelection);neighborRowSelection=rows.empty()?0:std::min(neighborRowSelection,static_cast<int>(rows.size()-1U));neighborConnectionSelection=0;writeNeighborRows();ImGui::PopID();return;}
       ImGui::SameLine();if(ImGui::SmallButton("Insert##neighbor-position")){const auto at=static_cast<std::size_t>(neighborRowSelection);rows.insert(rows.begin()+neighborRowSelection,std::vector<std::int32_t>{});meta.insert(meta.begin()+neighborRowSelection,meta[at]);neighborConnectionSelection=0;writeNeighborRows();ImGui::PopID();return;}
      }
      ImGui::Spacing();ImGui::Separator();ImGui::TextUnformatted("Neighbor");
      if(!rows.empty()){
       auto&connections=rows[static_cast<std::size_t>(neighborRowSelection)];
       if(connections.empty())neighborConnectionSelection=0;else neighborConnectionSelection=std::clamp(neighborConnectionSelection,0,static_cast<int>(connections.size()-1U));
       if(ImGui::SmallButton("Previous##neighbor-prev")&&neighborConnectionSelection>0)--neighborConnectionSelection;
       ImGui::SameLine();if(ImGui::SmallButton("Next##neighbor-next")&&neighborConnectionSelection+1<static_cast<int>(connections.size()))++neighborConnectionSelection;
       ImGui::Text("%d / %zu",connections.empty()?0:neighborConnectionSelection+1,connections.size());
       if(ImGui::SmallButton("Remove##neighbor")){if(!connections.empty()){connections.erase(connections.begin()+neighborConnectionSelection);neighborConnectionSelection=connections.empty()?0:std::min(neighborConnectionSelection,static_cast<int>(connections.size()-1U));writeNeighborRows();ImGui::PopID();return;}}
       ImGui::SameLine();if(ImGui::SmallButton("Insert##neighbor")){const auto at=static_cast<std::size_t>(std::max(0,neighborConnectionSelection));connections.insert(connections.begin()+static_cast<std::ptrdiff_t>(std::min(at,connections.size())),0);neighborConnectionSelection=static_cast<int>(at);writeNeighborRows();ImGui::PopID();return;}
       if(!connections.empty()){
        const auto raw=static_cast<std::uint32_t>(connections[static_cast<std::size_t>(neighborConnectionSelection)]);
        const char*labels[4]={"Flag","Cam. Index","Zone Index","Link Type"};
        for(std::size_t part=0;part<4U;++part){int component=static_cast<int>((raw>>(part*8U))&0xffU);ImGui::PushID(static_cast<int>(part));ImGui::TextUnformatted(labels[part]);ImGui::SameLine();ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt("##neighbor-component",&component)){component=std::clamp(component,0,255);const std::uint32_t mask=0xffU<<(part*8U);connections[static_cast<std::size_t>(neighborConnectionSelection)]=static_cast<std::int32_t>((raw&~mask)|(static_cast<std::uint32_t>(component)<<(part*8U)));writeNeighborRows();}ImGui::PopID();}
       }else ImGui::TextDisabled("No neighbor entries.");
      }
     if(rows.empty()&&ImGui::Button("Add position")){rows.emplace_back();meta.push_back(static_cast<std::int16_t>(std::clamp(cameraPayloadPosition_,0,32767)));writeNeighborRows();}
    }
   }
  }else if(id==0x0103U&&!property->intValues.empty()){
   for(std::size_t i=0;i<property->intValues.size();++i){const auto raw=static_cast<std::uint32_t>(property->intValues[i]);ImGui::PushID(static_cast<int>(i));const bool resolved=Crash::isValidEid(raw);static std::map<std::string,std::array<char,16>> slstNameBuffers;const std::string bufferKey=std::to_string(selectedChunk_)+":"+std::to_string(selectedEntry_)+":"+std::to_string(selectedEntity_)+":"+std::to_string(i);auto bufferIt=slstNameBuffers.find(bufferKey);if(bufferIt==slstNameBuffers.end()){std::array<char,16> initial{};if(resolved){const auto currentName=Crash::eidToEName(raw);std::snprintf(initial.data(),initial.size(),"%s",currentName.c_str());}bufferIt=slstNameBuffers.emplace(bufferKey,initial).first;}char*nameBuffer=bufferIt->second.data();ImGui::Text("%zu",i+1U);ImGui::SameLine();ImGui::SetNextItemWidth(92.0f);if(ImGui::InputText("##slst",nameBuffer,bufferIt->second.size(),ImGuiInputTextFlags_EnterReturnsTrue)){try{const auto eid=Crash::eNameToEid(nameBuffer);if(Crash::isValidEid(eid)){if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,static_cast<std::int32_t>(eid)))entityDataChanged_=true;}else Diagnostics::log(DiagnosticLevel::Warning,"SLST: the entered EName did not resolve to a valid EID.");}catch(...){Diagnostics::log(DiagnosticLevel::Warning,"SLST: enter a valid five-character EName.");}}if(!resolved)ImGui::TextColored(ImVec4(1.0f,.72f,.30f,1.0f),"Unresolved raw EID preserved: 0x%08X",raw);ImGui::PopID();}
  }else if(!property->intValues.empty()){
   for(std::size_t i=0;i<property->intValues.size();++i){
    const std::int32_t stored=property->intValues[i];const auto raw=static_cast<std::uint32_t>(stored);ImGui::PushID(static_cast<int>(i));
    if(property->type==4U&&Crash::isValidEid(raw)){
     std::uint32_t value=raw;ImGui::Text("EID %s",Crash::eidToEName(raw).c_str());ImGui::SameLine();ImGui::SetNextItemWidth(180.0f);
     if(ImGui::InputScalar("##eid-value",ImGuiDataType_U32,&value)&&nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,static_cast<std::int32_t>(value)))entityDataChanged_=true;
     ImGui::SameLine();ImGui::TextDisabled("0x%08X%s",raw,nsf_.findEntriesByEid(raw).empty()?" · not found in this NSF":"");
    }else if(property->type==5U){
     int settingA=static_cast<int>(raw&0xffU);int settingB=static_cast<std::int32_t>(stored)>>8;bool changed=false;
     ImGui::Text("Setting %zu",i+1U);ImGui::SameLine();ImGui::TextUnformatted("A");ImGui::SameLine();ImGui::SetNextItemWidth(72.0f);if(ImGui::InputInt("##setting-a",&settingA)){settingA=std::clamp(settingA,0,255);changed=true;}
     ImGui::SameLine();ImGui::TextUnformatted("B");ImGui::SameLine();ImGui::SetNextItemWidth(140.0f);if(ImGui::InputInt("##setting-b",&settingB))changed=true;
     if(changed){const auto packed=(static_cast<std::uint32_t>(settingB)<<8U)|(static_cast<std::uint32_t>(settingA)&0xffU);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,static_cast<std::int32_t>(packed)))entityDataChanged_=true;}
    }else{
     const char*valueLabel=property->type==18U?"Value":property->type==4U?"T4 value":property->type==1U?"Byte value":property->type==3U?"Unsigned value":property->type==19U?"Integer value":"Value";
     ImGui::Text("%s %zu",valueLabel,i+1U);ImGui::SameLine();ImGui::SetNextItemWidth(180.0f);
     if(property->type==3U||property->type==4U){
      std::uint32_t value=raw;if(ImGui::InputScalar("##value",ImGuiDataType_U32,&value)&&nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,static_cast<std::int32_t>(value)))entityDataChanged_=true;
     }else{
      int value=stored;if(ImGui::InputInt("##value",&value)){const int minimum=property->type==1U?0:property->type==18U?-32768:std::numeric_limits<int>::min();const int maximum=property->type==1U?255:property->type==18U?32767:std::numeric_limits<int>::max();value=std::clamp(value,minimum,maximum);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,i,value))entityDataChanged_=true;}
     }
     if(property->type==4U||property->type==3U||property->type==19U){ImGui::SameLine();ImGui::TextDisabled("0x%08X",raw);}
    }
    ImGui::PopID();
   }
  }else ImGui::TextWrapped("%zu raw bytes retained; this property type has no safe typed editor yet.",property->dataSize);
  ImGui::PopID();
 };

 auto resolveDrawlistValue=[&](std::uint32_t objectId,std::uint32_t&packed)->bool{
  if(objectId>0xffffU)return false;
  for(std::size_t targetChunkIndex=0;targetChunkIndex<nsf_.chunks().size();++targetChunkIndex){const auto&targetChunk=nsf_.chunks()[targetChunkIndex];if(targetChunk.type!=0U)continue;
   for(const auto&targetZoneEntry:targetChunk.entries){if(!targetZoneEntry.valid||targetZoneEntry.type!=7U||!targetZoneEntry.zone.decoded)continue;
    for(std::size_t targetEntityIndex=0;targetEntityIndex<targetZoneEntry.zone.entities.size();++targetEntityIndex){const auto&targetEntity=targetZoneEntry.zone.entities[targetEntityIndex];if(!targetEntity.hasId||targetEntity.id!=static_cast<std::int32_t>(objectId)||targetEntityIndex<static_cast<std::size_t>(targetZoneEntry.zone.cameraCount))continue;
     for(std::size_t zoneIndex=0;zoneIndex<entry.zone.zones.size()&&zoneIndex<static_cast<std::size_t>(std::max(0,entry.zone.zoneCount))&&zoneIndex<256U;++zoneIndex)if(entry.zone.zones[zoneIndex]==static_cast<std::int32_t>(targetZoneEntry.eid)){const std::uint32_t relativeEntity=static_cast<std::uint32_t>(targetEntityIndex-static_cast<std::size_t>(targetZoneEntry.zone.cameraCount));packed=static_cast<std::uint32_t>(zoneIndex)|(objectId<<8U)|(relativeEntity<<24U);return packed!=0U;}
    }
   }
  }return false;
 };
 auto parseSelectedRow=[&](std::size_t bufferIndex,bool drawlist,std::vector<std::int32_t>&values,std::string&error)->bool{
  values.clear();std::istringstream input(cameraListText_[bufferIndex].data());std::string line;std::size_t lineNumber=0;
  while(std::getline(input,line)){++lineNumber;const auto first=line.find_first_not_of(" \t\r");if(first==std::string::npos)continue;line.erase(0,first);const auto last=line.find_last_not_of(" \t\r");if(last!=std::string::npos)line.erase(last+1U);if(line.empty()||line[0]=='#')continue;
   if(line.find_first_of(" \t,;")!=std::string::npos){error="Line "+std::to_string(lineNumber)+": enter exactly one "+(drawlist?"entity ID":"EID")+" per line.";return false;}
   if(drawlist){std::uint32_t objectId=0;try{std::size_t used=0;const auto parsed=std::stoull(line,&used,line.rfind("0x",0)==0?0:10);if(used!=line.size()||parsed>65535ULL)throw std::out_of_range("entity ID");objectId=static_cast<std::uint32_t>(parsed);}catch(...){error="Line "+std::to_string(lineNumber)+": Drawlist entries must be entity IDs from 0 through 65535.";return false;}std::uint32_t packed=0;bool preservedExisting=false;const std::array<std::uint16_t,4>listIds={0x13BU,0x13CU,0x208U,0x209U};const auto*existingProperty=findCameraProperty(entity,listIds[bufferIndex]);const auto existingRows=cameraListRows(existingProperty);const auto selectedRow=static_cast<std::size_t>(std::max(0,cameraListRowIndex_[bufferIndex]));if(selectedRow<existingRows.size()&&values.size()<existingRows[selectedRow].size()){const auto existingRaw=static_cast<std::uint32_t>(existingRows[selectedRow][values.size()]);if(((existingRaw>>8U)&0xffffU)==objectId){packed=existingRaw;preservedExisting=true;}}if(!preservedExisting&&!resolveDrawlistValue(objectId,packed)){error="Line "+std::to_string(lineNumber)+": entity ID "+std::to_string(objectId)+" was not found in a Zone linked to this Camera.";return false;}values.push_back(static_cast<std::int32_t>(packed));}
   else{std::uint32_t eid=0;const bool rawHex=line.rfind("0x",0)==0||line.rfind("0X",0)==0;if(rawHex){try{std::size_t used=0;const auto parsed=std::stoull(line,&used,16);if(used!=line.size()||parsed>0xffffffffULL)throw std::out_of_range("EID");eid=static_cast<std::uint32_t>(parsed);}catch(...){error="Line "+std::to_string(lineNumber)+": enter a five-character EName or a 0x-prefixed 32-bit EID.";return false;}}else{if(line.rfind("EID:",0)==0)line.erase(0,4U);try{eid=Crash::eNameToEid(line);}catch(...){error="Line "+std::to_string(lineNumber)+": enter a valid five-character EName.";return false;}}if(!rawHex&&!Crash::isValidEid(eid)){error="Line "+std::to_string(lineNumber)+": the value is not a valid EID.";return false;}values.push_back(static_cast<std::int32_t>(eid));}
  }return true;
 };
 auto collectEditedRows=[&](std::size_t bufferIndex,std::uint16_t id,bool drawlist,std::vector<std::vector<std::int32_t>>&rows,std::vector<std::int16_t>&meta,std::string&error)->bool{
  const auto*property=findCameraProperty(entity,id);if(property&&!property->valid){error="The existing list cannot be decoded: "+property->error;return false;}rows=cameraListRows(property);meta.assign(rows.size(),0);if(property&&property->hasMetaValues)for(std::size_t i=0;i<std::min(meta.size(),property->metaValues.size());++i)meta[i]=property->metaValues[i];
  const std::size_t row=static_cast<std::size_t>(std::max(0,cameraListRowIndex_[bufferIndex]));if(rows.empty()){rows.emplace_back();meta.push_back(0);}if(row>=rows.size()){error="The selected camera-position row no longer exists. Refresh the list and try again.";return false;}if(!parseSelectedRow(bufferIndex,drawlist,rows[row],error))return false;meta[row]=static_cast<std::int16_t>(std::clamp(cameraListMetaValue_[bufferIndex],-32768,32767));return true;
 };
 auto writeCameraRows=[&](std::size_t bufferIndex,std::uint16_t id,bool drawlist,const std::vector<std::vector<std::int32_t>>&rows,const std::vector<std::int16_t>&meta,const char*label)->bool{
  if(!nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),id,drawlist?19U:4U,rows,meta)){Diagnostics::log(DiagnosticLevel::Error,std::string("Camera ")+std::to_string(entity.cameraIndex)+" / "+std::to_string(entity.cameraSubIndex)+" "+label+": the edited rows could not be serialized safely.");return false;}
  entityDataChanged_=true;cameraListStructureChanged_=true;cameraListBufferReady_[bufferIndex]=false;cameraListLoadedRow_[bufferIndex]=-1;return true;
 };
 auto drawCameraListEditor=[&](std::size_t bufferIndex,std::uint16_t id,const char*label,bool drawlist){
  ImGui::PushID(static_cast<int>(id));ImGui::Separator();ImGui::TextWrapped("%s",label);const auto*property=findCameraProperty(entity,id);
  if(property&&!property->valid){ImGui::TextColored(ImVec4(1.0f,.38f,.34f,1.0f),"Cannot edit this list: %s",property->error.c_str());ImGui::PopID();return;}
  auto rows=cameraListRows(property);std::vector<std::int16_t>meta(rows.size(),0);if(property&&property->hasMetaValues)for(std::size_t i=0;i<std::min(meta.size(),property->metaValues.size());++i)meta[i]=property->metaValues[i];
  const std::size_t rowCount=rows.size();ImGui::TextDisabled("Property 0x%03X  ·  %zu rows",static_cast<unsigned>(id),rowCount);
  if(!rows.empty())cameraListRowIndex_[bufferIndex]=std::clamp(cameraListRowIndex_[bufferIndex],0,static_cast<int>(rows.size()-1U));else cameraListRowIndex_[bufferIndex]=0;
  auto selectCameraListRow=[&](int nextRow){
   if(nextRow<0||nextRow>=static_cast<int>(rowCount)||nextRow==cameraListRowIndex_[bufferIndex])return;
   std::vector<std::vector<std::int32_t>>edited;std::vector<std::int16_t>editedMeta;std::string error;
   if(!collectEditedRows(bufferIndex,id,drawlist,edited,editedMeta,error)){Diagnostics::log(DiagnosticLevel::Warning,std::string(label)+": "+error);return;}
   if(!writeCameraRows(bufferIndex,id,drawlist,edited,editedMeta,label))return;
   cameraListRowIndex_[bufferIndex]=nextRow;loadCameraListRow(bufferIndex,id,drawlist);
  };
  const int maxPosition=entity.positions.empty()?32767:static_cast<int>(entity.positions.size()-1U);
  if(rowCount>0U){
   if(ImGui::SmallButton("Prev##camera-list-row-prev"))selectCameraListRow(cameraListRowIndex_[bufferIndex]-1);
   ImGui::SameLine();if(ImGui::SmallButton("Next##camera-list-row-next"))selectCameraListRow(cameraListRowIndex_[bufferIndex]+1);
   ImGui::SameLine();ImGui::SetCursorPosX(ImGui::GetCursorPosX()+std::max(0.0f,(ImGui::GetContentRegionAvail().x-ImGui::CalcTextSize("000 / 000").x)*0.25f));ImGui::Text("%zu / %zu",static_cast<std::size_t>(cameraListRowIndex_[bufferIndex]+1),rowCount);
  }else ImGui::TextDisabled("No list rows yet.");
  ImGui::TextUnformatted("Camera path position");ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt("##target-camera-position",&cameraListMetaValue_[bufferIndex]))cameraListMetaValue_[bufferIndex]=std::clamp(cameraListMetaValue_[bufferIndex],0,maxPosition);
  if(!entity.positions.empty()){cameraListMetaValue_[bufferIndex]=std::clamp(cameraListMetaValue_[bufferIndex],0,maxPosition);const auto&p=entity.positions[static_cast<std::size_t>(cameraListMetaValue_[bufferIndex])];ImGui::TextWrapped("Position %d coordinates: X %d, Y %d, Z %d",cameraListMetaValue_[bufferIndex],p.x,p.y,p.z);}else ImGui::TextDisabled("No camera path positions available.");
  if(ImGui::SmallButton("Remove Row##camera-list-position-remove")&&rowCount>0U){std::vector<std::vector<std::int32_t>>edited;std::vector<std::int16_t>editedMeta;std::string error;if(collectEditedRows(bufferIndex,id,drawlist,edited,editedMeta,error)){const auto selected=static_cast<std::size_t>(std::clamp(cameraListRowIndex_[bufferIndex],0,static_cast<int>(edited.size()-1U)));edited.erase(edited.begin()+static_cast<std::ptrdiff_t>(selected));editedMeta.erase(editedMeta.begin()+static_cast<std::ptrdiff_t>(selected));cameraListRowIndex_[bufferIndex]=edited.empty()?0:std::min(static_cast<int>(selected),static_cast<int>(edited.size()-1U));if(writeCameraRows(bufferIndex,id,drawlist,edited,editedMeta,label))loadCameraListRow(bufferIndex,id,drawlist);}else Diagnostics::log(DiagnosticLevel::Warning,std::string(label)+": "+error);}
  ImGui::SameLine();if(ImGui::SmallButton("Insert Row##camera-list-position-insert")&&!entity.positions.empty()){std::vector<std::vector<std::int32_t>>edited=rows;std::vector<std::int16_t>editedMeta=meta;std::string error;if(rowCount>0U&&!collectEditedRows(bufferIndex,id,drawlist,edited,editedMeta,error))Diagnostics::log(DiagnosticLevel::Warning,std::string(label)+": "+error);else{const auto index=static_cast<std::size_t>(std::clamp(cameraListRowIndex_[bufferIndex],0,static_cast<int>(edited.size())));edited.insert(edited.begin()+static_cast<std::ptrdiff_t>(index),std::vector<std::int32_t>{});editedMeta.insert(editedMeta.begin()+static_cast<std::ptrdiff_t>(index),static_cast<std::int16_t>(cameraListMetaValue_[bufferIndex]));cameraListRowIndex_[bufferIndex]=static_cast<int>(index);if(writeCameraRows(bufferIndex,id,drawlist,edited,editedMeta,label))loadCameraListRow(bufferIndex,id,drawlist);}}
  std::size_t entryCount=0;{std::istringstream in(cameraListText_[bufferIndex].data());std::string line;while(std::getline(in,line))if(line.find_first_not_of(" \t\r")!=std::string::npos)++entryCount;}
  ImGui::Separator();
  ImGui::Text("Entries: %zu",entryCount);
  ImGui::SetNextItemWidth(-FLT_MIN);
  if(ImGui::Button("Apply Changes##camera-list-apply",ImVec2(-FLT_MIN,0))){std::vector<std::vector<std::int32_t>>edited;std::vector<std::int16_t>editedMeta;std::string error;if(!collectEditedRows(bufferIndex,id,drawlist,edited,editedMeta,error))Diagnostics::log(DiagnosticLevel::Warning,std::string(label)+": "+error);else if(writeCameraRows(bufferIndex,id,drawlist,edited,editedMeta,label))loadCameraListRow(bufferIndex,id,drawlist);}
  ImGui::TextDisabled(drawlist?"One entity ID per line.":"One EName (EID) per line; raw 0x-prefixed EIDs accepted.");
  ImGui::SetNextItemWidth(-FLT_MIN);ImGui::InputTextMultiline("##CameraListRowText",cameraListText_[bufferIndex].data(),cameraListText_[bufferIndex].size(),ImVec2(-FLT_MIN,190.0f),ImGuiInputTextFlags_AllowTabInput);
  ImGui::PopID();
 };
 auto eidName=[](std::uint32_t eid){if(Crash::isValidEid(eid))return Crash::eidToEName(eid);std::ostringstream out;out<<"0x"<<std::hex<<std::uppercase<<std::setw(8)<<std::setfill('0')<<eid;return out.str();};
 auto verifyDrawlistIntegrity=[&](){
  const auto*a=findCameraProperty(entity,0x13BU);const auto*b=findCameraProperty(entity,0x13CU);if((a&&!a->valid)||(b&&!b->valid)){Diagnostics::log(DiagnosticLevel::Error,"Drawlist verification stopped because a Drawlist property could not be decoded.");return;}if(!a&&!b){Diagnostics::log(DiagnosticLevel::Info,"Drawlist verification: no Drawlist rows are present.");return;}
  std::map<std::uint32_t,std::size_t>drawCounts,undrawCounts;std::map<std::uint32_t,std::vector<int>>drawPositions,undrawPositions;
  auto countRows=[&](const Crash::NsfEntityProperty*property,bool drawing){const auto rows=cameraListRows(property);for(std::size_t row=0;row<rows.size();++row){const int position=cameraListMeta(property,row);for(const auto rawValue:rows[row]){const auto objectId=(static_cast<std::uint32_t>(rawValue)>>8U)&0xffffU;auto&counts=drawing?drawCounts:undrawCounts;auto&positions=drawing?drawPositions:undrawPositions;++counts[objectId];positions[objectId].push_back(position);}}};
  countRows(b,true);countRows(a,false);std::vector<std::uint32_t>ids;for(const auto&item:drawCounts)ids.push_back(item.first);for(const auto&item:undrawCounts)if(std::find(ids.begin(),ids.end(),item.first)==ids.end())ids.push_back(item.first);std::size_t problems=0;
  for(const auto id:ids){const std::size_t drawn=drawCounts[id],undrawn=undrawCounts[id];if(drawn==undrawn)continue;++problems;auto join=[](const std::vector<int>&values){std::string result;for(std::size_t i=0;i<values.size();++i){if(i)result+=", ";result+=std::to_string(values[i]);}return result.empty()?std::string("none"):result;};Diagnostics::log(DiagnosticLevel::Warning,"Drawlist integrity: entity ID "+std::to_string(id)+" is drawn "+std::to_string(drawn)+" time(s) at position(s) ["+join(drawPositions[id])+"] and undrawn "+std::to_string(undrawn)+" time(s) at position(s) ["+join(undrawPositions[id])+"].");}
  if(problems==0U)Diagnostics::log(DiagnosticLevel::Success,"Drawlist integrity: every entity ID has matching draw and undraw counts.");
 };
 auto verifyLoadlistIntegrity=[&](){
  const auto*a=findCameraProperty(entity,0x208U);const auto*b=findCameraProperty(entity,0x209U);if((a&&!a->valid)||(b&&!b->valid)){Diagnostics::log(DiagnosticLevel::Error,"Loadlist verification stopped because a Loadlist property could not be decoded.");return;}if(entity.positions.empty()){Diagnostics::log(DiagnosticLevel::Error,"Loadlist verification requires at least one Camera position.");return;}
  const auto rowsA=cameraListRows(a),rowsB=cameraListRows(b);std::vector<std::uint32_t>loaded;std::vector<std::string>unmatchedUnloads;
  for(std::size_t position=0;position<entity.positions.size();++position){for(std::size_t row=0;row<rowsA.size();++row)if(cameraListMeta(a,row)==static_cast<int>(position))for(const auto value:rowsA[row])loaded.push_back(static_cast<std::uint32_t>(value));for(std::size_t row=0;row<rowsB.size();++row)if(cameraListMeta(b,row)==static_cast<int>(position))for(const auto value:rowsB[row]){const auto eid=static_cast<std::uint32_t>(value);const auto found=std::find(loaded.begin(),loaded.end(),eid);if(found==loaded.end())unmatchedUnloads.push_back("[position "+std::to_string(position)+"] "+eidName(eid));else loaded.erase(found);}}
  for(const auto&issue:unmatchedUnloads)Diagnostics::log(DiagnosticLevel::Warning,"Loadlist integrity: "+issue+" was already unloaded or was never loaded.");
  std::vector<std::string>neverUnloaded;
  if(!loaded.empty()){for(std::size_t position=0;position<entity.positions.size();++position)for(std::size_t row=0;row<rowsA.size();++row)if(cameraListMeta(a,row)==static_cast<int>(position))for(const auto value:rowsA[row]){const auto eid=static_cast<std::uint32_t>(value);const auto found=std::find(loaded.begin(),loaded.end(),eid);if(found!=loaded.end()){neverUnloaded.push_back("[position "+std::to_string(position)+"] "+eidName(eid));loaded.erase(found);}}for(const auto&issue:neverUnloaded)Diagnostics::log(DiagnosticLevel::Warning,"Loadlist integrity: "+issue+" is never unloaded.");}
  if(unmatchedUnloads.empty()&&neverUnloaded.empty())Diagnostics::log(DiagnosticLevel::Success,"Loadlist integrity: every EID is loaded before it is unloaded, and no loaded EIDs remain at the end.");
 };
 auto checkPayload=[&](){
  const auto*a=findCameraProperty(entity,0x208U);const auto*b=findCameraProperty(entity,0x209U);if((a&&!a->valid)||(b&&!b->valid)){Diagnostics::log(DiagnosticLevel::Error,"Payload check stopped because a Loadlist property could not be decoded.");return;}if(entity.positions.empty()){Diagnostics::log(DiagnosticLevel::Error,"Payload check requires at least one Camera position.");return;}
  const int selectedPosition=std::clamp(cameraPayloadPosition_,0,static_cast<int>(entity.positions.size()-1U));cameraPayloadPosition_=selectedPosition;std::vector<std::uint32_t>loadedEids;const auto rowsA=cameraListRows(a),rowsB=cameraListRows(b);
  for(int position=0;position<=selectedPosition;++position){for(std::size_t row=0;row<rowsA.size();++row)if(cameraListMeta(a,row)==position)for(const auto value:rowsA[row])loadedEids.push_back(static_cast<std::uint32_t>(value));for(std::size_t row=0;row<rowsB.size();++row)if(cameraListMeta(b,row)==position)for(const auto value:rowsB[row]){const auto eid=static_cast<std::uint32_t>(value);const auto found=std::find(loadedEids.begin(),loadedEids.end(),eid);if(found==loadedEids.end()){Diagnostics::log(DiagnosticLevel::Error,"Payload check: "+eidName(eid)+" was already unloaded by camera position "+std::to_string(position)+".");return;}loadedEids.erase(found);}}
  std::vector<Crash::NsfEntryLocation>loadedEntries;std::vector<std::uint32_t>unresolved;
  for(const auto eid:loadedEids){bool found=false;for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){const auto&candidateChunk=nsf_.chunks()[ci];if(candidateChunk.type!=0U&&candidateChunk.type!=3U&&candidateChunk.type!=4U)continue;for(std::size_t ei=0;ei<candidateChunk.entries.size();++ei){const auto&candidate=candidateChunk.entries[ei];if(candidate.valid&&candidate.eid==eid){loadedEntries.push_back({ci,ei});found=true;}}}if(!found)unresolved.push_back(eid);}
  std::size_t normalChunks=0,soundChunks=0,textureChunks=0,wavebankChunks=0;
  for(std::size_t ci=0;ci<nsf_.chunks().size();++ci){const auto&candidate=nsf_.chunks()[ci];if(candidate.type==0U||candidate.type==3U){const bool contains=std::any_of(loadedEntries.begin(),loadedEntries.end(),[&](const auto&location){return location.chunkIndex==ci;});if(contains){if(candidate.type==0U)++normalChunks;else ++soundChunks;}}else if(candidate.type==1U&&candidate.bytes.size()>=8U){const std::uint32_t textureEid=static_cast<std::uint32_t>(candidate.bytes[4])|(static_cast<std::uint32_t>(candidate.bytes[5])<<8U)|(static_cast<std::uint32_t>(candidate.bytes[6])<<16U)|(static_cast<std::uint32_t>(candidate.bytes[7])<<24U);if(std::find(loadedEids.begin(),loadedEids.end(),textureEid)!=loadedEids.end())++textureChunks;}else if(candidate.type==4U&&!loadedEntries.empty())++wavebankChunks;}
  const auto&p=entity.positions[static_cast<std::size_t>(selectedPosition)];const std::string where="Camera "+std::to_string(entity.cameraIndex)+" / "+std::to_string(entity.cameraSubIndex)+" position "+std::to_string(selectedPosition)+" (X "+std::to_string(p.x)+", Y "+std::to_string(p.y)+", Z "+std::to_string(p.z)+")";for(const auto eid:unresolved){const std::string name=eidName(eid);if(name.ends_with("T")){const bool texturePresent=std::any_of(nsf_.chunks().begin(),nsf_.chunks().end(),[&](const auto&candidate){if(candidate.type!=1U||candidate.bytes.size()<8U)return false;const std::uint32_t textureEid=static_cast<std::uint32_t>(candidate.bytes[4])|(static_cast<std::uint32_t>(candidate.bytes[5])<<8U)|(static_cast<std::uint32_t>(candidate.bytes[6])<<16U)|(static_cast<std::uint32_t>(candidate.bytes[7])<<24U);return textureEid==eid;});if(texturePresent)continue;}Diagnostics::log(DiagnosticLevel::Warning,where+": loaded EID "+name+" could not be resolved to an NSF Entry.");}
  const auto normalLevel=normalChunks<20U?DiagnosticLevel::Success:normalChunks<=21U?DiagnosticLevel::Warning:DiagnosticLevel::Error;const auto textureLevel=textureChunks<=7U?DiagnosticLevel::Success:textureChunks==8U?DiagnosticLevel::Warning:DiagnosticLevel::Error;const auto soundLevel=(soundChunks+wavebankChunks)<=8U?DiagnosticLevel::Success:DiagnosticLevel::Error;
  Diagnostics::log(normalLevel,where+": payload is "+std::to_string(normalChunks)+" normal chunks.");Diagnostics::log(textureLevel,where+": payload is "+std::to_string(textureChunks)+" texture chunks.");Diagnostics::log(soundLevel,where+": payload is "+std::to_string(soundChunks)+" sound chunks and "+std::to_string(wavebankChunks)+" wavebank chunks.");
 };
 auto runCameraCheck=[&](const char*name,auto&&check){
  const std::size_t before=Diagnostics::messages().size();
  check();
  const auto&messages=Diagnostics::messages();
  std::size_t errors=0,warnings=0;
  for(std::size_t i=std::min(before,messages.size());i<messages.size();++i){
   if(messages[i].level==DiagnosticLevel::Error)++errors;
   else if(messages[i].level==DiagnosticLevel::Warning)++warnings;
  }
  if(errors||warnings){
   status_=std::string(name)+" finished — "+std::to_string(errors)+" error(s), "+std::to_string(warnings)+" warning(s). See Console / Diagnostics.";
   cameraCheckStatusLevel_=errors?2:1;
  }else{
   status_=std::string(name)+" finished successfully. No issues found.";
   cameraCheckStatusLevel_=0;
  }
  cameraCheckStatus_=status_;
 };
 if(ImGui::BeginTabBar("CameraInspectorSections")){
  if(ImGui::BeginTabItem("Camera")){
    ImGui::BeginChild("CameraFieldsContent",ImVec2(0,0),false,ImGuiWindowFlags_AlwaysVerticalScrollbar);
    drawProperty(0x103U,"SLST");ImGui::Separator();
    if(ImGui::BeginTable("CameraIdentityFields",4,ImGuiTableFlags_SizingStretchProp)){
     ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted("Index");ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-FLT_MIN);int cameraIndexValue=entity.cameraIndex;if(ImGui::InputInt("##camera-index",&cameraIndexValue)){cameraIndexValue=std::clamp(cameraIndexValue,-32768,32767);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x173U,0,cameraIndexValue))entityDataChanged_=true;}
     ImGui::TableSetColumnIndex(2);ImGui::TextUnformatted("Subindex");ImGui::TableSetColumnIndex(3);ImGui::SetNextItemWidth(-FLT_MIN);int cameraSubIndexValue=entity.cameraSubIndex;if(ImGui::InputInt("##camera-subindex",&cameraSubIndexValue)){cameraSubIndexValue=std::clamp(cameraSubIndexValue,-32768,32767);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x174U,0,cameraSubIndexValue))entityDataChanged_=true;}ImGui::EndTable();}
    drawProperty(0x109U,"Neighbors");
    drawProperty(0x130U,"Field-of-View Timeline");drawProperty(0x142U,"Field-of-View");
    ImGui::EndChild();ImGui::EndTabItem();
   }
  if(ImGui::BeginTabItem("Drawlists")){if(ImGui::Button("Verify List integrity"))runCameraCheck("Drawlist integrity check",verifyDrawlistIntegrity);if(ImGui::BeginTable("CameraDrawlistColumns",2,ImGuiTableFlags_SizingStretchProp|ImGuiTableFlags_BordersInnerV)){ImGui::TableSetupColumn("Draw List A",ImGuiTableColumnFlags_WidthStretch);ImGui::TableSetupColumn("Draw List B",ImGuiTableColumnFlags_WidthStretch);ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);drawCameraListEditor(0U,0x13BU,"Draw List A",true);ImGui::TableSetColumnIndex(1);drawCameraListEditor(1U,0x13CU,"Draw List B",true);ImGui::EndTable();}ImGui::EndTabItem();}
  if(ImGui::BeginTabItem("Loadlists")){
   ImGui::TextUnformatted("Payload camera position");
   const int maxPayloadPosition=std::max(0,static_cast<int>(entity.positions.size())-1);
   cameraPayloadPosition_=std::clamp(cameraPayloadPosition_,0,maxPayloadPosition);
   ImGui::SetNextItemWidth(84.0f);
   if(ImGui::InputInt("##loadlist-payload-camera-position",&cameraPayloadPosition_))cameraPayloadPosition_=std::clamp(cameraPayloadPosition_,0,maxPayloadPosition);
   if(entity.positions.empty())ImGui::TextDisabled("No camera positions");
   else{const auto&payloadPosition=entity.positions[static_cast<std::size_t>(cameraPayloadPosition_)];ImGui::TextDisabled("X %d  Y %d  Z %d",payloadPosition.x,payloadPosition.y,payloadPosition.z);}
   if(ImGui::Button("Verify List integrity"))runCameraCheck("Loadlist integrity check",verifyLoadlistIntegrity);
   ImGui::SameLine();
   if(ImGui::Button("Check payload"))runCameraCheck("Payload check",checkPayload);
   if(ImGui::BeginTable("CameraLoadlistColumns",2,ImGuiTableFlags_SizingStretchProp|ImGuiTableFlags_BordersInnerV)){ImGui::TableSetupColumn("Load List A",ImGuiTableColumnFlags_WidthStretch);ImGui::TableSetupColumn("Load List B",ImGuiTableColumnFlags_WidthStretch);ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);drawCameraListEditor(2U,0x208U,"Load List A",false);ImGui::TableSetColumnIndex(1);drawCameraListEditor(3U,0x209U,"Load List B",false);ImGui::EndTable();}
   ImGui::EndTabItem();
  }
  ImGui::EndTabBar();
 }
 ImGui::EndChild();
 ImGui::PopTextWrapPos();
}

void EditorUI::drawBottom(){if(editorPreferences.showConsole){ImGui::Begin("Console / Diagnostics",&editorPreferences.showConsole);const auto&messages=Diagnostics::messages();ImGui::Text("Messages: %zu  |  Warnings: %zu  |  Errors: %zu",messages.size(),Diagnostics::count(DiagnosticLevel::Warning),Diagnostics::count(DiagnosticLevel::Error));ImGui::SameLine();if(ImGui::SmallButton("Clear"))Diagnostics::clear();ImGui::Separator();if(ImGui::BeginChild("DiagnosticsLog",ImVec2(0,0),false,ImGuiWindowFlags_HorizontalScrollbar)){for(const auto&message:Diagnostics::messages()){const char*prefix=message.level==DiagnosticLevel::Error?"[error]":message.level==DiagnosticLevel::Warning?"[warning]":message.level==DiagnosticLevel::Success?"[ok]":message.level==DiagnosticLevel::Accent?"[payload]":"[info]";const ImVec4 color=message.level==DiagnosticLevel::Error?ImVec4(1.0f,.38f,.34f,1.0f):message.level==DiagnosticLevel::Warning?ImVec4(1.0f,.78f,.30f,1.0f):message.level==DiagnosticLevel::Success?ImVec4(.35f,.88f,.48f,1.0f):message.level==DiagnosticLevel::Accent?ImVec4(.38f,.68f,1.0f,1.0f):ImVec4(.78f,.82f,.88f,1.0f);ImGui::PushStyleColor(ImGuiCol_Text,color);ImGui::TextWrapped("%s %s",prefix,message.message.c_str());ImGui::PopStyleColor();}if(ImGui::GetScrollY()>=ImGui::GetScrollMaxY()-2.0f)ImGui::SetScrollHereY(1.0f);}ImGui::EndChild();ImGui::End();}if(editorPreferences.showProperties){ImGui::Begin("Properties",&editorPreferences.showProperties,ImGuiWindowFlags_HorizontalScrollbar);if(ImGui::BeginTabBar("EntityInspectorTabs")){if(ImGui::BeginTabItem("Entity Settings")){
 if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
  const auto&settingsChunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
  if(settingsChunk.type==0U&&selectedEntry_>=0&&static_cast<std::size_t>(selectedEntry_)<settingsChunk.entries.size()){
   const auto&settingsEntry=settingsChunk.entries[static_cast<std::size_t>(selectedEntry_)];
   if(settingsEntry.valid&&settingsEntry.type==7U&&settingsEntry.zone.decoded&&selectedEntity_>=0&&static_cast<std::size_t>(selectedEntity_)<settingsEntry.zone.entities.size()){
    const auto&settingsEntity=settingsEntry.zone.entities[static_cast<std::size_t>(selectedEntity_)];
    ImGui::BeginChild("EntitySettingsContent",ImVec2(0,0),false,ImGuiWindowFlags_AlwaysVerticalScrollbar);
    const bool settingsIsCamera=settingsEntity.hasCameraIndex&&settingsEntity.hasCameraSubIndex;
    if(!settingsIsCamera){
     const auto*nameProperty=findCameraProperty(settingsEntity,0x002CU);
     if(nameProperty&&nameProperty->valid&&nameProperty->type==1U&&!nameProperty->intValues.empty()){
      static std::map<std::string,std::vector<char>> entityNameBuffers;
      const std::string nameKey=std::to_string(selectedChunk_)+":"+std::to_string(selectedEntry_)+":"+std::to_string(selectedEntity_);
      auto nameIt=entityNameBuffers.find(nameKey);
      if(nameIt==entityNameBuffers.end()){std::vector<char> buffer(std::max<std::size_t>(nameProperty->intValues.size()+1U,2U),0);for(std::size_t i=0;i<nameProperty->intValues.size()&&nameProperty->intValues[i]!=0;++i)buffer[i]=static_cast<char>(nameProperty->intValues[i]&0xff);nameIt=entityNameBuffers.emplace(nameKey,std::move(buffer)).first;}
      ImGui::TextUnformatted("Entity Name");ImGui::SetNextItemWidth(-FLT_MIN);
      if(ImGui::InputText("##entity-name",nameIt->second.data(),nameIt->second.size())){
       for(std::size_t i=0;i<nameProperty->intValues.size();++i){const int byte=static_cast<unsigned char>(nameIt->second[i]);if(!nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x002CU,i,byte))break;}
       entityDataChanged_=true;
      }
      ImGui::Separator();
     }else if(nameProperty&&!nameProperty->valid)ImGui::TextDisabled("Entity name cannot be edited safely: %s",nameProperty->error.c_str());
    }

    ImGui::Separator();ImGui::TextWrapped("Shared Entity path positions (0x04B). Each record stores signed X, Y, and Z coordinates.");
    static int entityPositionSelection=-1,positionSelectionChunk=-1,positionSelectionEntry=-1,positionSelectionEntity=-1;
    if(positionSelectionChunk!=selectedChunk_||positionSelectionEntry!=selectedEntry_||positionSelectionEntity!=selectedEntity_){positionSelectionChunk=selectedChunk_;positionSelectionEntry=selectedEntry_;positionSelectionEntity=selectedEntity_;entityPositionSelection=0;}
    entityPositionSelection=settingsEntity.positions.empty()?-1:std::clamp(entityPositionSelection,0,static_cast<int>(settingsEntity.positions.size())-1);
    if(!settingsEntity.positions.empty()){
     ImGui::Text("Position %d of %zu",entityPositionSelection+1,settingsEntity.positions.size());
     if(ImGui::Button("Previous##entity-position")&&entityPositionSelection>0)--entityPositionSelection;
     ImGui::SameLine();if(ImGui::Button("Next##entity-position")&&entityPositionSelection+1<static_cast<int>(settingsEntity.positions.size()))++entityPositionSelection;
     const auto&position=settingsEntity.positions[static_cast<std::size_t>(entityPositionSelection)];int xyz[3]={position.x,position.y,position.z};const char*axisNames[3]={"X","Y","Z"};
     for(std::size_t axis=0;axis<3U;++axis){ImGui::PushID(static_cast<int>(axis));ImGui::Text("%s",axisNames[axis]);ImGui::SameLine();ImGui::SetNextItemWidth(180.0f);if(ImGui::InputInt("##position-axis",&xyz[axis])){xyz[axis]=std::clamp(xyz[axis],-32768,32767);if(nsf_.setEntityPropertyPosition(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x004bU,static_cast<std::size_t>(entityPositionSelection),axis,xyz[axis]))entityDataChanged_=true;}ImGui::PopID();}
    }else ImGui::TextDisabled("No position records.");
    if(ImGui::Button("Append position")){auto next=settingsEntity.positions;if(next.empty())next.push_back({});else next.push_back(next.back());if(nsf_.setEntityPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),next)){entityDataChanged_=true;entityPositionSelection=static_cast<int>(next.size())-1;}else Diagnostics::log(DiagnosticLevel::Error,"Entity Positions: append could not be serialized safely.");}
    ImGui::SameLine();if(ImGui::Button("Insert position")&&!settingsEntity.positions.empty()&&entityPositionSelection>=0){auto next=settingsEntity.positions;const auto copy=next[static_cast<std::size_t>(entityPositionSelection)];next.insert(next.begin()+entityPositionSelection,copy);if(nsf_.setEntityPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),next))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"Entity Positions: insert could not be serialized safely.");}
    ImGui::SameLine();if(ImGui::Button("Remove position")&&!settingsEntity.positions.empty()&&entityPositionSelection>=0){auto next=settingsEntity.positions;next.erase(next.begin()+entityPositionSelection);if(nsf_.setEntityPositions(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),next)){entityDataChanged_=true;entityPositionSelection=next.empty()?-1:std::min(entityPositionSelection,static_cast<int>(next.size())-1);}else Diagnostics::log(DiagnosticLevel::Error,"Entity Positions: remove could not be serialized safely.");}
    ImGui::Separator();
    ImGui::TextUnformatted("Object settings");
    std::string resolvedGoolName;int resolvedGoolChunk=-1,resolvedGoolEntry=-1;
    if(settingsEntity.hasGoolType){
     for(std::size_t gi=0;gi<nsf_.chunks().size()&&resolvedGoolEntry<0;++gi){const auto&goolChunk=nsf_.chunks()[gi];if(goolChunk.type!=0U)continue;for(std::size_t ge=0;ge<goolChunk.entries.size();++ge){const auto&goolEntry=goolChunk.entries[ge];if(goolEntry.valid&&goolEntry.type==11U&&goolEntry.gool.decoded&&goolEntry.gool.id==settingsEntity.goolType&&Crash::isValidEid(goolEntry.eid)){resolvedGoolChunk=static_cast<int>(gi);resolvedGoolEntry=static_cast<int>(ge);resolvedGoolName=Crash::eidToEName(goolEntry.eid);break;}}}
    }
    const char*visualName=zoneEntityVisualNameForEntity(settingsEntity);
    if(resolvedGoolEntry<0&&visualName&&*visualName){
     const std::uint32_t animationEid=Crash::eNameToEid(visualName);
     for(std::size_t gi=0;gi<nsf_.chunks().size()&&resolvedGoolEntry<0;++gi){const auto&goolChunk=nsf_.chunks()[gi];if(goolChunk.type!=0U)continue;for(std::size_t ge=0;ge<goolChunk.entries.size();++ge){const auto&goolEntry=goolChunk.entries[ge];if(!goolEntry.valid||goolEntry.type!=11U||!goolEntry.gool.decoded||!goolEntry.gool.frameGroupsDecoded)continue;const bool usesAnimation=std::any_of(goolEntry.gool.frameGroups.begin(),goolEntry.gool.frameGroups.end(),[&](const auto&group){return group.eid==animationEid;});if(usesAnimation&&Crash::isValidEid(goolEntry.eid)){resolvedGoolChunk=static_cast<int>(gi);resolvedGoolEntry=static_cast<int>(ge);resolvedGoolName=Crash::eidToEName(goolEntry.eid);break;}}}
    }
    if(!resolvedGoolName.empty())ImGui::Text("GOOL: %s",resolvedGoolName.c_str());
    if(visualName&&*visualName)ImGui::Text("Object animation: %s",visualName);
    else if(settingsEntity.hasGoolType)ImGui::TextDisabled("GOOL type %d (unresolved)",settingsEntity.goolType);
    if(ImGui::BeginTable("EntityObjectSettings",2,ImGuiTableFlags_SizingStretchProp)){
     auto drawObjectSetting=[&](const char*label,const char*id,std::uint16_t propertyId,std::size_t valueIndex,int value){ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::AlignTextToFramePadding();ImGui::TextUnformatted(label);ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputInt(id,&value)&&nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),propertyId,valueIndex,value))entityDataChanged_=true;};
     if(settingsEntity.hasGoolType)drawObjectSetting("Type","##entity-gool-type",0x00A9U,0,settingsEntity.goolType);
     if(settingsEntity.hasSubtype)drawObjectSetting("Subtype","##entity-gool-subtype",0x00AAU,0,settingsEntity.subtype);
     if(settingsEntity.hasId)drawObjectSetting("Object ID","##entity-object-id",0x009FU,0,settingsEntity.id);
     if(settingsEntity.hasAlternateId)drawObjectSetting("Alternate ID","##entity-alternate-id",0x009FU,1,settingsEntity.alternateId);
     ImGui::EndTable();
    }
    if(resolvedGoolChunk>=0&&resolvedGoolEntry>=0){if(ImGui::SmallButton("Open GOOL")){selectedChunk_=resolvedGoolChunk;selectedEntry_=resolvedGoolEntry;selectedEntity_=-1;selectedSpawn_=-1;openSelectedHierarchy_=true;}}

    const bool isCameraEntity=settingsEntity.hasCameraIndex&&settingsEntity.hasCameraSubIndex;
    const auto*argumentProperty=findCameraProperty(settingsEntity,0x00A4U);
    if(!isCameraEntity&&argumentProperty&&!argumentProperty->valid)ImGui::TextDisabled("Arguments cannot be edited safely: %s",argumentProperty->error.c_str());
    else if(!isCameraEntity){
     static bool showGoolArgumentsHex=false;
     ImGui::Separator();ImGui::Text("Arguments (%zu)",settingsEntity.settings.size());ImGui::SameLine();
     if(ImGui::RadioButton("A/B",!showGoolArgumentsHex))showGoolArgumentsHex=false;ImGui::SameLine();if(ImGui::RadioButton("Hex",showGoolArgumentsHex))showGoolArgumentsHex=true;
     int removeArgument=-1;
     if(ImGui::BeginTable("GoolArgumentEditor",3,ImGuiTableFlags_SizingStretchProp|ImGuiTableFlags_RowBg)){
      ImGui::TableSetupColumn("#",ImGuiTableColumnFlags_WidthFixed,26.0f);ImGui::TableSetupColumn("Value",ImGuiTableColumnFlags_WidthStretch);ImGui::TableSetupColumn("",ImGuiTableColumnFlags_WidthFixed,54.0f);
      for(std::size_t ai=0;ai<settingsEntity.settings.size();++ai){
       const auto&argument=settingsEntity.settings[ai];ImGui::PushID(static_cast<int>(ai));ImGui::TableNextRow();
       ImGui::TableSetColumnIndex(0);ImGui::AlignTextToFramePadding();ImGui::Text("%zu",ai);
       ImGui::TableSetColumnIndex(1);
       if(showGoolArgumentsHex){std::array<char,16> hexBuffer{};std::snprintf(hexBuffer.data(),hexBuffer.size(),"%08X",argument.raw);ImGui::SetNextItemWidth(-FLT_MIN);if(ImGui::InputText("##argument-hex",hexBuffer.data(),hexBuffer.size())){char*end=nullptr;const auto parsed=std::strtoul(hexBuffer.data(),&end,16);if(end!=hexBuffer.data()&&*end=='\0'&&parsed<=0xffffffffUL&&nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x00A4U,ai,static_cast<std::int32_t>(static_cast<std::uint32_t>(parsed))))entityDataChanged_=true;}}
       else{int valueA=argument.valueA,valueB=argument.valueB;bool changedA=false,changedB=false;if(ImGui::BeginTable("ArgumentABFields",4,ImGuiTableFlags_SizingStretchProp)){ImGui::TableSetupColumn("A",ImGuiTableColumnFlags_WidthFixed,14.0f);ImGui::TableSetupColumn("A value",ImGuiTableColumnFlags_WidthStretch);ImGui::TableSetupColumn("B",ImGuiTableColumnFlags_WidthFixed,14.0f);ImGui::TableSetupColumn("B value",ImGuiTableColumnFlags_WidthStretch);ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted("A");ImGui::TableSetColumnIndex(1);ImGui::SetNextItemWidth(-FLT_MIN);changedA=ImGui::InputInt("##argument-a",&valueA);ImGui::TableSetColumnIndex(2);ImGui::TextUnformatted("B");ImGui::TableSetColumnIndex(3);ImGui::SetNextItemWidth(-FLT_MIN);changedB=ImGui::InputInt("##argument-b",&valueB);ImGui::EndTable();}if(changedA||changedB){valueA=std::clamp(valueA,0,255);valueB=std::clamp(valueB,-8388608,8388607);const auto raw=(static_cast<std::uint32_t>(valueB)<<8U)|(static_cast<std::uint32_t>(valueA)&0xffU);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x00A4U,ai,static_cast<std::int32_t>(raw)))entityDataChanged_=true;}}
       ImGui::TableSetColumnIndex(2);if(ImGui::SmallButton("Remove"))removeArgument=static_cast<int>(ai);ImGui::PopID();
      }
      ImGui::EndTable();
     }
     if(removeArgument>=0){std::vector<std::int32_t>values;for(const auto&argument:settingsEntity.settings)values.push_back(static_cast<std::int32_t>(argument.raw));values.erase(values.begin()+removeArgument);std::vector<std::vector<std::int32_t>>rows;if(!values.empty())rows.push_back(std::move(values));if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x00A4U,5U,rows))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"GOOL Arguments: could not remove the selected argument safely.");}
     if(ImGui::Button("Add argument")){std::vector<std::int32_t>values;for(const auto&argument:settingsEntity.settings)values.push_back(static_cast<std::int32_t>(argument.raw));values.push_back(0);std::vector<std::vector<std::int32_t>>rows={std::move(values)};if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x00A4U,5U,rows))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"GOOL Arguments: could not add an argument safely.");}
    }

    if(settingsEntity.hasBoxCount){const auto*boxProperty=findCameraProperty(settingsEntity,0x028BU);const std::uint32_t raw=boxProperty&&!boxProperty->intValues.empty()?static_cast<std::uint32_t>(boxProperty->intValues.front()):0U;int value=settingsEntity.boxCount;ImGui::Text("Box count");ImGui::SameLine();ImGui::SetNextItemWidth(130.0f);if(ImGui::InputInt("##box-count",&value)){const auto packed=(static_cast<std::uint32_t>(value)<<8U)|(raw&0xffU);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x028BU,0,static_cast<std::int32_t>(packed)))entityDataChanged_=true;}}
    if(settingsEntity.hasDdaSettings){const auto*ddaProperty=findCameraProperty(settingsEntity,0x0277U);const std::uint32_t raw=ddaProperty&&!ddaProperty->intValues.empty()?static_cast<std::uint32_t>(ddaProperty->intValues.front()):0U;int value=settingsEntity.ddaDeathCount;ImGui::Text("DDA death / 1-Up count");ImGui::SameLine();ImGui::SetNextItemWidth(130.0f);if(ImGui::InputInt("##dda-count",&value)){const auto packed=(static_cast<std::uint32_t>(value)<<8U)|(raw&0xffU);if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0277U,0,static_cast<std::int32_t>(packed)))entityDataChanged_=true;}}
    if(settingsEntity.hasDdaSection){int value=settingsEntity.ddaSection;ImGui::Text("DDA section");ImGui::SameLine();ImGui::SetNextItemWidth(130.0f);if(ImGui::InputInt("##dda-section",&value)){if(nsf_.setEntityPropertyInt(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0288U,0,value))entityDataChanged_=true;}}
    ImGui::EndChild();
   }else ImGui::TextDisabled("Select an Entity in a decoded Zone to edit its path positions.");
  }else ImGui::TextDisabled("Select a Zone entry to edit Entity Settings.");
 }else ImGui::TextDisabled("Open a Zone and select an Entity to edit its path positions.");
 ImGui::EndTabItem();
}
if(ImGui::BeginTabItem("Entity Extras")){
  if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){
   const auto&extrasChunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];
   if(extrasChunk.type==0U&&selectedEntry_>=0&&static_cast<std::size_t>(selectedEntry_)<extrasChunk.entries.size()){
    const auto&extrasEntry=extrasChunk.entries[static_cast<std::size_t>(selectedEntry_)];
    if(extrasEntry.valid&&extrasEntry.type==7U&&extrasEntry.zone.decoded&&selectedEntity_>=0&&static_cast<std::size_t>(selectedEntity_)<extrasEntry.zone.entities.size()){
     const auto&extrasEntity=extrasEntry.zone.entities[static_cast<std::size_t>(selectedEntity_)];
     const auto*victimProperty=findCameraProperty(extrasEntity,0x0287U);
     static std::map<std::string,std::array<char,8192>> victimBuffers;
     const std::string key=std::to_string(selectedChunk_)+":"+std::to_string(selectedEntry_)+":"+std::to_string(selectedEntity_);
     auto it=victimBuffers.find(key);
     if(it==victimBuffers.end()){std::array<char,8192> buffer{};std::string initial;for(const auto value:extrasEntity.victims){initial+=std::to_string(value);initial+='\n';}std::snprintf(buffer.data(),buffer.size(),"%s",initial.c_str());it=victimBuffers.emplace(key,buffer).first;}
     ImGui::TextUnformatted("Victims");ImGui::TextWrapped("One Entity ID per line.");
     ImGui::InputTextMultiline("##entity-victims",it->second.data(),it->second.size(),ImVec2(-FLT_MIN,ImGui::GetTextLineHeight()*10.0f));
     if(ImGui::Button("Apply Victims")){
      std::vector<std::int32_t> values;std::istringstream input(it->second.data());std::string line;bool valid=true;std::size_t lineNo=0;
      while(std::getline(input,line)){++lineNo;const auto first=line.find_first_not_of(" \t\r");if(first==std::string::npos)continue;const auto last=line.find_last_not_of(" \t\r");line=line.substr(first,last-first+1U);try{std::size_t used=0;const auto parsed=std::stoll(line,&used,0);if(used!=line.size()||parsed<-32768||parsed>32767)throw std::out_of_range("Entity ID");values.push_back(static_cast<std::int32_t>(parsed));}catch(...){valid=false;Diagnostics::log(DiagnosticLevel::Warning,"Victims: invalid Entity ID on line "+std::to_string(lineNo)+".");break;}}
      if(valid){std::vector<std::vector<std::int32_t>> rows;if(!values.empty())rows.push_back(std::move(values));if(nsf_.setEntityPropertyRows(static_cast<std::size_t>(selectedChunk_),static_cast<std::size_t>(selectedEntry_),static_cast<std::size_t>(selectedEntity_),0x0287U,18U,rows))entityDataChanged_=true;else Diagnostics::log(DiagnosticLevel::Error,"Victims list could not be serialized safely.");}
     }
     if(victimProperty&&!victimProperty->valid)ImGui::TextWrapped("Victims data cannot be edited: %s",victimProperty->error.c_str());
    }else ImGui::TextDisabled("Select an Entity in a decoded Zone.");
   }else ImGui::TextDisabled("Select a Zone entry.");
  }else ImGui::TextDisabled("Open a Zone and select an Entity.");
  ImGui::EndTabItem();
 }
if(ImGui::BeginTabItem("Details")){if(nsfValid_&&selectedChunk_==-2&&nsdValid_){ImGui::Text("NSD: %s",nsdPath_.filename().string().c_str());ImGui::Text("Game: %s",versionName(gameVersion_));ImGui::Text("Level ID: %08X",static_cast<unsigned>(nsd_.id));ImGui::Text("Total entities: %d",nsd_.entityCount);ImGui::Text("Chunks: %d | Index entries: %zu",nsd_.chunkCount,nsd_.index.size());ImGui::Text("Spawn points: %zu",nsd_.spawns.size());if(selectedSpawn_>=0&&static_cast<std::size_t>(selectedSpawn_)<nsd_.spawns.size()){const auto&p=nsd_.spawns[static_cast<std::size_t>(selectedSpawn_)];ImGui::Separator();ImGui::Text("Spawn %d",selectedSpawn_);ImGui::Text("Zone EID: %s (%08X)",Crash::eidToEName(static_cast<std::uint32_t>(p.zoneEid)).c_str(),static_cast<unsigned>(p.zoneEid));ImGui::Text("Camera: %d",p.camera);ImGui::Text("Point: %d",p.point);ImGui::Text("X: %08X  Y: %08X  Z: %08X",static_cast<std::uint32_t>(p.x),static_cast<std::uint32_t>(p.y),static_cast<std::uint32_t>(p.z));if(ImGui::Button("Open matching NSF zone")){bool found=false;for(std::size_t ci=0;ci<nsf_.chunks().size()&&!found;++ci){const auto&chunk=nsf_.chunks()[ci];for(std::size_t ei=0;ei<chunk.entries.size();++ei){const auto&entry=chunk.entries[ei];if(entry.valid&&entry.type==7&&entry.eid==static_cast<std::uint32_t>(p.zoneEid)){selectedChunk_=static_cast<int>(ci);selectedEntry_=static_cast<int>(ei);selectedEntity_=-1;selectedSpawn_=-1;openSelectedHierarchy_=true;viewerChunk_=static_cast<int>(ci);viewerEntry_=static_cast<int>(ei);sceneCameraInitialized_=false;found=true;break;}}}if(!found)status_="No matching zone entry was found in this NSF.";}}}else if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){const auto&c=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];ImGui::Text("Chunk %d",selectedChunk_);ImGui::Text("Type: %s (%u)",chunkTypeName(c.type),static_cast<unsigned>(c.type));ImGui::Text("Chunk ID: %04X",static_cast<unsigned>(c.chunkId));ImGui::Text("Size: %zu bytes",c.bytes.size());ImGui::Text("Compressed in NSF: %s",c.wasCompressed?"Yes":"No");if(c.type==0){ImGui::Text("Entry count: %zu",c.entries.size());if(c.entryTableValid&&!c.entries.empty()){const std::size_t u=16U+c.entries.size()*4U;const std::size_t used=static_cast<std::size_t>(c.bytes[u])|(static_cast<std::size_t>(c.bytes[u+1U])<<8U)|(static_cast<std::size_t>(c.bytes[u+2U])<<16U)|(static_cast<std::size_t>(c.bytes[u+3U])<<24U);ImGui::Text("Remaining space: %zu bytes",used<=c.bytes.size()?c.bytes.size()-used:0U);}ImGui::Text("Entry table: %s",c.entryTableValid?"Valid":"Invalid / unavailable");if(!c.entryTableError.empty())ImGui::TextWrapped("%s",c.entryTableError.c_str());if(selectedEntry_>=0&&static_cast<std::size_t>(selectedEntry_)<c.entries.size()){const auto&e=c.entries[static_cast<std::size_t>(selectedEntry_)];ImGui::Separator();ImGui::Text("Entry %d",selectedEntry_);if(e.valid){ImGui::Text("EID: %s (%08X)",Crash::eidToEName(e.eid).c_str(),e.eid);ImGui::Text("Type: %u",e.type);ImGui::Text("Items: %u",e.itemCount);ImGui::Text("Offset: 0x%zX | Size: %zu",e.offset,e.size);if(e.type==7&&e.zone.decoded){const auto&z=e.zone;ImGui::Separator();ImGui::Text("Zone Header: %zu bytes",z.headerSize);ImGui::Text("Worlds: %d | Zones: %d",z.worldCount,z.zoneCount);ImGui::Text("Cameras: %d | Entities: %d | Info: %d",z.cameraCount,z.entityCount,z.infoCount);ImGui::Text("Music: %d | Flags: %08X",z.music,static_cast<unsigned>(z.zoneFlags));ImGui::Separator();ImGui::Text("Layout position: %d, %d, %d",z.x,z.y,z.z);ImGui::Text("Dimensions: %d x %d x %d",z.width,z.height,z.depth);ImGui::Text("Collision depth: %u, %u, %u",z.collisionDepthX,z.collisionDepthY,z.collisionDepthZ);if(selectedEntity_>=0&&static_cast<std::size_t>(selectedEntity_)<z.entities.size()){const auto&ent=z.entities[static_cast<std::size_t>(selectedEntity_)];
 ImGui::Separator();if(ent.hasCameraIndex&&ent.hasCameraSubIndex){ImGui::TextDisabled("Camera-specific fields are available in the Camera tab.");}ImGui::Text("Declared length: %u | Properties: %zu",ent.declaredLength,ent.properties.size());if(!ent.error.empty())ImGui::TextWrapped("%s",ent.error.c_str());if(ImGui::BeginTable("EntityPropertyTableV2",5,ImGuiTableFlags_Borders|ImGuiTableFlags_RowBg|ImGuiTableFlags_Resizable|ImGuiTableFlags_SizingFixedFit|ImGuiTableFlags_ScrollX)){ImGui::TableSetupColumn("Property",ImGuiTableColumnFlags_WidthFixed,170.0f);ImGui::TableSetupColumn("ID",ImGuiTableColumnFlags_WidthFixed,65.0f);ImGui::TableSetupColumn("Type",ImGuiTableColumnFlags_WidthFixed,85.0f);ImGui::TableSetupColumn("Rows",ImGuiTableColumnFlags_WidthFixed,65.0f);ImGui::TableSetupColumn("Decoded values",ImGuiTableColumnFlags_WidthFixed,320.0f);ImGui::TableHeadersRow();for(const auto&prop:ent.properties){ImGui::TableNextRow();ImGui::TableSetColumnIndex(0);ImGui::TextUnformatted(entityPropertyName(static_cast<std::uint16_t>(prop.id)));ImGui::TableSetColumnIndex(1);ImGui::Text("0x%03X",static_cast<unsigned>(static_cast<std::uint16_t>(prop.id)));ImGui::TableSetColumnIndex(2);ImGui::Text("%u / %u B",prop.type,prop.elementSize);ImGui::TableSetColumnIndex(3);ImGui::Text("%d",prop.rowCount);ImGui::TableSetColumnIndex(4);if(!prop.error.empty())ImGui::TextDisabled("%s",prop.error.c_str());else if(!prop.positions.empty()){for(const auto&v:prop.positions)ImGui::Text("%d, %d, %d",v.x,v.y,v.z);}else if(!prop.intValues.empty()){std::string vals;for(std::size_t vi=0;vi<std::min<std::size_t>(prop.intValues.size(),8);++vi){if(vi)vals+=", ";vals+=std::to_string(prop.intValues[vi]);}if(prop.intValues.size()>8)vals+=" ...";ImGui::TextWrapped("%s",vals.c_str());}else ImGui::TextDisabled("%zu bytes (raw)",prop.dataSize);}ImGui::EndTable();}}}}else ImGui::TextWrapped("Entry could not be decoded: %s",e.error.c_str());}}else ImGui::TextDisabled("Specialized resource decoding is pending.");}else ImGui::TextDisabled("Select an NSD, spawn point, or NSF chunk.");ImGui::EndTabItem();}/* Keep Camera out of the inspector tab bar unless the selected Entity has both Camera identity properties. */if(nsfValid_&&selectedChunk_>=0&&static_cast<std::size_t>(selectedChunk_)<nsf_.chunks().size()){const auto&cameraChunk=nsf_.chunks()[static_cast<std::size_t>(selectedChunk_)];if(cameraChunk.type==0U&&selectedEntry_>=0&&static_cast<std::size_t>(selectedEntry_)<cameraChunk.entries.size()){const auto&cameraEntry=cameraChunk.entries[static_cast<std::size_t>(selectedEntry_)];if(cameraEntry.valid&&cameraEntry.type==7U&&cameraEntry.zone.decoded&&selectedEntity_>=0&&static_cast<std::size_t>(selectedEntity_)<cameraEntry.zone.entities.size()){const auto&selectedCamera=cameraEntry.zone.entities[static_cast<std::size_t>(selectedEntity_)];if(selectedCamera.hasCameraIndex&&selectedCamera.hasCameraSubIndex){if(ImGui::BeginTabItem("Camera")){drawCameraInspector();ImGui::EndTabItem();}}}}}ImGui::EndTabBar();}ImGui::End();}if(entityDataChanged_){nsf_.decodeZones(gameVersion_==GameVersion::Crash3);if(cameraListStructureChanged_){nsf_.decodeGools(nsfGoolVersion(gameVersion_));if(gameVersion_==GameVersion::Crash2||gameVersion_==GameVersion::Crash3)nsf_.decodeAnimationModels(gameVersion_==GameVersion::Crash3);cameraListStructureChanged_=false;}entityDataChanged_=false;cameraListBufferReady_.fill(false);}trackUndoHistory();
}
}

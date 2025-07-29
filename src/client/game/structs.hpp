#pragma once

#define STATIC_ASSERT_SIZE(struct, size)				static_assert(sizeof(struct) == size, "Size check")
#define STATIC_ASSERT_OFFSET(struct, member, offset)	static_assert(offsetof(struct, member) == offset, "Offset check")

namespace game
{

	// print
	enum
	{
		CON_CHANNEL_DONT_FILTER = 0x0,
		CON_CHANNEL_ERROR = 0x1,
		CON_CHANNEL_GAMENOTIFY = 0x2,
		CON_CHANNEL_BOLDGAME = 0x3,
		CON_CHANNEL_SUBTITLE = 0x4,
		CON_CHANNEL_OBITUARY = 0x5,
		CON_CHANNEL_LOGFILEONLY = 0x6,
		CON_CHANNEL_CONSOLEONLY = 0x7,
		CON_CHANNEL_GFX = 0x8,
		CON_CHANNEL_SOUND = 0x9,
		CON_CHANNEL_FILES = 0xA,
		CON_CHANNEL_DEVGUI = 0xB,
		CON_CHANNEL_PROFILE = 0xC,
		CON_CHANNEL_UI = 0xD,
		CON_CHANNEL_CLIENT = 0xE,
		CON_CHANNEL_SERVER = 0xF,
		CON_CHANNEL_SYSTEM = 0x10,
		CON_CHANNEL_PLAYERWEAP = 0x11,
		CON_CHANNEL_AI = 0x12,
		CON_CHANNEL_ANIM = 0x13,
		CON_CHANNEL_PHYS = 0x14,
		CON_CHANNEL_FX = 0x15,
		CON_CHANNEL_LEADERBOARDS = 0x16,
		CON_CHANNEL_PARSERSCRIPT = 0x17,
		CON_CHANNEL_SCRIPT = 0x18,
		CON_CHANNEL_NETWORK = 0x19,

		CON_BUILTIN_CHANNEL_COUNT = 0x1A,
	};

// Map IDs
#define THEATER_ID 37
#define PENTAGON_ID 77
#define COSMODROME_ID 189
#define COAST_ID 85
#define TEMPLE_ID 129
#define MOON_ID 163
#define PROTOTYPE_ID 3
#define ASYLUM_ID 50
#define SUMPF_ID 99
#define FACTORY_ID 90
#define FRONTEND_ID 5

// ScrVariable

#define VAR_MAX 65533

// ADDRESSES
#define SCR_VAR_PUB_ADDY    0x032C8580

// VAR_STATUS DEFS
#define VAR_STAT_FREE       0x00
#define VAR_STAT_MOVABLE    0x20
#define VAR_STAT_HEAD       0x40

// VAR_TYPE DEFS
#define VAR_UNDEFINED       0x00
#define VAR_BEGIN_REF       0x01
#define VAR_POINTER         0x01
#define VAR_STRING          0x02
#define VAR_ISTRING         0x03
#define VAR_VECTOR          0x04
#define VAR_END_REF         0x05
#define VAR_FLOAT           0x05
#define VAR_INTEGER         0x06
#define VAR_CODEPOS         0x07
#define VAR_PRECODEPOS      0x08
#define VAR_FUNCTION        0x09
#define VAR_STACK           0x0a
#define VAR_ANIMATION       0x0b
#define VAR_DEV_CODEPOS     0x0c
#define VAR_INCLUDE_CODEPOS 0x0d
#define VAR_THREAD          0x0e
#define VAR_NOTIFY_THREAD   0x0f
#define VAR_TIME_THREAD     0x10
#define VAR_CHLD_THREAD     0x11
#define VAR_OBJECT          0x12
#define VAR_DEAD_ENTITY     0x13
#define VAR_ENTITY          0x14
#define VAR_ARRAY           0x15
#define VAR_DEAD_THREAD     0x16
#define VAR_COUNT           0x17
#define VAR_THREAD_LIST     0x18
#define VAR_ENDON_LIST      0x19

	enum scriptInstance_t
	{
		    SCRIPTINSTANCE_SERVER = 0x0,
		    SCRIPTINSTANCE_CLIENT = 0x1,
		    SCRIPT_INSTANCE_MAX = 0x2,
	};

	union VariableUnion
	{
		int intValue;
		float floatValue;
		unsigned int stringValue;
		const float* vectorValue;
		const char* codePosValue;
		unsigned int pointerValue;
		struct VariableStackBuffer* stackValue;
		unsigned int entityOffset;
	};

	struct VariableValue
	{
		VariableUnion u;
		int type;
	};

	//
	// sounds
	//

	enum snd_asset_format : __int32
	{
		SND_ASSET_FORMAT_PCMS16 = 0x0,
		SND_ASSET_FORMAT_PCMS24 = 0x1,
		SND_ASSET_FORMAT_PCMS32 = 0x2,
		SND_ASSET_FORMAT_IEEE = 0x3,
		SND_ASSET_FORMAT_XMA4 = 0x4,
		SND_ASSET_FORMAT_MP3 = 0x5,
		SND_ASSET_FORMAT_MSADPCM = 0x6,
		SND_ASSET_FORMAT_WMA = 0x7,
	};

	enum snd_asset_channel : __int32
	{
		SND_ASSET_CHANNEL_L = 0x1,
		SND_ASSET_CHANNEL_R = 0x2,
		SND_ASSET_CHANNEL_C = 0x4,
		SND_ASSET_CHANNEL_LFE = 0x8,
		SND_ASSET_CHANNEL_LS = 0x10,
		SND_ASSET_CHANNEL_RS = 0x20,
		SND_ASSET_CHANNEL_LB = 0x40,
		SND_ASSET_CHANNEL_RB = 0x80,
	};

	enum snd_asset_flags : __int32
	{
		SND_ASSET_FLAG_DEFAULT = 0x0,
		SND_ASSET_FLAG_LOOPING = 0x1,
		SND_ASSET_FLAG_PAD_LOOP_BUFFER = 0x2,
	};

	struct snd_asset
	{
		unsigned int version;
		unsigned int frame_count;
		unsigned int frame_rate;
		unsigned int channel_count;
		unsigned int header_size;
		unsigned int block_size;
		unsigned int buffer_size;
		snd_asset_format format;
		snd_asset_channel channel_flags;
		snd_asset_flags flags;
		unsigned int seek_table_count;
		unsigned int* seek_table;
		unsigned int data_size;
		char* data;
	};

	struct PrimedSound
	{
		const char* name;
		char* buffer;
		unsigned int size;
	};

	struct StreamedSound
	{
		char* filename;
		PrimedSound* primeSnd;
	};

	struct LoadedSound
	{
		const char* name;
		snd_asset sound;
	};

	union SoundFileRef
	{
		LoadedSound* loadSnd;
		StreamedSound* streamSnd;
	};

	struct __declspec(align(4)) SoundFile
	{
		SoundFileRef u;
		unsigned __int8 type;
		unsigned __int8 exists;
	};

	struct snd_alias_t
	{
		const char* name;
		unsigned int id;
		const char* subtitle;
		const char* secondaryname;
		SoundFile* soundFile;
		unsigned int flags;
		unsigned int duck;
		unsigned int contextType;
		unsigned int contextValue;
		unsigned __int16 fluxTime;
		unsigned __int16 startDelay;
		unsigned __int16 reverbSend;
		unsigned __int16 centerSend;
		unsigned __int16 volMin;
		unsigned __int16 volMax;
		unsigned __int16 teamVolMod;
		unsigned __int16 pitchMin;
		unsigned __int16 pitchMax;
		unsigned __int16 teamPitchMod;
		unsigned __int16 distMin;
		unsigned __int16 distMax;
		unsigned __int16 distReverbMax;
		unsigned __int16 envelopMin;
		unsigned __int16 envelopMax;
		unsigned __int16 envelopPercentage;
		unsigned __int8 minPriorityThreshold;
		unsigned __int8 maxPriorityThreshold;
		unsigned __int8 probability;
		unsigned __int8 occlusionLevel;
		unsigned __int8 occlusionWetDry;
		unsigned __int8 minPriority;
		unsigned __int8 maxPriority;
		unsigned __int8 pan;
		unsigned __int8 dryCurve;
		unsigned __int8 wetCurve;
		unsigned __int8 dryMinCurve;
		unsigned __int8 wetMinCurve;
		unsigned __int8 limitCount;
		unsigned __int8 entityLimitCount;
		unsigned __int8 snapshotGroup;
	};

	union SndEntHandle
	{
		struct
		{
			unsigned __int32 entIndex : 12;
			unsigned __int32 useCount : 7;
			unsigned __int32 localClientNum : 2;
			unsigned __int32 isStationary : 1;
			unsigned __int32 isInKillCam : 1;
			unsigned __int32 team : 3;
			unsigned __int32 tag : 6;
		} field;
		int handle;
	};

	struct __declspec(align(4)) snd_occlusion_start_cache
	{
		float position[3];
		float value;
		bool valid;
	};

	struct snd_playback
	{
		int id;
		float attenuation;
		int lengthMs;
		int playedMs;
	};

	struct SndStartAliasInfo
	{
		const snd_alias_t* alias;
		SndEntHandle sndEnt;
		float org[3];
		float dir[3];
		float volModStart;
		int timeshift;
		float fadetime;
		int startDelay;
		snd_occlusion_start_cache* ocache;
		snd_playback* playback;
		int playbackId;
	};

	//
	// dvars
	//

#define DVAR_NOFLAG				0				// 0x0000
#define DVAR_ARCHIVE            (1 << 0)        // 0x0001
#define DVAR_USERINFO           (1 << 1)        // 0x0002
#define DVAR_SERVERINFO         (1 << 2)        // 0x0004
#define DVAR_SYSTEMINFO         (1 << 3)        // 0x0008
#define DVAR_INIT               (1 << 4)        // 0x0010
#define DVAR_LATCH              (1 << 5)        // 0x0020
#define DVAR_ROM                (1 << 6)        // 0x0040
#define DVAR_CHEAT              (1 << 7)        // 0x0080
#define DVAR_DEVELOPER          (1 << 8)        // 0x0100
#define DVAR_SAVED              (1 << 9)        // 0x0200
#define DVAR_NORESTART          (1 << 10)       // 0x0400
#define DVAR_CHANGEABLE_RESET   (1 << 12)       // 0x1000
#define DVAR_EXTERNAL           (1 << 14)       // 0x4000
#define DVAR_AUTOEXEC           (1 << 15)       // 0x8000
#define DVAR_UNRESTRICTED		(1 << 16)		// 0x10000

	enum DvarType
	{
		DVAR_TYPE_INVALID = 0x0,
		DVAR_TYPE_BOOL = 0x1,
		DVAR_TYPE_FLOAT = 0x2,
		DVAR_TYPE_FLOAT_2 = 0x3,
		DVAR_TYPE_FLOAT_3 = 0x4,
		DVAR_TYPE_FLOAT_4 = 0x5,
		DVAR_TYPE_INT = 0x6,
		DVAR_TYPE_ENUM = 0x7,
		DVAR_TYPE_STRING = 0x8,
		DVAR_TYPE_COLOR = 0x9,
		DVAR_TYPE_INT64 = 0xA,
		DVAR_TYPE_LINEAR_COLOR_RGB = 0xB,
		DVAR_TYPE_COLOR_XYZ = 0xC,
		DVAR_TYPE_COUNT = 0xD,
	};

	enum DvarSetSource
	{
		DVAR_SOURCE_INTERNAL = 0x0,
		DVAR_SOURCE_EXTERNAL = 0x1,
		DVAR_SOURCE_SCRIPT = 0x2,
		DVAR_SOURCE_DEVGUI = 0x3,
	};

	union DvarValue
	{
		bool enabled;
		int integer;
		unsigned int unsignedInt;
		__int64 integer64;
		unsigned __int64 unsignedInt64;
		float value;
		float vector[4];
		const char* string;
		char color[4];
	};

	union DvarLimits
	{
		struct
		{
			int stringCount;
			const char** strings;
		} enumeration;

		struct
		{
			int min;
			int max;
		} integer;

		struct
		{
			__int64 min;
			__int64 max;
		} integer64;

		struct
		{
			float min;
			float max;
		} value;

		struct
		{
			float min;
			float max;
		} vector;
	};

	struct dvar_s
	{
		const char* name;
		const char* description;
		int hash;
		unsigned int flags;
		DvarType type;
		bool modified;
		bool loadedFromSaveGame;
		DvarValue current;
		DvarValue latched;
		DvarValue reset;
		DvarValue saved;
		DvarLimits limits;
		dvar_s* hashNext;
	};
	STATIC_ASSERT_OFFSET(dvar_s, current, 0x18);
	static_assert(sizeof(dvar_s) == 0x70, "The size is not correct");

	// text and screen drawing stuff
	struct ScreenPlacement
	{
		float scaleVirtualToReal[2];
		float scaleVirtualToFull[2];
		float scaleRealToVirtual[2];
		float virtualViewableMin[2];
		float virtualViewableMax[2];
		float virtualTweakableMin[2];
		float virtualTweakableMax[2];
		float realViewportBase[2];
		float realViewportSize[2];
		float realViewportMid[2];
		float realViewableMin[2];
		float realViewableMax[2];
		float realTweakableMin[2];
		float realTweakableMax[2];
		float subScreen[2];
	};

	// fonts
	struct Font_s
	{
		const char* fontName;
		int pixelHeight;
		int glyphCount;
		void* material;
		void* glowMaterial;
		void* glyphs;
	};

	enum TextAlign
	{
		ALIGN_LEFT = 0,
		ALIGN_RIGHT = 2,
		ALIGN_CENTER = 3,
		ALIGN_TOP = 0,
		ALIGN_BOTTOM = 4,
		ALIGN_MIDDLE = 0xC
	};

	// video

	struct GfxWindowParms
	{
		HWND__* hwnd;
		int hz;
		bool fullscreen;
		int x;
		int y;
		int sceneWidth;
		int sceneHeight;
		int displayWidth;
		int displayHeight;
		int aaSamples;
	};
	static_assert(sizeof(GfxWindowParms) == 0x28);

#define ASPECT_RATIO(W, H) (((float)W) / ((float)H))

	enum
	{
		ASPECT_RATIO_AUTO,
		ASPECT_RATIO_STANDARD,
		ASPECT_RATIO_16_10,
		ASPECT_RATIO_16_9,
	};

	struct __declspec(align(4)) vidConfig_t
	{
		unsigned int sceneWidth;
		unsigned int sceneHeight;
		unsigned int displayWidth;
		unsigned int displayHeight;
		unsigned __int16 outputDisplayWidth;
		unsigned __int16 outputDisplayHeight;
		unsigned int displayFrequency;
		bool isToolMode;
		int isFullscreen;
		float aspectRatioWindow;
		float aspectRatioScenePixel;
		float aspectRatioDisplayPixel;
		unsigned int maxTextureSize;
		unsigned int maxTextureMaps;
		bool deviceSupportsGamma;
	};

	struct DxGlobals
	{
		HINSTANCE__* hinst;
		IDirect3D9* d3d9;
		IDirect3DDevice9* device;
		unsigned int adapterIndex;
		unsigned int vendorId;
		bool adapterNativeIsValid;
		int adapterNativeWidth;
		int adapterNativeHeight;
		int adapterFullscreenWidth;
		int adapterFullscreenHeight;
		bool supportsSceneNullRenderTarget;
		bool supportsIntZ;
		bool nvInitialized;
		bool nvStereoActivated;
		void* nvStereoHandle;
		void* nvDepthBufferHandle;
		void* nvFloatZBufferHandle;
		bool resizeWindow;
	};

	struct Material;
	struct GfxLightDef;

	struct GfxFilm
	{
		float filmMidStart;
		float filmMidEnd;
		float filmDarkFeather;
		float filmLightFeather;
		float filmBleach[3];
		float filmColorTemp[3];
		float filmHue[3];
		float filmSaturation[3];
		float filmDarkTint[3];
		float filmMidTint[3];
		float filmLightTint[3];
		float filmContrast[3];
		bool enabled;
		float filmLut;
		float sCurveEnable;
		float sCurveShoulderStrength;
		float sCurveLinearStrength;
		float sCurveLinearAngle;
		float sCurveToeStrength;
		float sCurveToeNumerator;
		float sCurveToeDenominator;
	};

	struct GfxBloom
	{
		float bloomTintWeights[4];
		float bloomColorScale[4];
		float bloomTintScale[4];
		float bloomCurveBreakpoint[4];
		float bloomCurveLoBlack[4];
		float bloomCurveLoGamma[4];
		float bloomCurveLoWhite[4];
		float bloomCurveLoRemapBlack[4];
		float bloomCurveLoRemapWhite[4];
		float bloomCurveHiBlack[4];
		float bloomCurveHiGamma[4];
		float bloomCurveHiWhite[4];
		float bloomCurveHiRemapBlack[4];
		float bloomCurveHiRemapWhite[4];
		float bloomExpansionControl[4];
		float bloomExpansionWeights[4];
		int bloomExpansionSource;
		float bloomBlurRadius;
		float bloomPersistence;
		float bloomStreakXLevels0[4];
		float bloomStreakXLevels1[4];
		float bloomStreakXInnerTint[3];
		float bloomStreakXOuterTint[3];
		float bloomStreakXTintControl[4];
		float bloomStreakXTint[3];
		float bloomStreakYLevels0[4];
		float bloomStreakYLevels1[4];
		float bloomStreakYInnerTint[3];
		float bloomStreakYOuterTint[3];
		float bloomStreakYTintControl[4];
		float bloomStreakYTint[3];
	};

	struct GfxReviveFx
	{
		bool enabled;
		float reviveEdgeColorTemp;
		float reviveEdgeSaturation;
		float reviveEdgeScale[3];
		float reviveEdgeContrast[3];
		float reviveEdgeOffset[3];
		float reviveEdgeMaskAdjust;
		float reviveEdgeAmount;
	};

	struct GfxLightScale
	{
		float diffuseScale;
		float specularScale;
	};

	struct GfxVisionSet
	{
		GfxFilm film;
		GfxBloom bloom;
		GfxReviveFx reviveFx;
		GfxLightScale charPrimaryLightScale;
	};

	struct GfxDepthOfField
	{
		float viewModelStart;
		float viewModelEnd;
		float nearStart;
		float nearEnd;
		float farStart;
		float farEnd;
		float nearBlur;
		float farBlur;
	};

	struct GfxDoubleVision
	{
		float direction[3];
		float motionBlurMagnitude;
		float deltaPerMS;
		float cur;
		float targ;
	};

	struct __declspec(align(4)) GfxCompositeFx
	{
		float distortionScale[2];
		float blurRadius;
		float distortionMagnitude;
		float frameRate;
		int lastUpdate;
		int frame;
		int startMSec;
		int currentTime;
		int duration;
		bool enabled;
		bool scriptEnabled;
	};

	struct GfxGenericFilter
	{
		bool passEnabled[3][16];
		Material* passMaterial[3][16];
		int passTarget[3][16];
		int passSampler0[3][16];
		int passSampler1[3][16];
		float passParam[3][16][16];
		int passQuads[3][16];
		float passFlareOcclusion[3][16];
		float sunPosition[3];
	};

	struct GfxPoison
	{
		float curAmountTarget;
		float curAmount;
	};

	struct __declspec(align(4)) GfxSaveScreenParam
	{
		float s0;
		float t0;
		float ds;
		float dt;
		int screenTimerId;
		unsigned __int8 mode;
	};

	struct __declspec(align(4)) GfxBlendSaveScreenBlurredParam
	{
		int fadeMsec;
		float s0;
		float t0;
		float ds;
		float dt;
		int screenTimerId;
		unsigned __int8 enabled;
	};

	struct __declspec(align(4)) GfxBlendSaveScreenFlashedParam
	{
		float intensityWhiteout;
		float intensityScreengrab;
		float s0;
		float t0;
		float ds;
		float dt;
		int screenTimerId;
		unsigned __int8 enabled;
	};

	struct GfxSaveScreenFx
	{
		GfxSaveScreenParam saveScreenParam;
		GfxBlendSaveScreenBlurredParam blendBlurredParam;
		GfxBlendSaveScreenFlashedParam blendFlashedParam;
	};

	union $ED5082F4EF9C51C3CAAE283CF5E38ECF
	{
		float m[4][4];
		float member[16];
	};

	struct float44
	{
		$ED5082F4EF9C51C3CAAE283CF5E38ECF ___u0;
	};

	struct __declspec(align(16)) GfxLight
	{
		unsigned __int8 type;
		unsigned __int8 canUseShadowMap;
		__int16 cullDist;
		float color[3];
		float dir[3];
		float origin[3];
		float radius;
		float cosHalfFovOuter;
		float cosHalfFovInner;
		int exponent;
		unsigned int spotShadowIndex;
		float angles[3];
		float spotShadowHiDistance;
		float diffuseColor[4];
		float specularColor[4];
		float shadowColor[4];
		float falloff[4];
		float attenuation[4];
		float aAbB[4];
		float cookieControl0[4];
		float cookieControl1[4];
		float cookieControl2[4];
		__declspec(align(8)) float44 viewMatrix;
		float44 projMatrix;
		GfxLightDef* def;
	};

	struct GfxViewport
	{
		int x;
		int y;
		int width;
		int height;
	};

	struct GfxExposureValue
	{
		float blackPoint[4];
		float whitePoint[4];
		float linearStart[4];
		float linearEnd[4];
		float remapStart[4];
		float remapEnd[4];
		float scurveStart[4];
		float scurveEnd[4];
		float bloomCurveLDR[4];
		float bloomCurveHDR[4];
		float bloomScale[4];
	};

	struct WaterFogDef
	{
		int startTime;
		int finishTime;
		float color[4];
		float fogStart;
		float density;
		float heightDensity;
		float baseHeight;
		float sunFogColor[4];
		float sunFogDir[3];
		float sunFogStartAng;
		float sunFogEndAng;
	};

	struct __declspec(align(16)) refdef_s
	{
		unsigned int x;
		unsigned int y;
		unsigned int width;
		unsigned int height;
		float tanHalfFovX;
		float tanHalfFovY;
		float fov_x;
		float vieworg[3];
		float yaw;
		float viewaxis[3][3];
		int time;
		float zNear;
		float zFar;
		GfxVisionSet visionset;
		float blurRadius;
		GfxDepthOfField dof;
		GfxDoubleVision doubleVision;
		GfxCompositeFx flameFx;
		GfxCompositeFx waterSheetingFx;
		GfxGenericFilter genericFilter;
		GfxPoison poisonFx;
		GfxCompositeFx electrifiedFx;
		GfxCompositeFx transportedFx;
		GfxSaveScreenFx saveScreenFx;
		float sunVisibility;
		GfxLight primaryLights[255];
		GfxViewport scissorViewport;
		bool useScissorViewport;
		int localClientNum;
		int hideMatureContent;
		int splitscreen;
		int playerTeleported;
		int oldExposureId;
		int newExposureId;
		GfxExposureValue exposureValue;
		float lerpcount;
		int lastTime;
		unsigned int exposureMode;
		float exposure;
		float postEmissiveBrightening;
		bool noLodCullOut;
		WaterFogDef waterFog;
		float extraCamPos[3];
		bool extraCamPosValid;
		bool extraCamLargeFrame;
		float preExtraCamVieworg[3];
		float preExtraCamViewaxis[3][3];
		float preExtraCamTanHalfFovX;
		float preExtraCamTanHalfFovY;
	};

	struct GfxMatrix
	{
		float m[4][4];
	};

	struct GfxViewParms
	{
		GfxMatrix viewMatrix;
		GfxMatrix projectionMatrix;
		GfxMatrix viewProjectionMatrix;
		GfxMatrix inverseViewProjectionMatrix;
		float origin[4];
		float axis[3][3];
		float depthHackNearClip;
		float zNear;
		float zFar;
	};

	// Console
	struct field_t
	{
		int cursor;
		int scroll;
		int drawWidth;
		int widthInPixels;
		float charHeight;
		int fixedSize;
		char buffer[256];
	};

	// Commands
	struct cmd_function_s
	{
		cmd_function_s* next;
		char* name;
		char* autoCompleteDir;
		char* autoCompleteExt;
		void (*function)(void);
		bool consoleAccess;
	};

	static_assert(sizeof(cmd_function_s) == 24);
	static_assert(offsetof(cmd_function_s, consoleAccess) == 20);

	struct meminfo_t
	{
		int total[2];
		int nonSwapTotal;
		int nonSwapMinSpecTotal;
		int typeTotal[54][2];
	};
}

// linkermod macros
#define VANILLA_DVAR(NAME, ADDRESS) static game::dvar_s*& NAME = *(game::dvar_s **)ADDRESS;
#define VANILLA_FONT(NAME, ADDRESS) static game::Font_s*& NAME = *(game::Font_s **)ADDRESS;
#define VANILLA_VALUE(NAME, TYPE, ADDRESS) static TYPE& NAME = *(TYPE*)ADDRESS;

VANILLA_VALUE(vidConfig, game::vidConfig_t, 0x3966148);
VANILLA_VALUE(cls_vidConfig, game::vidConfig_t, 0x2EE750C);
VANILLA_VALUE(dx, game::DxGlobals, 0x3963440);

VANILLA_DVAR(r_aspectRatio, 0x03B1FF88);
VANILLA_DVAR(com_wideScreen, 0x024817A8);
VANILLA_DVAR(r_reflectionProbeGenerate, 0x03B35038);
VANILLA_DVAR(r_reflectionProbeGenerateExit, 0x03B3503C);
VANILLA_DVAR(r_reflectionProbeRegenerateAll, 0x03B20030);

VANILLA_DVAR(aim_automelee_enabled, 0xba62f0);
VANILLA_DVAR(cg_drawFPS, 0x2f67b68);
VANILLA_DVAR(cg_drawFPSLabels, 0x2ff6840);
VANILLA_DVAR(player_backSpeedScale, 0xbcd0dc);
VANILLA_DVAR(player_strafeSpeedScale, 0xbcd1bc);
VANILLA_DVAR(cg_debugInfoCornerOffset, 0x2ff6850);
VANILLA_DVAR(zombietron, 0x0247FDE8);
VANILLA_DVAR(zombiemode, 0x0243FDD4);

VANILLA_FONT(smallDevFont, 0x2FF55F8);
VANILLA_FONT(bigDevFont, 0x2FF55FC);
VANILLA_FONT(consoleFont, 0x257613C);
VANILLA_FONT(bigFont, 0x2576134);
VANILLA_FONT(smallFont, 0x2576138);
VANILLA_FONT(boldFont, 0x2576140);
VANILLA_FONT(normalFont, 0x2576144);
VANILLA_FONT(extraBigFont, 0x2576148);
#pragma once

namespace game
{
#ifndef __cplusplus
#define ASSERT_STRUCT_SIZE(structure, size) static_assert(sizeof(structure) == size, "sizeof(" #structure ") != " #size);
#define ASSERT_STRUCT_OFFSET(structure, member, offset) static_assert(offsetof(structure, member) == offset, "offsetof(" #structure ", " #member ") != " #offset);
#else
#define ASSERT_STRUCT_SIZE(structure, size)
#define ASSERT_STRUCT_OFFSET(structure, member, offset)
#endif

#define VARIABLELIST_CHILD_SIZE 0x10000
#define VARIABLELIST_CHILD_BEGIN 0x6000

#define MAX_VARIABLES 65533

	enum ConsoleChannel : __int32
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
		CON_CHANNEL_LIVE = 0x17,
		CON_CHANNEL_PARSERSCRIPT = 0x18,
		CON_CHANNEL_SCRIPT = 0x19,
		CON_CHANNEL_SPAWNSYSTEM = 0x1A,
		CON_CHANNEL_COOPINFO = 0x1B,
		CON_CHANNEL_SERVERDEMO = 0x1C,
		CON_CHANNEL_DDL = 0x1D,
		CON_CHANNEL_NETWORK = 0x1E,
		CON_CHANNEL_SCHEDULER = 0x1F,
		CON_FIRST_DEBUG_CHANNEL = 0x1F,
		CON_CHANNEL_TASK = 0x20,
		CON_CHANNEL_SPU = 0x21,

		CON_BUILTIN_CHANNEL_COUNT = 0x22,
	};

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

	enum dvarFlag_t : int32_t
	{
		DVAR_NOFLAG = 0,
		DVAR_ARCHIVE = 1 << 0,
		DVAR_USERINFO = 1 << 1,
		DVAR_SERVERINFO = 1 << 2,
		DVAR_SYSTEMINFO = 1 << 3,
		DVAR_INIT = 1 << 4,
		DVAR_LATCH = 1 << 5,
		DVAR_ROM = 1 << 6,
		DVAR_CHEAT = 1 << 7,
		DVAR_DEVELOPER = 1 << 8,
		DVAR_SAVED = 1 << 9,
		DVAR_NORESTART = 1 << 10,
		DVAR_CHANGEABLE_RESET = 1 << 12,
		DVAR_EXTERNAL = 1 << 14,
		DVAR_AUTOEXEC = 1 << 15,
		DVAR_UNRESTRICTED = 1 << 16
	};

	enum dvarType_t : __int32
	{
		DVAR_TYPE_BOOL = 0x0,
		DVAR_TYPE_FLOAT = 0x1,
		DVAR_TYPE_FLOAT_2 = 0x2,
		DVAR_TYPE_FLOAT_3 = 0x3,
		DVAR_TYPE_FLOAT_4 = 0x4,
		DVAR_TYPE_INT = 0x5,
		DVAR_TYPE_ENUM = 0x6,
		DVAR_TYPE_STRING = 0x7,
		DVAR_TYPE_COLOR = 0x8,
		DVAR_TYPE_INT64 = 0x9,
		DVAR_TYPE_LINEAR_COLOR_RGB = 0xA,
		DVAR_TYPE_COLOR_XYZ = 0xB,

		DVAR_TYPE_COUNT = 0xC,
	};

	enum DvarSetSource
	{
		DVAR_SOURCE_INTERNAL = 0x0,
		DVAR_SOURCE_EXTERNAL = 0x1,
		DVAR_SOURCE_SCRIPT = 0x2,
		DVAR_SOURCE_DEVGUI = 0x3,
		DVAR_SOURCE_CT5 = 0x67,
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
		dvarType_t type;
		bool modified;
		bool loadedFromSaveGame;
		DvarValue current;
		DvarValue latched;
		DvarValue reset;
		DvarValue saved;
		DvarLimits limits;
		dvar_s* hashNext;
	};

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

	struct cmd_function_s
	{
		cmd_function_s* next;
		char* name;
		char* autoCompleteDir;
		char* autoCompleteExt;
		void (*function)(void);
		bool consoleAccess;
	};

	struct meminfo_t
	{
		int total[2];
		int nonSwapTotal;
		int nonSwapMinSpecTotal;
		int typeTotal[54][2];
	};

	enum HU_ALLOCATION_SCHEME
	{
		HU_SCHEME_DEFAULT = 0x0,
		HU_SCHEME_DEBUG = 0x1,
		HU_SCHEME_FIRSTFIT = 0x2,
		HU_SCHEME_FIXED = 0x3,
		HU_SCHEME_COUNT = 0x4,
	};

	struct HunkUser
	{
		HU_ALLOCATION_SCHEME scheme;
		unsigned int flags;
		const char* name;
		int type;
	};

	struct scrVarPub_t
	{
		const char* fieldBuffer;
		unsigned __int16 canonicalStrCount;
		bool developer;
		bool developer_script;
		bool evaluate;
		const char* error_message;
		int error_index;
		unsigned int time;
		unsigned int timeArrayId;
		unsigned int pauseArrayId;
		unsigned int levelId;
		unsigned int gameId;
		unsigned int animId;
		unsigned int freeEntList;
		unsigned int tempVariable;
		bool bInited;
		unsigned __int16 savecount;
		unsigned int checksum;
		unsigned int entId;
		unsigned int entFieldName;
		HunkUser* programHunkUser;
		const char* programBuffer;
		const char* endScriptBuffer;
		unsigned __int16* saveIdMap;
		unsigned __int16* saveIdMapRev;
	};

	enum scriptInstance_t
	{
		SCRIPTINSTANCE_SERVER = 0x0,
		SCRIPTINSTANCE_CLIENT = 0x1,
		SCRIPT_INSTANCE_MAX = 0x2,
	};

	enum class VarStat : __int32
	{
		FREE = 0x00,
		MOVABLE = 0x20,
		HEAD = 0x40
	};

	enum class VarType : __int32
	{
		UNDEFINED = 0x00,
		BEGIN_REF = 0x01,
		POINTER = 0x01,
		STRING = 0x02,
		ISTRING = 0x03,
		VECTOR = 0x04,
		END_REF = 0x05,
		FLOAT = 0x05,
		INTEGER = 0x06,
		CODEPOS = 0x07,
		PRECODEPOS = 0x08,
		FUNCTION = 0x09,
		STACK = 0x0A,
		ANIMATION = 0x0B,
		DEV_CODEPOS = 0x0C,
		INCLUDE_CODEPOS = 0x0D,
		THREAD = 0x0E,
		NOTIFY_THREAD = 0x0F,
		TIME_THREAD = 0x10,
		CHLD_THREAD = 0x11,
		OBJECT = 0x12,
		DEAD_ENTITY = 0x13,
		ENTITY = 0x14,
		ARRAY = 0x15,
		DEAD_THREAD = 0x16,
		COUNT = 0x17,
		THREAD_LIST = 0x18,
		ENDON_LIST = 0x19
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

	union ObjectInfo_u
	{
		unsigned __int16 entnum;
		unsigned __int16 size;
		unsigned __int16 nextEntId;
		unsigned __int16 self;
	};

	ASSERT_STRUCT_SIZE(ObjectInfo_u, 0x2);

	struct __declspec(align(2)) ObjectInfo
	{
		unsigned __int16 refCount;
		ObjectInfo_u u;
	};
	ASSERT_STRUCT_SIZE(ObjectInfo, 0x4);
	ASSERT_STRUCT_OFFSET(ObjectInfo, refCount, 0x0);
	ASSERT_STRUCT_OFFSET(ObjectInfo, u, 0x2);

	union VariableValueInternal_u
	{
		unsigned __int16 next;
		VariableUnion u;
		ObjectInfo o;
	};
	ASSERT_STRUCT_SIZE(VariableValueInternal_u, 0x4);

	struct VariableValueInternal_w_bits
	{
		unsigned int type : 5;
		unsigned int status : 2;
		unsigned int unk1 : 1;
		unsigned int name : 24;
	};

	union VariableValueInternal_w
	{
		unsigned int status;
		unsigned int type;
		unsigned int name;
		unsigned int classnum;
		unsigned int notifyName;
		unsigned int waitTime;
		unsigned int parentLocalId;
		VariableValueInternal_w_bits bits;
	};
	ASSERT_STRUCT_SIZE(VariableValueInternal_w, 0x4);

	union VariableValueInternal_v
	{
		unsigned __int16 next;
		unsigned __int16 index;
	};
	ASSERT_STRUCT_SIZE(VariableValueInternal_v, 0x2);

	union Variable_u
	{
		unsigned __int16 prev;
		unsigned __int16 prevSibling;
	};
	ASSERT_STRUCT_SIZE(Variable_u, 0x2);

	struct __declspec(align(2)) Variable
	{
		unsigned __int16 id;
		Variable_u u;
	};
	ASSERT_STRUCT_SIZE(Variable, 0x4);
	ASSERT_STRUCT_OFFSET(Variable, id, 0x0);
	ASSERT_STRUCT_OFFSET(Variable, u, 0x2);

	struct VariableValueInternal
	{
		Variable hash;
		VariableValueInternal_u u;
		VariableValueInternal_w w;
		VariableValueInternal_v v;
		unsigned __int16 nextSibling;
	};
	ASSERT_STRUCT_SIZE(VariableValueInternal, 0x10)

	struct scrVarGlob_t
	{
		VariableValueInternal parentVariables[VARIABLELIST_CHILD_BEGIN];
		VariableValueInternal childVariables[VARIABLELIST_CHILD_SIZE];
	};
	ASSERT_STRUCT_SIZE(scrVarGlob_t, 0x160000)
	ASSERT_STRUCT_OFFSET(scrVarGlob_t, childVariables, 0x60000)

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

		// ...
	};
}

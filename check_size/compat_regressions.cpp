#include <stddef.h>
#include <type_traits>
#include <psp2/audioout.h>
#include <psp2/dmac5.h>
#include <psp2/fios2kernel.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/ngs_internal.h>
#include <psp2common/fios2.h>
#include <psp2common/kernel/modulemgr.h>
#include <psp2common/kernel/sysmem.h>
#include <psp2common/kernel/threadmgr.h>
#include <psp2kern/appmgr.h>
#include <psp2kern/coredump.h>
#include <psp2kern/kernel/excpmgr.h>
#include <psp2kern/kernel/modulemgr.h>
#include <psp2kern/kernel/sm_comm.h>
#include <psp2kern/kernel/ssmgr.h>
#include <psp2kern/kernel/sysmem.h>
#include <psp2kern/kernel/sysmem/uid_class.h>
#include <psp2kern/kernel/sysroot.h>
#include <psp2kern/lowio/iftu.h>
#include <psp2kern/post_ss_mgr.h>
#include <psp2kern/types.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#define CHECK_ALIAS_OFFSET(type, new_member, old_member) \
	static_assert(offsetof(type, new_member) == offsetof(type, old_member), \
		#type "::" #old_member " alias offset mismatch")

CHECK_ALIAS_OFFSET(SceKernelMemBlockInfo, mapped_base, mappedBase);
CHECK_ALIAS_OFFSET(SceKernelMemBlockInfo, mapped_size, mappedSize);
CHECK_ALIAS_OFFSET(SceKernelMemBlockInfo, memory_type, memoryType);

CHECK_ALIAS_OFFSET(SceFiosOverlay, reserved, unk2);
CHECK_ALIAS_OFFSET(SceFiosGetListSyscallArgs, max_ids, data_0x04);
CHECK_ALIAS_OFFSET(SceFiosGetListSyscallArgs, actual_ids, data_0x08);
CHECK_ALIAS_OFFSET(SceFiosGetListSyscallArgs, out_ids_buffer_size, data_0x0C);
CHECK_ALIAS_OFFSET(SceFiosResolveSyncSyscallArgs, max_path, data_0x04);
CHECK_ALIAS_OFFSET(SceFiosResolveWithRangeSyncSyscallArgs, min_order, data_0x08);
CHECK_ALIAS_OFFSET(SceFiosResolveWithRangeSyncSyscallArgs, max_order, data_0x09);

CHECK_ALIAS_OFFSET(SceKernelSegmentInfo, reserved, res);
CHECK_ALIAS_OFFSET(SceKernelModuleInfo, reserved, unk28);

CHECK_ALIAS_OFFSET(SceAppMgrLaunchParam, attr, unk_4);
CHECK_ALIAS_OFFSET(SceAppMgrLaunchParam, process_exit_spawn_mode, unk_20);
CHECK_ALIAS_OFFSET(SceCoredumpTriggerParam, dump_level, data_0x04);
CHECK_ALIAS_OFFSET(SceCoredumpTriggerParam, output_mode, data_0x08);
CHECK_ALIAS_OFFSET(SceCoredumpTriggerParam, use_gpu_crash_filename, data_0x30);

CHECK_ALIAS_OFFSET(SceExcpmgrData, reserved, unused);
CHECK_ALIAS_OFFSET(SceExcpmgrExceptionContext, reserved68, unused68);
CHECK_ALIAS_OFFSET(SceExcpmgrExceptionContext, waypoint_control, unkD4);
CHECK_ALIAS_OFFSET(SceExcpmgrExceptionContext, waypoints, unk200);

CHECK_ALIAS_OFFSET(SceSblSmCommPair, result, data_00);
CHECK_ALIAS_OFFSET(SceSblSmCommPair, status, data_04);

CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, reserved, field_4);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, vbase, field_C);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, baseMemBlock, mirror_blockid);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, roundupUnitSize, field_2C);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, domain, field_30);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, allowedOpenFlags, field_34);
CHECK_ALIAS_OFFSET(SceKernelAllocMemBlockKernelOpt, requiredCapabilityMask, field_38);

CHECK_ALIAS_OFFSET(SceClass, object_heap_type, unk1C);
CHECK_ALIAS_OFFSET(SceIftuConvParams, bilinear, unk04);
CHECK_ALIAS_OFFSET(SceIftuFrameBuf, plane1_2_leftover_stride, leftover_align);
CHECK_ALIAS_OFFSET(SceIftuPlaneState, crop_top, vtop_padding);
CHECK_ALIAS_OFFSET(SceIftuPlaneState, crop_right, hright_padding);
CHECK_ALIAS_OFFSET(SceSblRsaPrivateKeyParam, reserved, unk_0x00);
CHECK_ALIAS_OFFSET(SceSelfAuthInfo, program_sceversion, padding);
CHECK_ALIAS_OFFSET(SceSelfAuthInfo, shared_secret, secret);

#undef CHECK_ALIAS_OFFSET
#pragma GCC diagnostic pop

static_assert(sizeof(SceKernelMutexInfo) == 0x3C,
	"Preserve the 0x3C SceKernelMutexInfo layout");
static_assert(sizeof(SceKernelMutexInfoExt) == 0x40,
	"SceKernelMutexInfoExt must include ceilingPriority");
static_assert(offsetof(SceKernelMutexInfoExt, ceilingPriority) == 0x3C,
	"SceKernelMutexInfoExt::ceilingPriority offset mismatch");

static_assert(std::is_same<decltype(&sceAudioOutSetVolume),
	int (*)(int, SceAudioOutChannelFlag, int *)>::value,
	"Preserve sceAudioOutSetVolume parameter types");
static_assert(std::is_same<decltype(&sceAudioOutSetConfig),
	int (*)(int, int, int, int)>::value,
	"sceAudioOutSetConfig accepts -1 and extended mode bits");
static_assert(std::is_same<decltype(&sceSblDmac5EncDec),
	int (*)(SceSblDmac5EncDecParam *, SceUInt32)>::value,
	"Preserve sceSblDmac5EncDec parameter types");
static_assert(std::is_same<decltype(&sceKernelGetMemBlockInfoByAddr),
	int (*)(void *, SceKernelMemBlockInfo *)>::value,
	"Preserve sceKernelGetMemBlockInfoByAddr parameter types");
static_assert(std::is_same<decltype(&ksceKernelAllocMemBlock),
	SceUID (*)(const char *, SceKernelMemBlockType, SceSize, SceKernelAllocMemBlockKernelOpt *)>::value,
	"Preserve ksceKernelAllocMemBlock parameter types");
static_assert(std::is_same<decltype(&ksceKernelLoadModule),
	SceUID (*)(const char *, int, SceKernelLMOption *)>::value,
	"Preserve ksceKernelLoadModule parameter types");
static_assert(std::is_same<SceKernelCoredumpTriggerFunc,
	int (*)(ScePID, SceKernelCoredumpStateUpdateCallback, SceKernelCoredumpStateFinishCallback, SceCoredumpTriggerParam *)>::value,
	"Preserve SceKernelCoredumpTriggerFunc callback signature");

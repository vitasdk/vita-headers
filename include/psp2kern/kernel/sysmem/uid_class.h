/**
 * \kernelgroup{SceSysmem}
 * \usage{psp2kern/kernel/sysmem/uid_class.h,SceSysmemForDriver_stub}
 */

#ifndef _PSP2KERN_KERNEL_SYSMEM_UID_CLASS_H_
#define _PSP2KERN_KERNEL_SYSMEM_UID_CLASS_H_

#include <vitasdk/build_utils.h>
#include <psp2kern/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int (* SceClassCallback)(void *item);

typedef struct SceClass {
	struct SceClass *next;
	struct SceClass *root; //!< Root UID meta-class returned by ::ksceKernelGetUIDClass.
	struct SceClass *prev;
	const char *name;
	struct SceClass *uidclass; //!< Parent UID class.
	unsigned int attributes; //!< The low byte is the class identifier assigned during registration.
	unsigned short itemsize;
	unsigned short itemsize_aligned;
	union {
		unsigned int object_heap_type; //!< Default object-heap allocation type, from 0 through 5.
		unsigned int SCE_DEPRECATED_EX(unk1C, "use object_heap_type instead");
	};
	SceClassCallback create_cb; //!< Constructor callback.
	SceClassCallback destroy_cb; //!< Destructor callback.
	unsigned int magic; //!< Must be set to 0xABCE9DA5.
} SceClass;
VITASDK_BUILD_ASSERT_EQ(0x2C, SceClass); // size is from FW 3.60

typedef struct SceObjectBase { // size is 0x8-bytes
	union {
		uint32_t sce_reserved[2];
		struct { // used by internally.
			void *object; // PUID entry, kernel heap object, etc...
			SceClass *sce_class;
		};
	};
	uint32_t data[];
} SceObjectBase;
VITASDK_BUILD_ASSERT_EQ(8, SceObjectBase);

SceClass *ksceKernelGetUIDClass(void);
SceClass *ksceKernelGetUIDDLinkClass(void);
SceClass *ksceKernelGetUIDHeapClass(void);
SceClass *ksceKernelGetUIDMemBlockClass(void);

int ksceUIDClassInitClass(SceClass *cls, const char *name, void *uidclass, SceSize itemsize, SceClassCallback create, SceClassCallback destroy);

int ksceKernelFindClassByName(const char *name, SceClass **cls);

/* Macros for backwards compatibility */
#define ksceKernelCreateClass(cls, name, uidclass, itemsize, create, destroy) ksceUIDClassInitClass(cls, name, uidclass, itemsize, create, destroy)

#define ksceKernelGetUidClass()         ksceKernelGetUIDClass()
#define ksceKernelGetUidDLinkClass()    ksceKernelGetUIDDLinkClass()
#define ksceKernelGetUidHeapClass()     ksceKernelGetUIDHeapClass()
#define ksceKernelGetUidMemBlockClass() ksceKernelGetUIDMemBlockClass()

#ifdef __cplusplus
}
#endif

#endif /* _PSP2KERN_KERNEL_SYSMEM_UID_CLASS_H_ */

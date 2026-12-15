/**
 * \usergroup{SceThreadMgr}
 * \usage{psp2/kernel/threadmgr/thread.h}
 */

#ifndef _PSP2_KERNEL_THREADMGR_THREAD_H_
#define _PSP2_KERNEL_THREADMGR_THREAD_H_

#include <vitasdk/build_utils.h>
#include <psp2/types.h>
#include <psp2/kernel/cpu.h>
#include <psp2common/kernel/threadmgr.h>

#ifdef __cplusplus
extern "C" {
#endif


/**
 * Create a thread
 *
 * @par Example:
 * @code
 * SceUID thid;
 * thid = sceKernelCreateThread("my_thread", threadFunc, 0x10000100, 0x10000, 0, 0, NULL);
 * @endcode
 *
 * @param name - An arbitrary thread name.
 * @param entry - The thread function to run when started.
 * @param initPriority - The initial priority of the thread. Less if higher priority.
 * @param stackSize - The size of the initial stack.
 * @param attr - The thread attributes, zero or more of ::SceThreadAttributes.
 * @param cpuAffinityMask - The CPU affinity mask
 *                          A thread can run only on the cores specified in the CPU affinity mask.
 *                          The CPU affinity mask can be specified by the logical sum of the following macros:
 *                          - SCE_KERNEL_CPU_MASK_USER_0
 *                          - SCE_KERNEL_CPU_MASK_USER_1
 *                          - SCE_KERNEL_CPU_MASK_USER_2
 *                          - SCE_KERNEL_CPU_MASK_SYSTEM (system-reserved core)
 *                          The following macro are also available to represent all available in userland CPU cores:
 *                          - SCE_KERNEL_CPU_MASK_USER_ALL
 *                          The following macro are also available to inherit affinity mask of the calling process:
 *                          - SCE_KERNEL_THREAD_CPU_AFFINITY_MASK_DEFAULT
 * @param option - Additional options specified by ::SceKernelThreadOptParam.

 * @return UID of the created thread, or an error code.
 */
SceUID sceKernelCreateThread(const char *name, SceKernelThreadEntry entry, int initPriority,
                             SceSize stackSize, SceUInt attr, int cpuAffinityMask,
                             const SceKernelThreadOptParam *option);

/**
 * Delate a thread
 *
 * @param thid - UID of the thread to be deleted.
 *
 * @return < 0 on error.
 */
int sceKernelDeleteThread(SceUID thid);

/**
 * Start a created thread
 *
 * @param thid - Thread id from ::sceKernelCreateThread
 * @param arglen - Length of the data pointed to by argp, in bytes
 * @param argp - Pointer to the arguments.
 */
int sceKernelStartThread(SceUID thid, SceSize arglen, void *argp);

/**
 * Exit a thread
 *
 * @param status - Exit status.
 */
int sceKernelExitThread(int status);

/**
  * Exit a thread and delete itself.
  *
  * @param status - Exit status
  */
int sceKernelExitDeleteThread(int status);

/**
  * Wait until a thread has ended.
  *
  * @param thid - Id of the thread to wait for.
  * @param stat - Exit status.
  * @param timeout - Timeout in microseconds (assumed).
  *
  * @return < 0 on error.
  */
int sceKernelWaitThreadEnd(SceUID thid, int *stat, SceUInt *timeout);

/**
  * Wait until a thread has ended and handle callbacks if necessary.
  *
  * @param thid - Id of the thread to wait for.
  * @param stat - Exit status.
  * @param timeout - Timeout in microseconds (assumed).
  *
  * @return < 0 on error.
  */
int sceKernelWaitThreadEndCB(SceUID thid, int *stat, SceUInt *timeout);

/**
  * Delay the current thread by a specified number of microseconds
  *
  * @param delay - Delay in microseconds.
  *
  * @par Example:
  * @code
  * sceKernelDelayThread(1000000); // Delay for a second
  * @endcode
  */
int sceKernelDelayThread(SceUInt delay);

/**
  * Delay the current thread by a specified number of microseconds and handle any callbacks.
  *
  * @param delay - Delay in microseconds.
  *
  * @par Example:
  * @code
  * sceKernelDelayThread(1000000); // Delay for a second
  * @endcode
  */
int sceKernelDelayThreadCB(SceUInt delay);

/**
 * Modify the attributes of the current thread.
 *
 * @param clearAttr - The thread attributes to clear.  One of ::SceThreadAttributes.
 * @param setAttr - The thread attributes to set.  One of ::SceThreadAttributes.
 *
 * @return < 0 on error.
 */
int sceKernelChangeCurrentThreadAttr(SceUInt clearAttr, SceUInt setAttr);

/**
  * Change the threads current priority.
  *
  * @param thid - The ID of the thread (from ::sceKernelCreateThread or ::sceKernelGetThreadId)
  * @param priority - The new priority (the lower the number the higher the priority)
  *
  * @par Example:
  * @code
  * int thid = sceKernelGetThreadId();
  * // Change priority of current thread to 16
  * sceKernelChangeThreadPriority(thid, 16);
  * @endcode
  *
  * @return 0 if successful, otherwise the error code.
  */
int sceKernelChangeThreadPriority(SceUID thid, int priority);

/**
 * Get the current priority of the thread you are in.
 *
 * @return The current thread priority
 */
int sceKernelGetThreadCurrentPriority(void);

/**
 * Get the exit status of a thread.
 *
 * @param[in]  thid   - The UID of the thread to check.
 * @param[out] status - Status out pointer
 * @return The exit status
 */
int sceKernelGetThreadExitStatus(SceUID thid, int *status);

/**
 * Get the room left on the calling thread's stack.
 *
 * Inside ::sceKernelCallWithChangeStack it counts from the low end of the buffer given there.
 *
 * @return The number of bytes between the low end of the stack and the stack pointer.
 */
int sceKernelCheckThreadStack(void);

/**
 * Get how much of a thread's stack was never used.
 *
 * A new stack is filled with 0xFFFFFFFF, apart from its lowest word, and starting the thread again
 * doesn't fill it again. The system scans up from the word above the lowest one for the first word
 * that isn't 0xFFFFFFFF, so the result shows the deepest the stack was used in any run, not where
 * the stack pointer is. A word the thread wrote 0xFFFFFFFF to counts as unused.
 *
 * @note The result is 16 times the index of that word, which is 4 times the unused bytes, so a
 * stack that was never used gives 4 times its size.
 *
 * @param thid - The thread ID, or 0 for the calling thread
 *
 * @return The free size as above, or < 0 on error.
 */
int sceKernelGetThreadStackFreeSize(SceUID thid);

/** A function that ::sceKernelCallWithChangeStack calls */
typedef int (*SceKernelChangeStackFunc)(int arg);

/**
 * Call a function on a stack that the caller gives.
 *
 * The function runs with its stack pointer in the buffer, and the thread's stack bounds, as
 * ::sceKernelCheckThreadStack and TLS see them, are the buffer's until it returns. The thread gets
 * its own bounds back after the call. Calls can be nested.
 *
 * @param base - The low end of the buffer to use as the stack
 * @param size - The size of the buffer in bytes
 * @param func - The function to call
 * @param arg - The argument to pass to it
 *
 * @return The value the function returns.
 */
int sceKernelCallWithChangeStack(void *base, SceSize size, SceKernelChangeStackFunc func, int arg);

/**
  * Get the status information for the specified thread.
  *
  * @param thid - Id of the thread to get status
  * @param info - Pointer to the info structure to receive the data.
  * Note: The structures size field should be set to
  * sizeof(SceKernelThreadInfo) before calling this function.
  *
  * @par Example:
  * @code
  * SceKernelThreadInfo status;
  * status.size = sizeof(SceKernelThreadInfo);
  * if(sceKernelGetThreadInfo(thid, &status) == 0)
  * { Do something... }
  * @endcode
  * @return 0 if successful, otherwise the error code.
  */
int sceKernelGetThreadInfo(SceUID thid, SceKernelThreadInfo *info);

/**
 * Retrive the runtime status of a thread.
 *
 * @param thid - UID of the thread to retrieve status.
 * @param status - Pointer to a ::SceKernelThreadRunStatus struct to receive the runtime status.
 *
 * @return 0 if successful, otherwise the error code.
 */
int sceKernelGetThreadRunStatus(SceUID thid, SceKernelThreadRunStatus *status);

/**
 * Retrive the cpu affinity mask of a thread.
 *
 * @param thid - UID of the thread to retrieve affinity mask for.
 *
 * @return current affinity mask if >= 0, otherwise the error code.
 */
int sceKernelGetThreadCpuAffinityMask(SceUID thid);

/**
 * Set the cpu affinity mask of a thread.
 *
 * @param thid - UID of the thread to retrieve affinity mask for.
 * @param mask - New cpu affinity mask.
 *
 * @return 0 if successful, otherwise the error code.
 */
int sceKernelChangeThreadCpuAffinityMask(SceUID thid, int mask);

/**
  * Get the current thread Id
  *
  * @return The thread id of the calling thread.
  */
int sceKernelGetThreadId(void);

/**
 * Get the process ID of in the running thread.
 *
 * @return process ID of in the running thread
 */
SceUID sceKernelGetProcessId(void);

/**
 * Register a handler for thread events
 * 
 * @param name      - Name of the thread event object
 * @param thid      - Thread ID of the target thread. Use 0x10027 to target all threads in the process
 * @param eventMask - Mask of ::SceKernelThreadEventType for this handler's valid events.
 * @param handler   - Handler function
 * @param userData  - User data to pass to the handler
 * 
 * @return ID of the thread event handler on success, < 0 on error
 */
SceUID sceKernelRegisterThreadEventHandler(const char *name, SceUID thid, SceInt32 eventMask, SceKernelThreadEventHandler handler, void *common);

/**
 * Unregister a thread event handler
 * 
 * @param id - The thread event handler to unregister
 * 
 * @return 0 on success, < 0 on error
 */
SceUID sceKernelUnregisterThreadEventHandler(SceUID id);

typedef struct SceKernelSystemInfo {
	SceSize   size;
	SceUInt32 activeCpuMask;

	struct {
		SceKernelSysClock idleClock;
		SceUInt32         comesOutOfIdleCount;
		SceUInt32         threadSwitchCount;
	} cpuInfo[4];
} SceKernelSystemInfo;
VITASDK_BUILD_ASSERT_EQ(0x48, SceKernelSystemInfo);

/**
 * Get the system information
 *
 * @param info - Pointer to a ::SceKernelSystemInfo structure
 *
 * @return 0 on success, < 0 on error
 */
int sceKernelGetSystemInfo(SceKernelSystemInfo *info);

/**
 * Get the type of a Threadmgr uid
 *
 * @param uid - The uid to get the type from
 *
 * @return The type, < 0 on error
 */
SceKernelIdListType sceKernelGetThreadmgrUIDClass(SceUID uid);

/**
 * @brief sceKernelGetThreadTLSAddr gets an address to a 4 bytes area of TLS memory for the specified thread
 * @param thid - The UID of the thread to access TLS
 * @param key - the TLS keyslot index
 * @return pointer to TLS memory
 */
void *sceKernelGetThreadTLSAddr(SceUID thid, int key);

/**
 * @brief sceKernelGetTLSAddr get pointer to TLS key area for current thread
 * @param key - the TLS keyslot index
 * @return pointer to TLS key value
 */
void *sceKernelGetTLSAddr(int key);

/**
 * Get the system time (wide version)
 *
 * @return The system time
 */
SceInt64 sceKernelGetSystemTimeWide(void);


#ifdef __cplusplus
}
#endif

#endif /* _PSP2_KERNEL_THREADMGR_THREAD_H_ */

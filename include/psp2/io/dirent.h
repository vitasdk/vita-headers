/**
 * \usergroup{SceDirEnt}
 * \usage{psp2/io/dirent.h}
 */


#ifndef _PSP2_IO_DIRENT_H_
#define _PSP2_IO_DIRENT_H_

#include <psp2/types.h>
#include <psp2common/kernel/iofilemgr.h>

#ifdef __cplusplus
extern "C" {
#endif


/**
  * Open a directory
  *
  * @par Example:
  * @code
  * int dfd;
  * dfd = sceIoDopen("device:/");
  * if(dfd >= 0)
  * { Do something with the file descriptor }
  * @endcode
  * @param dirname - The directory to open for reading.
  * @return If >= 0 then a valid file descriptor, otherwise a Sony error code.
  */
SceUID sceIoDopen(const char *dirname);

/**
  * Reads an entry from an opened file descriptor.
  *
  * @param fd - Already opened file descriptor (using ::sceIoDopen)
  * @param dir - Pointer to a ::SceIoDirent structure to hold the file information
  *
  * @return Read status
  * -   0 - No more directory entries left
  * - > 0 - More directory entries to go
  * - < 0 - Error
  */
int sceIoDread(SceUID fd, SceIoDirent *dir);

/**
  * Close an opened directory file descriptor
  *
  * @param fd - Already opened file descriptor (using ::sceIoDopen)
  * @return < 0 on error
  */
int sceIoDclose(SceUID fd);

/**
  * Open a directory asynchronously.
  *
  * The request is queued and the call returns at once with the UID of an event. The request's
  * result can be taken by waiting on that event with ::sceKernelWaitEvent for pattern 1, and the
  * event is released with ::sceIoComplete afterwards. Without a parameter block, the event's user
  * data is the 64-bit result, sign-extended for an error. With one, the user data is the block's
  * address and the system writes the result to the block's first 8 bytes.
  *
  * @param dirname - The directory to open for reading.
  * @param param - An optional 0x18 byte parameter block that receives the result, or NULL
  *
  * @return The UID of the request's event, or < 0 on error. The request's result is the file descriptor, or < 0 on error.
  */
SceUID sceIoDopenAsync(const char *dirname, void *param);

/**
  * Read an entry from an opened directory asynchronously.
  *
  * The request is queued and the call returns at once with the UID of an event. The request's
  * result can be taken by waiting on that event with ::sceKernelWaitEvent for pattern 1, and the
  * event is released with ::sceIoComplete afterwards. Without a parameter block, the event's user
  * data is the 64-bit result, sign-extended for an error. With one, the user data is the block's
  * address and the system writes the result to the block's first 8 bytes.
  *
  * @param fd - Already opened file descriptor (using ::sceIoDopen or ::sceIoDopenAsync)
  * @param dir - Pointer to a ::SceIoDirent structure to hold the file information
  * @param param - An optional 0x18 byte parameter block that receives the result, or NULL
  *
  * @return The UID of the request's event, or < 0 on error. The request's result is > 0 while there are entries left, 0 once there are none, or < 0 on error.
  */
SceUID sceIoDreadAsync(SceUID fd, SceIoDirent *dir, void *param);

/**
  * Close an opened directory file descriptor asynchronously.
  *
  * The request is queued and the call returns at once with the UID of an event. The request's
  * result can be taken by waiting on that event with ::sceKernelWaitEvent for pattern 1, and the
  * event is released with ::sceIoComplete afterwards. Without a parameter block, the event's user
  * data is the 64-bit result, sign-extended for an error. With one, the user data is the block's
  * address and the system writes the result to the block's first 8 bytes.
  *
  * @param fd - Already opened file descriptor (using ::sceIoDopen or ::sceIoDopenAsync)
  * @param param - An optional 0x18 byte parameter block that receives the result, or NULL
  *
  * @return The UID of the request's event, or < 0 on error. The request's result is 0, or < 0 on error.
  */
SceUID sceIoDcloseAsync(SceUID fd, void *param);

#ifdef __cplusplus
}
#endif

#endif /* _PSP2_IO_DIRENT_H_ */


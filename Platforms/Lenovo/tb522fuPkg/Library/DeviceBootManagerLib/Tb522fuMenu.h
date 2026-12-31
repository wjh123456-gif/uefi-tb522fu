/** @file
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef TB522FU_MENU_H_
#define TB522FU_MENU_H_

typedef enum {
  Tb522fuMenuShell,
} TB522FU_MENU_CHOICE;

/* Returns only when the shell was chosen; reboot and power off do not return. */
TB522FU_MENU_CHOICE
Tb522fuMenuRun (VOID);

/* Publish \EFI\tb522fu\tb522fu.dtb for Linux, if present (Tb522fuDtb.c). */
VOID
Tb522fuDtbInstall (VOID);

/* Keep Reboot and Shut down from hanging (Tb522fuReset.c). */
VOID
Tb522fuResetHookInstall (VOID);

/* Debug fastboot over USB as "tb522fu-uefi" (Tb522fuFastboot.c). */
VOID
Tb522fuFastbootStart (VOID);

#endif

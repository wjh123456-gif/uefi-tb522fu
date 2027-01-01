/** @file
  Tb522fu boot manager hooks, from Mu-Silicium's Qualcomm PlatformBootManagerLib.

  SPDX-License-Identifier: BSD-2-Clause
**/
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DeviceBootManagerLib.h>
#include <Library/RfsProtectionLib.h>
#include <Library/UefiBootManagerLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiLib.h>
#include <Library/ArmSmcLib.h>
#include <Library/ArmLib.h>
#include <Library/HobLib.h>
#include <Pi/PiHob.h>
#include <Protocol/Timer.h>
#include <Protocol/HardwareInterrupt.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DiskIo.h>
#include <Protocol/PartitionInfo.h>
#include <Guid/Gpt.h>

#include "Tb522fu.h"

//
// Start \EFI\BOOT\BOOTAA64.EFI (rEFInd or another boot manager) from the
// first file system that has it. Returns only if none starts.
//
STATIC
BOOLEAN
StartEspLoader (
  VOID
  )
{
  EFI_HANDLE                *Handles;
  UINTN                     Count;
  UINTN                     Index;
  EFI_DEVICE_PATH_PROTOCOL  *Path;
  EFI_HANDLE                Image;
  BOOLEAN                   Found;
  EFI_PARTITION_INFO_PROTOCOL *Partition;

  Found = FALSE;
  EfiBootManagerConnectAll ();
  if (EFI_ERROR (gBS->LocateHandleBuffer (ByProtocol, &gEfiSimpleFileSystemProtocolGuid, NULL, &Count, &Handles))) {
    return FALSE;
  }

  for (Index = 0; Index < Count; Index++) {
    if (EFI_ERROR (gBS->HandleProtocol (Handles[Index], &gEfiPartitionInfoProtocolGuid, (VOID **)&Partition)) ||
        Partition->Type != PARTITION_TYPE_GPT ||
        !CompareGuid (&Partition->Info.Gpt.PartitionTypeGUID, &gEfiPartTypeSystemPartGuid)) {
      continue;
    }
    Path = FileDevicePath (Handles[Index], EFI_REMOVABLE_MEDIA_FILE_NAME);
    if (Path == NULL) {
      continue;
    }

    if (!EFI_ERROR (gBS->LoadImage (TRUE, gImageHandle, Path, NULL, 0, &Image))) {
      Found = TRUE;
      gBS->StartImage (Image, NULL, NULL);
      gBS->UnloadImage (Image);
    }

    FreePool (Path);
  }

  FreePool (Handles);
  return Found;
}


// AndroidBoot.efi in the firmware volume (FILE_GUID in AndroidBoot.inf).
STATIC EFI_GUID  mAndroidBootFileGuid = {
  0x2F6C1A4E, 0x8B3D, 0x4C57, { 0xA1, 0xE9, 0x6D, 0x0B, 0x7F, 0x3C, 0x5A, 0x21 }
};

// Start an application from our own firmware volume by its file GUID.
STATIC
VOID
StartFvApp (
  IN EFI_GUID  *FileGuid,
  IN CHAR16    *Name
  )
{
  EFI_STATUS                         Status;
  EFI_LOADED_IMAGE_PROTOCOL         *LoadedImage;
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH  FileNode;
  EFI_DEVICE_PATH_PROTOCOL          *DevicePath;
  EFI_BOOT_MANAGER_LOAD_OPTION       Option;

  Status = gBS->HandleProtocol (gImageHandle, &gEfiLoadedImageProtocolGuid, (VOID **)&LoadedImage);
  if (EFI_ERROR (Status)) {
    return;
  }

  EfiInitializeFwVolDevicepathNode (&FileNode, FileGuid);
  DevicePath = AppendDevicePathNode (DevicePathFromHandle (LoadedImage->DeviceHandle), (EFI_DEVICE_PATH_PROTOCOL *)&FileNode);
  if (DevicePath == NULL) {
    return;
  }

  Status = EfiBootManagerInitializeLoadOption (&Option, LoadOptionNumberUnassigned, LoadOptionTypeBoot, LOAD_OPTION_ACTIVE, Name, DevicePath, NULL, 0);
  FreePool (DevicePath);
  if (EFI_ERROR (Status)) {
    return;
  }

  {
    volatile UINT32 *Fb = (volatile UINT32 *)0xFC800000UL;
    for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 1064; x < 1064 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  }
  EfiBootManagerBoot (&Option);
  Print (L"startfvapp: boot returned %r\n", Option.Status);
  {
    volatile UINT32 *Fb = (volatile UINT32 *)0xFC800000UL;
    for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 1264; x < 1264 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  }
  EfiBootManagerFreeLoadOption (&Option);
  {
    volatile UINT32 *Fb = (volatile UINT32 *)0xFC800000UL;
    for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 1464; x < 1464 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  }
}

STATIC
VOID
DummyNotify (
  IN EFI_EVENT Event,
  IN VOID     *Context) 
{
  return;
}

EFI_HANDLE
EFIAPI
DeviceBootManagerBeforeConsole (
  OUT EFI_DEVICE_PATH_PROTOCOL  **DevicePath,
  OUT BDS_CONSOLE_CONNECT_ENTRY **PlatformConsoles)
{
  return NULL;
}

EFI_DEVICE_PATH_PROTOCOL**
EFIAPI
DeviceBootManagerAfterConsole ()
{
  EFI_STATUS Status;
  EFI_EVENT  InitEvent;
  volatile UINT32 *Fb = (volatile UINT32 *)0xFC800000UL;

  // Create SD Card Init Event
  Status = gBS->CreateEventEx (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, DummyNotify, NULL, &gSdCardInitGuid, &InitEvent);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Create SD Card Init Event! Status = %r\n", __FUNCTION__, Status));
    return NULL;
  }

  // Init SD Card
  gBS->SignalEvent (InitEvent);
  gBS->CloseEvent  (InitEvent);

  // Start Visor from a real ESP. Missing or failed loaders fall through
  // to Android; never publish an embedded ESP disk.
  Tb522fuResetHookInstall ();
  for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 64; x < 64 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  Tb522fuDtbInstall ();
  for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 264; x < 264 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  // Fastboot service disabled: its 5 ms FbPoll USB timer event hangs the
  // system (fix24 test: skipping it lets the full QCOM config reach the Shell).
  // Tb522fuFastbootStart ();
  for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 464; x < 464 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;
  StartEspLoader ();
  for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 664; x < 664 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;

  {
    UINT64  El;
    __asm__ volatile ("mrs %0, CurrentEL" : "=r" (El));
    Print (L"el=%lu\n", (UINT32)(El >> 2));
  }
  {
    EFI_GUID  LoaderGuid = { 0x0f0a492e, 0x5a6a, 0x49f6, { 0xa1, 0xbf, 0x74, 0x3c, 0x87, 0xab, 0x1c, 0xfe } };
    VOID      *P = NULL;
    EFI_STATUS S = gBS->LocateProtocol (&LoaderGuid, NULL, &P);
    Print (L"loader: %r ptr=%p\n", S, P);
  }
  {
    EFI_GUID  EntryGuid = { 0xDAEE82E6, 0x8090, 0x4E72, { 0xBF, 0xB9, 0x78, 0xC1, 0x3C, 0xD4, 0xE3, 0x59 } };
    EFI_HOB_GUID_TYPE  *Hob = GetFirstGuidHob (&EntryGuid);
    if (Hob != NULL && GET_GUID_HOB_DATA_SIZE (Hob) >= sizeof (UINT64)) {
      Print (L"entryarg=%lx\n", *(UINT64 *) GET_GUID_HOB_DATA (Hob));
    } else {
      Print (L"entryarg: no hob\n");
    }
  }
  {
    EFI_HANDLE  *Handles = NULL;
    UINTN       Count = 0;
    EFI_STATUS  S = gBS->LocateHandleBuffer (ByProtocol, &gEfiSimpleFileSystemProtocolGuid, NULL, &Count, &Handles);
    Print (L"vol: %r count=%lu\n", S, Count);
    if (!EFI_ERROR (S)) {
      for (UINTN i = 0; i < Count; i++) {
        EFI_SIMPLE_FILE_SYSTEM_PROTOCOL  *Fs;
        EFI_FILE_PROTOCOL                *Root, *F;
        if (EFI_ERROR (gBS->HandleProtocol (Handles[i], &gEfiSimpleFileSystemProtocolGuid, (VOID **)&Fs)) ||
            EFI_ERROR (Fs->OpenVolume (Fs, &Root))) {
          Print (L" vol%lu: open fail\n", i);
          continue;
        }
        S = Root->Open (Root, &F, L"\\EFI\\UniXNU\\unixnu.toml", EFI_FILE_MODE_READ, 0);
        Print (L" vol%lu: toml=%r\n", i, S);
        if (!EFI_ERROR (S)) {
          F->Close (F);
        }
        Root->Close (Root);
      }
      FreePool (Handles);
    }
  }
  {
    EFI_HANDLE  *H = NULL;
    UINTN       C = 0;
    if (!EFI_ERROR (gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &C, &H))) {
      for (UINTN i = 0; i < C; i++) {
        EFI_STATUS  S = gBS->ConnectController (H[i], NULL, NULL, TRUE);
        Print (L" conn%lu=%r\n", i, S);
      }
      FreePool (H);
    }
  }
  {
    EFI_HANDLE  *H = NULL;
    UINTN       C = 0;
    EFI_STATUS  S = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &C, &H);
    Print (L"blk: %r count=%lu\n", S, C);
    if (!EFI_ERROR (S)) {
      for (UINTN i = 0; i < C; i++) {
        VOID                   *P = NULL;
        EFI_BLOCK_IO_PROTOCOL  *Bio = NULL;
        EFI_STATUS  S1 = gBS->HandleProtocol (H[i], &gEfiDiskIoProtocolGuid, &P);
        EFI_STATUS  S2 = gBS->HandleProtocol (H[i], &gEfiSimpleFileSystemProtocolGuid, &P);
        gBS->HandleProtocol (H[i], &gEfiBlockIoProtocolGuid, (VOID **)&Bio);
        Print (L" blk%lu: dio=%r fs=%r bs=%u last=%lu\n", i, S1, S2, Bio ? Bio->Media->BlockSize : 0, Bio ? Bio->Media->LastBlock : 0);
      }
      FreePool (H);
    }
  }
  Print (L"diag done\n");
  StartFvApp (&mAndroidBootFileGuid, L"Android");
  Print (L"androidboot returned\n");
  for (UINTN y = 2112; y < 2112 + 96; y++) for (UINTN x = 864; x < 864 + 96; x++) Fb[y * 3840 + x] = 0x00FFFFFF;

  return NULL;
}

EFI_DEVICE_PATH_PROTOCOL**
EFIAPI
DeviceBootManagerOnDemandConInConnect ()
{
  EFI_STATUS Status;
  EFI_EVENT  InitEvent;

  // Create USB Controller Start Event
  Status = gBS->CreateEventEx (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, DummyNotify, NULL, &gUsbControllerInitGuid, &InitEvent);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Create USB Port Controller Start Event! Status = %r\n", __FUNCTION__, Status));
    return NULL;
  }

  // Start USB Controller
  gBS->SignalEvent (InitEvent);
  gBS->CloseEvent  (InitEvent);

  return NULL;
}

VOID
EFIAPI
DeviceBootManagerProcessBootCompletion (OUT EFI_BOOT_MANAGER_LOAD_OPTION *BootOption)
{
  return;
}

EFI_STATUS
EFIAPI
DeviceBootManagerPriorityBoot (IN OUT EFI_BOOT_MANAGER_LOAD_OPTION *BootOption)
{
  return EFI_SUCCESS;
}

//
// Nothing could start (no Visor and no Android): the UEFI Shell from the
// firmware volume, the last thing UEFI can offer.
//
VOID
EFIAPI
DeviceBootManagerUnableToBoot ()
{
  Print (L"unable to boot: starting UEFI Shell\n");
  StartFvApp (&gUefiShellFileGuid, L"UEFI Shell");
}

VOID
EFIAPI
DeviceBootManagerBdsEntry ()
{
  // Protect Shared RFS Area
  ProtectRfsSharedArea ();
}

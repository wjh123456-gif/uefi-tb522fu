/** @file
  TB522FU PlatformPeim.

  The QCOM DXE drivers that come from the stock firmware (Binaries/tb522fu)
  look up several Qualcomm HOBs that the original Qualcomm PEI built
  (QcomPkg/Library/PlatformPeiLib):
    - gEfiInfoBlkHobGuid          (Info Blk address)
    - gEfiProdmodeHobGuid         (prod mode flag)
    - gEfiSchedulerInterfaceHobGuid (XBL kernel/scheduler protocol address)
  The Silicium SEC only builds the FV HOB, so EnvDxe and SmemDxe hit their
  asserts (DebugAssert + dead loop) and the dispatcher never returns.
  The scheduler address is found the same way QcomPkg does it: scan the XBL
  reserved region for the XBL HOB registration function and parse its
  ADRP/ADD pairs for the protocol GUID.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PcdLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryMapHelperLib.h>

STATIC
VOID
ParseAdrpInstruction (
  IN  UINT32                Instruction,
  IN  UINT64                InstructionLocation,
  OUT EFI_PHYSICAL_ADDRESS  *BaseAddress,
  OUT UINT32                *Register
  )
{
  UINT32  ImmHi = (Instruction >> 5)  & 0x7FFFF;
  UINT32  ImmLo = (Instruction >> 29) & 0x3;
  INT32   Imm21 = (INT32)((ImmHi << 2) | ImmLo);

  if (Imm21 & 0x100000) {
    Imm21 |= 0xFFE00000;
  }

  *BaseAddress = (InstructionLocation & ~0xFFFULL) + ((INT64)Imm21 << 12);
  *Register    = Instruction & 0x1F;
}

STATIC
VOID
ParseAddInstruction (
  IN  UINT32  Instruction,
  OUT UINT32  *AddressOffset,
  OUT UINT32  *SourceRegister,
  OUT UINT32  *TargetRegister
  )
{
  *AddressOffset  = (Instruction >> 10) & 0xFFF;
  *SourceRegister = (Instruction >> 5)  & 0x1F;
  *TargetRegister = Instruction         & 0x1F;
}

STATIC
EFI_PHYSICAL_ADDRESS
ParseHobFunction (
  IN EFI_PHYSICAL_ADDRESS  FunctionStart,
  IN EFI_PHYSICAL_ADDRESS  RegionBase,
  IN UINT64                RegionLength,
  IN EFI_GUID             *ProtocolGuid
  )
{
  EFI_PHYSICAL_ADDRESS  ProtocolAddress  = 0;
  UINT64                AdrpRegValue[32] = { 0 };
  BOOLEAN               GuidMatched      = FALSE;
  EFI_PHYSICAL_ADDRESS  RegionEnd        = RegionBase + RegionLength;

  for (UINT32 Count = 0; Count < 1024; Count++) {
    EFI_PHYSICAL_ADDRESS  Current = FunctionStart + (UINT64)Count * 4;
    UINT32                Instruction;

    if (Current + 4 > RegionEnd) {
      break;
    }

    Instruction = *(volatile UINT32 *)Current;

    if (Instruction == 0xD65F03C0) {
      break;
    }

    if ((Instruction & 0x9F000000) == 0x90000000) {
      EFI_PHYSICAL_ADDRESS  BaseAddress;
      UINT32                Register;

      ParseAdrpInstruction (Instruction, Current, &BaseAddress, &Register);
      AdrpRegValue[Register] = BaseAddress;
    }

    if ((Instruction & 0xFFC00000) == 0x91000000) {
      UINT32  AddressOffset;
      UINT32  SourceRegister;
      UINT32  TargetRegister;

      ParseAddInstruction (Instruction, &AddressOffset, &SourceRegister, &TargetRegister);
      if (AdrpRegValue[TargetRegister] == 0) {
        continue;
      }

      AdrpRegValue[TargetRegister] += AddressOffset;

      if ((AdrpRegValue[TargetRegister] >= RegionBase) &&
          (AdrpRegValue[TargetRegister] + sizeof (EFI_GUID) <= RegionEnd) &&
          (CompareGuid ((EFI_GUID *)AdrpRegValue[TargetRegister], ProtocolGuid) != 0))
      {
        GuidMatched = TRUE;
        continue;
      }

      ProtocolAddress = AdrpRegValue[TargetRegister];
    }
  }

  return GuidMatched ? ProtocolAddress : 0;
}

STATIC
EFI_PHYSICAL_ADDRESS
ScanRegionForHobFunction (
  IN EFI_PHYSICAL_ADDRESS  Base,
  IN UINT64                Length,
  IN EFI_GUID              *ProtocolGuid,
  IN BOOLEAN               Strict
  )
{
  if (Length < 0x100) {
    return 0;
  }

  for (EFI_PHYSICAL_ADDRESS Current = Base; Current + 0x40 < Base + Length; Current += 4) {
    if (*(volatile UINT64 *)Current != 0xA9017BFDD10083FFULL) {
      continue;
    }

    if (Strict && ((*(volatile UINT32 *)(Current + 32) & 0xFFFFFFE0) != 0x52800100)) {
      continue;
    }

    EFI_PHYSICAL_ADDRESS  Addr = ParseHobFunction (Current, Base, Length, ProtocolGuid);
    if (Addr != 0) {
      return Addr;
    }
  }

  return 0;
}

STATIC
EFI_PHYSICAL_ADDRESS
FindXblHobAddress (
  IN EFI_GUID  *ProtocolGuid
  )
{
  EFI_MEMORY_REGION_DESCRIPTOR  *Map;
  UINT8                         Count;

  GetMemoryMap (&Map, &Count);

  for (UINT8 Pass = 0; Pass < 2; Pass++) {
    for (UINT8 i = 0; i < Count; i++) {
      if (Map[i].HobOption != AddMem || Map[i].Address < 0x80000000ULL) {
        continue;
      }
      if (Map[i].Length == 0 || Map[i].Length > 0x800000) {
        continue;
      }
      // Cached regions only: uncached/device memory is slow to scan
      if ((Map[i].ArmAttributes != WRITE_BACK) && (Map[i].ArmAttributes != WRITE_THROUGH)) {
        continue;
      }

      EFI_PHYSICAL_ADDRESS  Addr = ScanRegionForHobFunction (Map[i].Address, Map[i].Length, ProtocolGuid, Pass == 0);
      if (Addr != 0) {
        return Addr;
      }
    }
  }

  return 0;
}

EFI_STATUS
EFIAPI
PlatformPeim (
  VOID
  )
{
  EFI_MEMORY_REGION_DESCRIPTOR  InfoBlkRegion = { 0 };
  BOOLEAN                       Prodmode      = FALSE;
  EFI_PHYSICAL_ADDRESS          SchedulerAddr = 0;
  EFI_PHYSICAL_ADDRESS          DtbExtAddr    = 0;
  volatile UINT32               *Fb;

  // Build FV HOB
  BuildFvHob (PcdGet64 (PcdFvBaseAddress), PcdGet32 (PcdFvSize));

  // Build Info Blk HOB (gEfiInfoBlkHobGuid): data is the Info Blk address
  LocateMemoryRegionByName ("Info Blk", &InfoBlkRegion);
  LocateMemoryRegionByName ("Info_Blk", &InfoBlkRegion);
  if (InfoBlkRegion.Address != 0) {
    BuildGuidDataHob (&gEfiInfoBlkHobGuid, &InfoBlkRegion.Address, sizeof (InfoBlkRegion.Address));
    DEBUG ((DEBUG_INFO, "PlatformPeim: InfoBlk HOB at 0x%lx\n", InfoBlkRegion.Address));
  } else {
    DEBUG ((DEBUG_ERROR, "PlatformPeim: Info Blk memory region not found\n"));
  }

  // Build Prodmode HOB (gEfiProdmodeHobGuid)
  BuildGuidDataHob (&gEfiProdmodeHobGuid, &Prodmode, sizeof (Prodmode));

  // Find the XBL scheduler / kernel protocol and DTB extension addresses.
  // The XBL HOB registration function lives in the reserved FD region; scan
  // the regions this platform has (names differ from piano's FD_Reserved).
  SchedulerAddr = FindXblHobAddress (&gEfiSchedulerInterfaceHobGuid);
  DtbExtAddr    = FindXblHobAddress (&gEfiDtbExtensionHobGuid);

  if (SchedulerAddr != 0) {
    BuildGuidDataHob (&gEfiSchedulerInterfaceHobGuid, &SchedulerAddr, sizeof (SchedulerAddr));
    DEBUG ((DEBUG_INFO, "PlatformPeim: SchedulerInterface HOB at 0x%lx\n", SchedulerAddr));
  } else {
    DEBUG ((DEBUG_ERROR, "PlatformPeim: XBL scheduler interface not found\n"));
  }

  if (DtbExtAddr != 0) {
    BuildGuidDataHob (&gEfiDtbExtensionHobGuid, &DtbExtAddr, sizeof (DtbExtAddr));
    DEBUG ((DEBUG_INFO, "PlatformPeim: DtbExtension HOB at 0x%lx\n", DtbExtAddr));
  }

  // Debug markers on row 1:
  //   x=2700 white = InfoBlk HOB built, red = Info Blk region not found
  //   x=3000 white = SchedulerInterface HOB built, red = not found
  Fb = (volatile UINT32 *)0xFC800000UL;
  for (UINTN y = 64; y < 64 + 192; y++) {
    for (UINTN x = 2700; x < 2700 + 192; x++) {
      Fb[y * 3840 + x] = (InfoBlkRegion.Address != 0) ? 0x00FFFFFF : 0x00FF0000;
    }
    for (UINTN x = 3000; x < 3000 + 192; x++) {
      Fb[y * 3840 + x] = (SchedulerAddr != 0) ? 0x00FFFFFF : 0x00FF0000;
    }
  }

  return EFI_SUCCESS;
}

##
#  Copyright (c) 2011 - 2022, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2020, Intel Corporation. All rights reserved.
#  Copyright (c) 2018, Bingxing Wang. All rights reserved.
#  Copyright (c) Microsoft Corporation.
#  Copyright (c) 2026, MUHAMMAD ALIF DANIEL BIN MOHD HAIRUL HEZZELIN.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = tb522fu
  PLATFORM_GUID                  = 6D3E1C62-5B7F-4E3A-9B0C-2A71F4C8D915
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/tb522fuPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = tb522fuPkg/tb522fu.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0

  #
  # Qualcomm drivers from the device uefi.img. FALSE builds a generic
  # EDK2 firmware on the inherited framebuffer, for bring-up.
  #
  DEFINE QCOM_DXE                = TRUE

  #
  # Include UniXNU boot manager, DarwinBoot loader and RAM disk driver
  # (UniXNUPkg / DarwinBootPkg under Platforms/Lenovo).
  #
  DEFINE UNIXNU                  = TRUE

  #
  # 0 = SM8750-AB
  # 1 = SM8750-3-AB
  # 2 = SM8750-AC
  #
  SOC_TYPE                       = 0

!include PakalaPkg/PakalaPkg.dsc.inc

[PcdsFixedAtBuild]
  #
  # DDR Memory
  #
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x80000000

  #
  # UEFI Stack
  #
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0xA760D000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000

  #
  # SMBIOS
  #
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"Lenovo"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Legion Y900 13"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"TB522FU"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"TB522FU"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemBoardModel|"TB522FU"

  #
  # Simple Frame Buffer
  #
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|3840
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|2560
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32

  #
  # Platform PEI
  #
  gQcomPkgTokenSpaceGuid.PcdPlatformType|"LA"

[LibraryClasses]
  #
  # Memory Libraries
  #
  MemoryMapLib|tb522fuPkg/Library/MemoryMapLib/MemoryMapLib.inf

  #
  # QCOM Libraries
  #
  ConfigurationMapLib|tb522fuPkg/Library/ConfigurationMapLib/ConfigurationMapLib.inf

  #
  # Platform Libraries
  #
  PlatformSecLib|tb522fuPkg/Library/PlatformSecLib/PlatformSecLib.inf
  # SiliciumPkg maps PlatformPeiLib to the Null one; the QCOM DXE drivers in
  # Binaries/tb522fu need the InfoBlk HOB, so build it here.
  PlatformPeiLib|tb522fuPkg/Library/PlatformPeiLib/PlatformPeiLib.inf

  #
  # Tb522fu Libraries
  #
  KeypadDeviceLib|tb522fuPkg/Library/KeypadDeviceLib/KeypadDeviceLib.inf
  DeviceBootManagerLib|tb522fuPkg/Library/DeviceBootManagerLib/DeviceBootManagerLib.inf

!ifdef UNIXNU
  UniXNULib|UniXNUPkg/Library/UniXNULib/UniXNULib.inf
!endif

#
# DEBUG builds keep their debug output in RAM (Tb522fu_Log) for
# "fastboot -s tb522fu-uefi oem debuglog" instead of drawing it over the
# screen. Runtime drivers stay silent: after ExitBootServices the log is not
# mapped for them.
#
!if $(TARGET) == DEBUG
[LibraryClasses]
  SerialPortLib|tb522fuPkg/Library/MemorySerialPortLib/MemorySerialPortLib.inf

!ifdef UNIXNU
[LibraryClasses]
  HobLib|MdePkg/Library/DxeHobLib/DxeHobLib.inf
  FdtLib|MdePkg/Library/BaseFdtLib/BaseFdtLib.inf
!endif

[LibraryClasses.common.SEC]
  SerialPortLib|tb522fuPkg/Library/MemorySerialPortLib/MemorySerialPortLibSec.inf

[LibraryClasses.common.DXE_RUNTIME_DRIVER]
  SerialPortLib|MdePkg/Library/BaseSerialPortLibNull/BaseSerialPortLibNull.inf

[PcdsFixedAtBuild]
  # Print errors, warnings, info and image loads; never stop on an ASSERT.
  gEfiMdePkgTokenSpaceGuid.PcdDebugPropertyMask|0x06
  gEfiMdePkgTokenSpaceGuid.PcdDebugClearMemoryValue|0x00
  gEfiMdePkgTokenSpaceGuid.PcdDebugPrintErrorLevel|0x80000046
!endif

[Components]
  #
  # ACPI Tables
  #
  #tb522fu/AcpiTables.inf

[Components]
  #
  # UniXNU: boot menu, boot option, XNU loader and the RAM payload
  # (https://unixnu.com/porting/uefi-firmware). The packages come from the
  # UniXNU build tree through PACKAGES_PATH.
  #
!ifdef UNIXNU
  UniXNUPkg/Application/UniXNU/UniXNU.inf
  UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  UniXNUPkg/Driver/UniXNURamDiskDxe/UniXNURamDiskDxe.inf
  DarwinBootPkg/Driver/DarwinBoot.inf
!endif

  #
  # Volume and power keys
  #
  SiliciumPkg/Drivers/KeypadDxe/KeypadDxe.inf
  SiliciumPkg/Drivers/KeypadDeviceDxe/KeypadDeviceDxe.inf

  #
  # Linear BGRA GOP on the panel framebuffer (3840x2560); DarwinBoot needs it.
  #
  SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf

  #
  # Android from Visor without a restart; copied to the ESP by make-esp.sh
  #
  tb522fuPkg/Application/AndroidBoot/AndroidBoot.inf

  #
  # UEFI Shell, opened when nothing else can boot
  #
  ShellPkg/Application/Shell/Shell.inf {
    <LibraryClasses>
      ShellLib|ShellPkg/Library/UefiShellLib/UefiShellLib.inf
      ShellCommandLib|ShellPkg/Library/UefiShellCommandLib/UefiShellCommandLib.inf
      HandleParsingLib|ShellPkg/Library/UefiHandleParsingLib/UefiHandleParsingLib.inf
      BcfgCommandLib|ShellPkg/Library/UefiShellBcfgCommandLib/UefiShellBcfgCommandLib.inf
      FileHandleLib|MdePkg/Library/UefiFileHandleLib/UefiFileHandleLib.inf
      SortLib|MdeModulePkg/Library/UefiSortLib/UefiSortLib.inf
      OrderedCollectionLib|MdePkg/Library/BaseOrderedCollectionRedBlackTreeLib/BaseOrderedCollectionRedBlackTreeLib.inf
      NULL|ShellPkg/Library/UefiShellLevel1CommandsLib/UefiShellLevel1CommandsLib.inf
      NULL|ShellPkg/Library/UefiShellLevel2CommandsLib/UefiShellLevel2CommandsLib.inf
      NULL|ShellPkg/Library/UefiShellLevel3CommandsLib/UefiShellLevel3CommandsLib.inf
      NULL|ShellPkg/Library/UefiShellDriver1CommandsLib/UefiShellDriver1CommandsLib.inf
      NULL|ShellPkg/Library/UefiShellDebug1CommandsLib/UefiShellDebug1CommandsLib.inf
    <PcdsFixedAtBuild>
      gEfiShellPkgTokenSpaceGuid.PcdShellLibAutoInitialize|FALSE
  }

[PcdsDynamicDefault]
  #
  # 0 = the largest text mode, so the console fills the screen instead of
  # an 80x25 box in the middle
  #
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutColumn|0
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutRow|0

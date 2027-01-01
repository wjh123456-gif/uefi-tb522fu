  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/EnvDxe/EnvDxe.inf
!endif

  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
!if $(QCOM_DXE) == TRUE
  # QcomWDogDxe arms the watchdog: when the dispatcher hangs it resets into
  # ABL CrashDump Mode, hiding the screen markers. Disabled for bring-up.
  #INF Binaries/tb522fu/QcomPkg/Drivers/QcomWDogDxe/QcomWDogDxe.inf
  # RamPartitionDxe (prebuilt DEBUG) hangs at APRIORI #12; disabled for now.
  #INF Binaries/tb522fu/QcomPkg/Drivers/RamPartitionDxe/RamPartitionDxe.inf
!endif
  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ShmBridgeDxeLA/ShmBridgeDxeLA.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ScmDxeCompat/ScmDxeCompat.inf
!endif
!if $(QCOM_DXE) == TRUE
  # TzDxeLA hangs once UFS is up.
  #INF Binaries/tb522fu/QcomPkg/Drivers/TzDxeLA/TzDxeLA.inf
!endif

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf
  INF EmbeddedPkg/EmbeddedMonotonicCounter/EmbeddedMonotonicCounter.inf
  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF EmbeddedPkg/MetronomeDxe/MetronomeDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf
  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/QupDxe/QupDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  # PmicDxe faults in SPMI on channel 690, which ABL no longer gives the apps EE.
  #INF Binaries/tb522fu/QcomPkg/Drivers/PmicDxe/PmicDxe.inf
!endif

  # tb522fu: build these three from source instead of the prebuilt dodge copies.
  # The dodge binaries are DEBUG builds (ASSERT/DEBUG strings) and the DiskIoDxe
  # one hangs the dispatcher at driver #11; they also share the same FFS GUID
  # and were overwriting the freshly built RELEASE FFS files.
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf
  INF FatPkg/EnhancedFatDxe/Fat.inf
  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UFSDxe/UFSDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/MailboxDxe/MailboxDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/QcomScmiDxe/QcomScmiDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ICBDxe/ICBDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
!endif
  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

!if $(QCOM_DXE) == TRUE
  #INF Binaries/tb522fu/QcomPkg/Drivers/RscDxe/RscDxe.inf  # not in PABL-FB FV
!endif

  INF EmbeddedPkg/SimpleTextInOutSerial/SimpleTextInOutSerial.inf
  INF MdeModulePkg/Universal/PrintDxe/PrintDxe.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
!if $(QCOM_DXE) == TRUE
  #INF Binaries/tb522fu/QcomPkg/Drivers/CPRDxe/CPRDxe.inf  # not in PABL-FB FV
!endif
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/SPIDxe/SPIDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  #INF Binaries/tb522fu/QcomPkg/Drivers/FeatureEnablerDxe/FeatureEnablerDxe.inf  # not in PABL-FB FV
!endif

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/DisplayEngine/DisplayEngine.inf
!endif
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/IPCCDxe/IPCCDxe.inf
!endif
  #INF Binaries/tb522fu/QcomPkg/Drivers/GlinkDxe/GlinkDxe.inf
#INF Binaries/dodge/QcomPkg/Drivers/OcdtDxe/OplusProject.inf  # not in tb522fu uefi.img
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/PmicGlinkDxe/PmicGlinkDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/QcomChargerDxeLA/QcomChargerDxeLA.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  # TsensDxe (prebuilt DEBUG) hangs at APRIORI #69 (H=55); disabled for bring-up.
  #INF Binaries/tb522fu/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/XhciPciEmulationDxe/XhciPciEmulationDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/XhciDxe/XhciDxe.inf
!endif

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UsbInitDxe/UsbInitDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/UCDxe/UCDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/RngDxe/RngDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  # PILDxe (prebuilt DEBUG) hangs at APRIORI #44 (H=28); disabled for bring-up.
  #INF Binaries/tb522fu/QcomPkg/Drivers/PILDxe/PILDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/PILProxyDxe/PILProxyDxe.inf
!endif
!if $(QCOM_DXE) == TRUE
  INF Binaries/tb522fu/QcomPkg/Drivers/SPSSDxe/SPSSDxe.inf
!endif

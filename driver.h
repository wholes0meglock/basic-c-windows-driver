#pragma once
#include <ntddk.h>
#include <wdm.h>

DRIVER_INITIALIZE DriverEntry;


NTSTATUS DrvUnsupported(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvCreate(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvClose(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvCleanup(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvDeviceControl(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

VOID DrvUnload(IN PDRIVER_OBJECT DriverObject);

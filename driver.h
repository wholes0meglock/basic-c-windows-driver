#pragma once
#include <ntddk.h>

DRIVER_INITIALIZE DriverEntry;
//DRIVER_INITIALIZE is a function alias of NTSTATUS in the format DriverEntry should be, as mentioned in the source file for the driver.

NTSTATUS DrvUnsupported(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvCreate(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvClose(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvCleanup(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

NTSTATUS DrvDeviceControl(IN PDEVICE_OBJECT DeviceObject, IN PIRP irpRequest);

VOID DrvUnload(IN PDRIVER_OBJECT DriverObject);

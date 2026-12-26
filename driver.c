#include "driver.h"

NTSTATUS
DriverEntry(
    PDRIVER_OBJECT DriverObject,
    PUNICODE_STRING RegistryPath
)
{
    NTSTATUS status = STATUS_SUCCESS;
    PDEVICE_OBJECT deviceObject = NULL;

    DbgPrint("Driver entry called.\n");

    UNICODE_STRING symbolicLinkName, deviceName;

    UINT64 index = 0;

    RtlInitUnicodeString(&deviceName, L"\\Device\\BasicDriver");
    RtlInitUnicodeString(&symbolicLinkName, L"\\DosDevices\\BasicDriver");

    status = IoCreateDevice(DriverObject,0,&deviceName, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN,FALSE, &deviceObject);

    if(status == STATUS_SUCCESS){
        for(;index < IRP_MJ_MAXIMUM_FUNCTION; index++){
            DriverObject->MajorFunction[index] = DrvUnsupported;
        }

        DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DrvDeviceControl;
        DriverObject->MajorFunction[IRP_MJ_CREATE] = DrvCreate;
        DriverObject->MajorFunction[IRP_MJ_CLEANUP] = DrvCleanup;
        DriverObject->MajorFunction[IRP_MJ_CLOSE] = DrvClose;

        DriverObject->DriverUnload = DrvUnload;

        DbgPrint("Allocating major functions :D....\n");

        IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
        DbgPrint("Symbolic link created.\n");

        DbgPrint("Hypervisor driver loaded.\n");
    }
    else{
        DbgPrint("There were issues in creating device during DriverEntry D:\n");
    }

    return status;
}

NTSTATUS DrvUnsupported(
    PDEVICE_OBJECT deviceObject, 
    PIRP irpRequest
){
    UNREFERENCED_PARAMETER(deviceObject);

    DbgPrint("Unsupported function twin D:");

    irpRequest->IoStatus.Status = STATUS_SUCCESS;
    irpRequest->IoStatus.Information = 0;

    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);

    return STATUS_SUCCESS;
}

NTSTATUS DrvCreate(
    PDEVICE_OBJECT deviceObject, 
    PIRP irpRequest)
{
    //called via IRP_MJ_CREATE when a FILE_OBJECT is created by the I/O manager for a particular DRIVER_OBJECT
    //allocate resources for the request here..

    UNREFERENCED_PARAMETER(deviceObject);

    irpRequest->IoStatus.Status = STATUS_SUCCESS;
    irpRequest->IoStatus.Information = 0;
    
    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);

    DbgPrint("A FILE_OBJECT was successfully created, and a handle returned :D");

    return STATUS_SUCCESS;
}

NTSTATUS DrvDeviceControl(
    PDEVICE_OBJECT deviceObject, 
    PIRP irpRequest)
{
    //all different variety of IOCTL codes to be addressed here
    //called via IRP_MJ_DEVICE_CONTROL, which is called by the I/O manager whenever a user application calls a DeviceIoControl
    
    PIO_STACK_LOCATION pioStackLocation = IoGetCurrentIrpStackLocation(irpRequest);
    switch(pioStackLocation->Parameters.DeviceIoControl.IoControlCode){
        //TODO: add codes to be used for IOCTL by both the application and the driver
    }


    irpRequest->IoStatus.Status = STATUS_SUCCESS;
    irpRequest->IoStatus.Information = 0;
    
    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);

    return STATUS_SUCCESS;
}

NTSTATUS DrvCleanup(
    PDEVICE_OBJECT deviceObject, 
    PIRP irpRequest)
{
    //is called via IRP_MJ_CLEANUP when the last handle associated with a particular FILE_OBJECT is closed
    //free resources associated with the FILE_OBJECT (managed by the I/O manager, when a handle is created)
    //free outstanding requests associated with the FILE_OBJECT (since, requests are asynchronous)

    UNREFERENCED_PARAMETER(deviceObject);

    irpRequest->IoStatus.Status = STATUS_SUCCESS;
    irpRequest->IoStatus.Information = 0;
    
    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

NTSTATUS DrvClose(
    PDEVICE_OBJECT deviceObject, 
    PIRP irpRequest)
{
    //is called via IRP_MJ_CLOSE when the I/O manager  is totally done with a particular FILE_OBJECT
    //release resources associated with the previously open handle here
    
    UNREFERENCED_PARAMETER(deviceObject);

    irpRequest->IoStatus.Status = STATUS_SUCCESS;
    irpRequest->IoStatus.Information = 0;
    
    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

VOID DrvUnload(
    PDRIVER_OBJECT DriverObject
)
{
    //called when the entire driver is being unloaded (very obvious from the name :D)
    //delete device objects here, delete symbolic links, free resources, etc..
    
    UNICODE_STRING symbolicLinkName;

    RtlInitUnicodeString(&symbolicLinkName, L"\\DosDevices\\BasicDriver");
    IoDeleteSymbolicLink(&symbolicLinkName);

    IoDeleteDevice(DriverObject->DeviceObject);

    DbgPrint("Symbolic link and devices deleted");
    DbgPrint("Exiting successfully.");
}

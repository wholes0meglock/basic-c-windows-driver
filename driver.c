#include "driver.h"
#include "IOCTL.h"
#include <intrin.h>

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

        DbgPrint("Allocated major functions :D....\n");

        NTSTATUS symbolicLinkStatus = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);

        if(!NT_SUCCESS(symbolicLinkStatus)){
            DbgPrint("Symbolic link creation failed. D:");
            IoDeleteDevice(deviceObject);
            return symbolicLinkStatus;
        }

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

    return STATUS_INVALID_DEVICE_REQUEST;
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
    
    NTSTATUS status = STATUS_SUCCESS;
    ULONG_PTR information = 0;

    PIO_STACK_LOCATION irpStackLocation = IoGetCurrentIrpStackLocation(irpRequest);

    int cpuInfo[4];
    switch(irpStackLocation->Parameters.DeviceIoControl.IoControlCode){
        case IOCTL_CPU_GET_BRAND:
            if(irpStackLocation->Parameters.DeviceIoControl.OutputBufferLength < CPU_BRAND_SIZE){
                //checking if the user-side's output buffer is smaller than the data to be sent
                status = STATUS_BUFFER_TOO_SMALL;
                DbgPrint("Output buffer too small for CPU_BRAND_SIZE. D:");
                break;
            }
            if(irpRequest->AssociatedIrp.SystemBuffer == NULL){
                //and checking if the kernel-defined buffer is empty (and since, we're defining the methods as buffered)
                status = STATUS_INVALID_PARAMETER;
                DbgPrint("Kernel-defined buffer is NULL D:");
                break;
            }

            char brandName[49] = {0};

            __cpuid(cpuInfo, 0x80000000);
            if ((ULONG)cpuInfo[0] < 0x80000004){
                status = STATUS_NOT_SUPPORTED;
                break;
            } 
            //checking support for extended CPUID above using leaf 0x80000000

            for(int i = 0; i < 3; i++){
                __cpuid(cpuInfo, 0x80000002 + i); 
                //the (0x80000002 + i) is the the the CPUID leaf, explained as a query ID to be passed onto the EAX register
                memcpy(brandName + (i*16), cpuInfo, 16);
            }

            RtlCopyMemory(irpRequest->AssociatedIrp.SystemBuffer, brandName, CPU_BRAND_SIZE);
            information = CPU_BRAND_SIZE;
            break;

        case IOCTL_CPU_GET_SIGNATURE:
             if(irpStackLocation->Parameters.DeviceIoControl.OutputBufferLength < CPU_SIGNATURE_SIZE){
                //checking if the user-side's output buffer is smaller than the data to be sent
                status = STATUS_BUFFER_TOO_SMALL;
                DbgPrint("Output buffer too small for CPU_SIGNATURE_SIZE. D:");
                break;
            }
            if(irpRequest->AssociatedIrp.SystemBuffer == NULL){
                //and checking if the kernel-defined buffer is empty (and since, we're defining the methods as buffered)
                status = STATUS_INVALID_PARAMETER;
                DbgPrint("Kernel-defined buffer is NULL D:");
                break;
            }

            __cpuid(cpuInfo, 1); 
            ULONG signature = (ULONG)cpuInfo[0];

            RtlCopyMemory(irpRequest->AssociatedIrp.SystemBuffer, &signature, CPU_SIGNATURE_SIZE);
            
            information = CPU_SIGNATURE_SIZE;
            break;
        
        case IOCTL_CPU_GET_VENDOR: 
         if(irpStackLocation->Parameters.DeviceIoControl.OutputBufferLength < CPU_VENDOR_SIZE){
                //checking if the user-side's output buffer is smaller than the data to be sent
                status = STATUS_BUFFER_TOO_SMALL;
                DbgPrint("Output buffer too small for CPU_VENDOR_SIZE. D:");
                break;
            }
            if(irpRequest->AssociatedIrp.SystemBuffer == NULL){
                //and checking if the kernel-defined buffer is empty (and since, we're defining the methods as buffered)
                status = STATUS_INVALID_PARAMETER;
                DbgPrint("Kernel-defined buffer is NULL D:");
                break;
            }

            char vendor[13] = {0};
            __cpuid(cpuInfo, 0);

            memcpy(vendor, &cpuInfo[1], 4); //EBX
            memcpy(vendor + 4, &cpuInfo[3], 4); //EDX
            memcpy(vendor + 8, &cpuInfo[2], 4); //ECX
            
            RtlCopyMemory(irpRequest->AssociatedIrp.SystemBuffer, vendor, CPU_VENDOR_SIZE);
            information = CPU_VENDOR_SIZE;
            break;
        
        case IOCTL_CPU_GET_FEATURES:
         if(irpStackLocation->Parameters.DeviceIoControl.OutputBufferLength < CPU_FEATURES_SIZE){
                //checking if the user-side's output buffer is smaller than the data to be sent
                status = STATUS_BUFFER_TOO_SMALL;
                DbgPrint("Output buffer too small for CPU_VENDOR_SIZE. D:");
                break;
            }
            if(irpRequest->AssociatedIrp.SystemBuffer == NULL){
                //and checking if the kernel-defined buffer is empty (and since, we're defining the methods as buffered)
                status = STATUS_INVALID_PARAMETER;
                DbgPrint("Kernel-defined buffer is NULL D:");
                break;
            }

            __cpuid(cpuInfo, 1);
            CPU_FEATURES features = {0};
            //SSE3 using ECX at bit 0
            //VMX using ECX at bit 5
            //AES-NI using ECX at bit 25

            features.SSE3 = (cpuInfo[2] & (1 << 0)) != 0; 
            //read LSB
            
            features.VMX = (cpuInfo[2] & (1 << 5)) != 0;
            //read 5th bit left of LSB (6th bit from the "right" :D)

            features.AES_NI = (cpuInfo[2] & (1 << 25)) != 0;
            //read 25th bit left of LSB
            
            RtlCopyMemory(irpRequest->AssociatedIrp.SystemBuffer, &features, CPU_FEATURES_SIZE);

            information = CPU_FEATURES_SIZE;
            break;

        default:
            status = STATUS_INVALID_DEVICE_REQUEST;
            break;

    }

    irpRequest->IoStatus.Status = status;
    irpRequest->IoStatus.Information = information;

    IoCompleteRequest(irpRequest, IO_NO_INCREMENT);

    return status;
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

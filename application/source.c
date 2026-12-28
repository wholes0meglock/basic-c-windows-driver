#include "../IOCTL.h"
#include <stdio.h>

int main(int argc, char** argv){
	if(argc > 0 || sizeof(argv) >= sizeof(char)){
		fprintf(stderr, "Error: Invalid number of arguments. exiting D:");
		return -1;
	}

	printf("Entering application :D\n");

	//CreateFileW resolves the device name using the symbolic link, and requests a file object be created for it (by the I/O manager), and requests a handle to be provided to the application, to access the device(ultimately handled by the driver, remember :D), before this a IRP_MJ_CREATE is also sent to the driver's dispatch routine
	HANDLE handle_device = CreateFileW(L"\\\\.\\BasicDriver", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	//first parameter being the symbolic link name we defined in the driver's code, except the DosDevices
	//we want our application to be read only, just request information from the driver, thus GENERIC_READ
	//dwShareMode set to 0, so other processes cannot access the device, while our process is accessing it.
	//lpSecurityAttributes set to NULL(no special security attributes mentioned here)
	//dwCreationDisposition set to OPEN_EXISTING (basically, open access to an already existing device, which we do in DriverEntry)
	//dwFlagsAndAttributes set to FILE_ATTRIBUTE_NORMAL(no special file attributes are needed, to open the file object)
	//hTemplateFile set to NULL(already existing file handle whose config template could be used to create a new handle, NULL here)
	
	if(handle_device == INVALID_HANDLE_VALUE){
		fprintf(stderr,"Error: Couldn't open handle to device. Exiting D:");
		return -1;
	}

	int choice = 0;


	while(TRUE){
		printf("Information available for retrieval: \n");
		printf("1. Brand information\n");
		printf("2. Vendor information\n");
		printf("3. Processor signature\n");
		printf("4. Optional features availability\n");
		printf("5. Exit \n");

		printf("Enter serial number for retrieval: ");
		scanf_s("%d", &choice);

		
		if(choice > 5 || choice < 1){
			fprintf(stderr, "Invalid choice. Choose again");
			continue;
		}

		BOOL status;
                DWORD bytes_returned;
		if(choice == 1){
			char brand[49] = {0}; //since the brand name is 48 chars + \0 (49 bytes in total)
		        bytes_returned = 0;
			status = DeviceIoControl(handle_device,IOCTL_CPU_GET_BRAND, NULL,0, brand, sizeof(brand), &bytes_returned, NULL);
			//InputBuffer is NULL since we are not passing any input(smth like a parameter for say..) to the driver
			//thus, size of InputBuffer set to 0
			//bytes_returned initially set to 0, will be modified by I/O manager when data actually returns
			if(status == FALSE){
				fprintf(stderr, "Error: failed sending IRP_MJ_DEVICE_CONTROL, cannot retrieve brand D:\n");
				continue;
			}
			if(bytes_returned != sizeof(brand)){
				fprintf(stderr, "Unexpected output size D:\n");
                                continue;
			}
			printf("Information retrieved: %s \n", brand);
		}

		if(choice == 2){
			char vendor[13] = {0};
		        bytes_returned = 0;
			status = DeviceIoControl(handle_device,IOCTL_CPU_GET_VENDOR, NULL,0, vendor, sizeof(vendor), &bytes_returned, NULL);
                        if(status == FALSE){
				fprintf(stderr, "Error: failed sending IRP_MJ_DEVICE_CONTROL, cannot retrieve vendor D:\n");
				continue;
			}
			if(bytes_returned != sizeof(vendor)){
				fprintf(stderr, "Unexpected output size D:\n");
                                continue;
			}
			printf("Information retrieved: %s \n", vendor);
		}

		if(choice == 3){
			ULONG signature = (ULONG)0;
		        bytes_returned = 0;
			status = DeviceIoControl(handle_device,IOCTL_CPU_GET_SIGNATURE, NULL,0, &signature, sizeof(signature), &bytes_returned, NULL);
                        if(status == FALSE){
				fprintf(stderr, "Error: failed sending IRP_MJ_DEVICE_CONTROL, cannot retrieve signature D:\n");
				continue;
			}
			if(bytes_returned != sizeof(signature)){
				fprintf(stderr, "Unexpected output size D:\n");
                                continue;
			}
			printf("Information retrieved: %lu \n", signature);
		}

		if(choice == 4){
			CPU_FEATURES features = {0};
		        bytes_returned = 0;
			status = DeviceIoControl(handle_device,IOCTL_CPU_GET_FEATURES, NULL,0, &features, sizeof(features), &bytes_returned, NULL);
                        if(status == FALSE){
				fprintf(stderr, "Error: failed sending IRP_MJ_DEVICE_CONTROL, cannot retrieve signature D:\n");
				continue;
			}
			if(bytes_returned != sizeof(features)){
				fprintf(stderr, "Unexpected output size\n");
                                continue;
			}
			printf("Information retrieved: \n");
			printf("SSE3 support: %d \n", features.SSE3);
			printf("VMX support: %d \n", features.VMX);
			printf("AES-NI support: %d \n", features.AES_NI);
		}

		if(choice == 5){
			printf("Exiting... \n");
			break;
		}
	}

	//close handle
	CloseHandle(handle_device);
	printf("Handle closed.");
	return 0;
}

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define PIXELS_AMOUNT 239600
#define PIXELS_LENGHT 599
#define PIXELS_WIDTH 400
#define KERNEL_SIZE 9
#define KERNEL_LENGHT 3 

#define FILTERS_AMOUNT 3
#define NONE_FILTER_MODE 0
#define MEAN_FILTER_MODE 1
#define MEDIAN_FILTER_MODE 2

struct Kernel{
    unsigned char kernelPixels[KERNEL_SIZE];
    int valid[KERNEL_SIZE];

    unsigned char *validKernelPixels;
    int validAmount;

};

struct GenerateImage{
    char *dir;
    int filterMode;

};


// Frees allocated memory for unsigned char vars
void FreeVar(unsigned char *var){
    if (var != NULL){
        free(var);
        var = NULL;

    }

}


// Frees allocated memory for kernel var
void FreeKernel(struct Kernel *kernel){
    if (kernel != NULL){
        free(kernel);
        kernel = NULL;

    }

}


// Frees allocated memory for string var
void FreeString(char *string){
    if (string != NULL){
        free(string);
        string = NULL;

    }

}


// Generates the pixels of a given image directory
unsigned char *GenerateImagePixels(const char* originalDir){
    unsigned char byte;
    int pxs = 0;
    
    // Opens the image file
    FILE *file = fopen(originalDir, "rb");

    if (file == NULL){
        printf("Didnt find the file!\n");

        return NULL;
        
    }

    // Memory allocation for image pixels
    unsigned char *originalPixels = malloc(PIXELS_AMOUNT * sizeof(unsigned char));

    if (originalPixels == NULL){
        printf("!Out Of Memory!\n");

        fclose(file);

        return NULL;

    }

    // Writes the image pixels bytes
    while (fread(&byte, sizeof(unsigned char), 1, file) == 1){
        originalPixels[pxs] = byte;

        pxs++;
    }

    fclose(file);

    printf("Finished generating original pixels!\n");

    return originalPixels;

}


// Return 1 if the Kernel Pixel is normal, returns 0 if it doesnt
int CheckKernelPixel(int px, int offset, int index){
    // Checks if the pixel is within the pixels range
    if ((px + offset + (index % KERNEL_LENGHT)) < 0 || (px + offset + (index % KERNEL_LENGHT)) >= PIXELS_AMOUNT){
        return 0;

    }
    // Checks if line of midle kernel colum pxs is the same as the line of the kernel pixel
    else if((px + offset + 1) / PIXELS_LENGHT != (px + offset + (index % KERNEL_LENGHT)) / PIXELS_LENGHT){
        return 0;

    }

    return 1;

}


// Gets the kernel for a specific pixel
struct Kernel *GetKernel(int px, unsigned char *originalPixels){
    // Kernel form
    // {px-600, px-599, px-598, px-1, px, px+1, px+598, px+599, px+600}
    //
    // px-600   , px-599    , px-598
    // px-1     , px        , px+1
    // px+598   , px+599    , px+600

    if (originalPixels == NULL){
        printf("Error getting the pixels!\n");

        return NULL;

    }

    int count = 0;

    // Memory allocation for kernel
    struct Kernel *kernel = malloc(sizeof(struct Kernel));

    if (kernel == NULL){
        printf("!Out Of Memory!\n");

        FreeVar(originalPixels);

        return NULL;

    }

    kernel->validAmount = 0;

    // Verify if kernel pixel is valid
    for (int i = 0; i < KERNEL_SIZE; i++){
        int offsetPixel = 0;

        // Verify first line
        if (i / KERNEL_LENGHT == 0){
            offsetPixel = px - PIXELS_LENGHT - 1 + i;
            kernel->valid[i] = CheckKernelPixel(px, -PIXELS_LENGHT -1, i);

        }
        // Verify second line
        else if (i / KERNEL_LENGHT == 1){
            offsetPixel = px - 1 + (i % KERNEL_LENGHT);
            kernel->valid[i] = CheckKernelPixel(px, -1, i);

        }
        // Verify third line
        else if (i / KERNEL_LENGHT == 2){
            offsetPixel = px + PIXELS_LENGHT - 1 + (i % KERNEL_LENGHT);
            kernel->valid[i] = CheckKernelPixel(px, PIXELS_LENGHT -1, i);

        } 

        // Sets the value for the kernel pixel
        if (kernel->valid[i]){
            kernel->kernelPixels[i] = originalPixels[offsetPixel];
            kernel->validAmount++;

        }
        else{
            kernel->kernelPixels[i] = 0; 

        }

    }

    // Memory allocation for valid kernel pixels
    kernel->validKernelPixels = malloc(kernel->validAmount * sizeof(unsigned char));

    if (kernel->validKernelPixels == NULL){
        printf("Out Of Memory!\n");

        FreeKernel(kernel);
        FreeVar(originalPixels);

        return NULL;

    }

    // Stores all the valid kernel pixels
    for (int i = 0; i < KERNEL_SIZE; i++){
        if (kernel->valid[i]){
            kernel->validKernelPixels[count] = kernel->kernelPixels[i];

            count++; 

        }

    }

    return kernel;

}


// Calculates the mean pixel based on the kernel given
int GetMeanPixel(struct Kernel *kernel){
    if (kernel == NULL){
        printf("Error getting kernel!\n");

        return -1;

    }

    if (kernel->validKernelPixels == NULL){
        printf("Error getting valid kernel pixels!\n");

        FreeKernel(kernel);

        return -1;

    }

    int sum = 0, average = 0;

    // Sums all the valid kernel pixels
    for (int i = 0; i < kernel->validAmount; i++){
        sum += kernel->validKernelPixels[i];

    }

    average = (kernel->validAmount != 0) ? sum / kernel->validAmount : 0;

    FreeVar(kernel->validKernelPixels);
    FreeKernel(kernel);

    return average;

}


// Generates the Mean Filter with given pixels
unsigned char *GenerateMeanFilter(unsigned char *originalPixels){
    if (originalPixels == NULL){
        printf("Error getting the pixels!\n");

        return NULL;

    }

    // Memory allocation for image mean pixels
    unsigned char *imageMeanPixels = malloc(PIXELS_AMOUNT * sizeof(unsigned char));

    if (imageMeanPixels == NULL){
        printf("!Out Of Memory!\n");

        FreeVar(originalPixels);

        return NULL;

    }

    // Calculate the pixels with the mean filter
    for (int i = 0; i < PIXELS_AMOUNT; i++){
        int sum = 0;
        // Gets kernel
        struct Kernel *kernel = GetKernel(i, originalPixels);

        if (kernel == NULL){
            printf("Error generating kernel!\n");

            FreeVar(imageMeanPixels);
            FreeVar(originalPixels);

            return NULL;

        }

        imageMeanPixels[i] = GetMeanPixel(kernel);

    }
    
    return imageMeanPixels;

}


// Gets the max value in an array
unsigned char GetMax(unsigned char *array, int index){
    unsigned char prevMax;

    if (index == 0){
        return array[index];

    }

    prevMax = GetMax(array, index - 1);

    return (prevMax > array[index]) ? prevMax : array[index];

}


// Sorts the kernel in descent order
unsigned char *SortKernel(struct Kernel *kernel){
    if (kernel == NULL){
        printf("Error getting the kernel!\n");

        return NULL;

    }

    // Memory allocation for sorted pixels
    unsigned char *sortedPixels = malloc(kernel->validAmount * sizeof(unsigned char));

    if (sortedPixels == NULL){
        printf("Out Of Memory!\n");

        FreeVar(kernel->validKernelPixels);
        FreeKernel(kernel);

        return NULL;

    }

    // Sorts the kernel
    for (int j = 0; j < kernel->validAmount; j++){
        // Puts the max value to sorted pixels array
        sortedPixels[j] = GetMax(kernel->validKernelPixels, kernel->validAmount -1);

        // Minimizes the value of the max value, to get the next max value
        for (int k = 0; k < kernel->validAmount; k++){
            if (sortedPixels[j] == kernel->validKernelPixels[k]){
                kernel->validKernelPixels[k] = 0;
                    
                break;

            }

        }

    }

    return sortedPixels;

}


// Calculates the median pixel based on the sorted kernel
int GetMedianPixel(struct Kernel *kernel, unsigned char *sortedKernel){
    if (kernel == NULL){
        printf("Error getting kernel!\n");

        FreeVar(sortedKernel);

        return -1;

    }

    if (kernel->validKernelPixels == NULL){
        printf("Error getting valid kernel pixels!\n");

        FreeVar(sortedKernel);
        FreeKernel(kernel);

        return -1;

    }

    if (sortedKernel == NULL){
        printf("Error getting sorted kernel!\n");

        FreeVar(kernel->validKernelPixels);
        FreeKernel(kernel);

        return -1;

    }

    int midIndex = kernel->validAmount / 2;
    unsigned char medianPixel = (kernel->validAmount % 2 == 1) ? sortedKernel[midIndex] : (sortedKernel[midIndex] + sortedKernel[midIndex - 1]) / 2;

    FreeVar(sortedKernel);
    FreeVar(kernel->validKernelPixels);
    FreeKernel(kernel);

    return medianPixel;

}   


// Generates the Median Filter with given pixels
unsigned char *GenerateMedianFilter(unsigned char *originalPixels){
    if (originalPixels == NULL){
        printf("Error getting pixles!\n");

        return NULL;

    }

    // Memory allocation for image median pixels
    unsigned char *imageMedianPixels = malloc(PIXELS_AMOUNT * sizeof(unsigned char));

    if (imageMedianPixels == NULL){
        printf("!Out Of Memory!\n");

        FreeVar(originalPixels);

        return NULL;

    }

    for (int i = 0; i < PIXELS_AMOUNT; i++){
        struct Kernel *kernel = GetKernel(i, originalPixels);

        if (kernel == NULL){
            printf("Error generating kernel!\n");

            FreeVar(imageMedianPixels);
            FreeVar(originalPixels);

            return NULL;

        }
        
        unsigned char *sortedPixels = SortKernel(kernel);

        if (sortedPixels == NULL){
            printf("Error sorting kernel!\n");

            FreeVar(kernel->validKernelPixels);
            FreeKernel(kernel);
            FreeVar(imageMedianPixels);
            FreeVar(originalPixels);

            return NULL;

        }

        imageMedianPixels[i] = GetMedianPixel(kernel, sortedPixels);

    }

    return imageMedianPixels;

}


// Generates the image filtered pixels
unsigned char *GenerateFilteredPixels(const char *originalDir, int filterMode){
    unsigned char *originalPixels = GenerateImagePixels(originalDir);

    if (originalPixels == NULL){
        printf("Error getting origina pixels!\n");

        return NULL;

    }

    unsigned char *imagePixels;

    // Filter mode = None
    if (filterMode == 0){
        imagePixels = originalPixels;

    }
    else{
        // Filter mode = Mean
        if (filterMode == 1){
            imagePixels = GenerateMeanFilter(originalPixels);

        }
        // Filter mode = Median
        else if (filterMode == 2){
            imagePixels = GenerateMedianFilter(originalPixels);

        }
        else{
            printf("Choose an available filter mode!\n");

            FreeVar(originalPixels);

            return NULL;

        }

        if (imagePixels == NULL){
            printf("Error Generating filtered pixels!\n");

            FreeVar(originalPixels);

            return NULL;

        }

        FreeVar(originalPixels);

    }

    return imagePixels;

}


// Creates an image with the filtered pixels
void CreateImageFiltered(const char *originalDir, struct GenerateImage filteredImage){
    unsigned char *filteredPixels = GenerateFilteredPixels(originalDir, filteredImage.filterMode);

    if (filteredPixels == NULL){
        printf("Error generating filtered pixels!\n");

        FreeVar(filteredImage.dir);

        return;

    }

    FILE *file = fopen(filteredImage.dir, "wb");

    if (file == NULL){
        printf("Didnt find any file!\n");

        FreeVar(filteredPixels);
        FreeString(filteredImage.dir);

        return;

    }

    // Writes the given pixels in a new file
    for (int i = 0; i < PIXELS_AMOUNT; i++){
        fwrite(&filteredPixels[i], sizeof(unsigned char), 1, file);

    }

    printf("Image Succesfully Generated!\n");

    FreeVar(filteredPixels);
    FreeVar(filteredImage.dir);

    fclose(file);

}


int main(void){
    struct GenerateImage image;
    int opt;
    char filters[FILTERS_AMOUNT][32];

    strcpy(filters[0], "None");
    strcpy(filters[1], "Mean");
    strcpy(filters[2], "Median");

    printf("Choose a Filter Mode:\n");

    for (int i = 0; i < FILTERS_AMOUNT; i++){
        printf("\t%d - %s\n", i, filters[i]);

    }

    scanf(" %d", &opt);

    image.dir = malloc(64 * sizeof(char));

    if (image.dir == NULL){
        printf("Out Of Memory!\n");

        return 1;

    }

    if (opt == 0){
        strcpy(image.dir, "./Generated/GeneratedCat_Copy.gray");
        image.filterMode = NONE_FILTER_MODE;

    }
    else if (opt == 1){
        strcpy(image.dir, "./Generated/GeneratedCat_MeanFilter.gray");
        image.filterMode = MEAN_FILTER_MODE;

    }
    else if (opt == 2){
        strcpy(image.dir, "./Generated/GeneratedCat_MedianFilter.gray");
        image.filterMode = MEDIAN_FILTER_MODE;

    }
    else{
        printf("Filter Mode Unavaillable!");

        FreeString(image.dir);

        return 1;

    }

    CreateImageFiltered("./GivenFiles/cat_noisy.gray", image);

    return 0;
}
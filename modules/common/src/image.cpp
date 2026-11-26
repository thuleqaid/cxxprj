#include "common/image.h"
#include "common/utils.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

bool LoadImage_Stb(const std::string& utf8_path, unsigned char** image_data, int& out_width, int& out_height)
{
    std::vector<uint8_t> buffer;
    if (!readRawFile(utf8_path, buffer)) {
        return false;
    }
    int channels = 0;
    *image_data = stbi_load_from_memory(&buffer[0], buffer.size(), &out_width, &out_height, &channels, 4);
    if (*image_data == nullptr)
        return false;
    return true;
}
void ReleaseImage_Stb(unsigned char** image_data)
{
    stbi_image_free(*image_data);
    *image_data = nullptr;
}

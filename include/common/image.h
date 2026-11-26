#ifndef __COMMON_IMAGE_H__
#define __COMMON_IMAGE_H__
#include <string>

bool LoadImage_Stb(const std::string& utf8_path, unsigned char** image_data, int& out_width, int& out_height);
void ReleaseImage_Stb(unsigned char** image_data);

#endif /*  __COMMON_IMAGE_H__ */
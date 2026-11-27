// SPDX-License-Identifier: Apache-2.0
#include "Image2AVI.h"
#include <vtkNew.h>
#include <vtkJPEGWriter.h>
#include <stdexcept>

int main(int argc, char** argv)
{
    if (argc != 2) return 2;
    const std::string directory = argv[1];
    vtkNew<vtkImageData> image;
    image->SetDimensions(32, 32, 1);
    image->AllocateScalars(VTK_UNSIGNED_CHAR, 3);
    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 32; ++x) {
            auto* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, 0));
            pixel[0] = static_cast<unsigned char>(x * 8);
            pixel[1] = static_cast<unsigned char>(y * 8);
            pixel[2] = 64;
        }
    }
    const std::string png = directory + "/video-frame.png";
    const std::string jpeg = directory + "/video-frame.jpg";
    vtkNew<vtkPNGWriter> png_writer;
    png_writer->SetFileName(png.c_str());
    png_writer->SetInputData(image);
    png_writer->Write();
    vtkNew<vtkJPEGWriter> jpeg_writer;
    jpeg_writer->SetFileName(jpeg.c_str());
    jpeg_writer->SetInputData(image);
    jpeg_writer->Write();
    image2avi encoder;
    for (const auto& input : {std::make_pair(png, "png"), std::make_pair(jpeg, "jpg")}) {
        const std::string movie = directory + "/video-" + input.second + ".ogv";
        encoder.img2avi1({input.first, input.first, input.first}, movie, input.second, 10, 2);
        std::ifstream stream(movie, std::ios::binary);
        char signature[4] = {};
        stream.read(signature, 4);
        if (std::string(signature, 4) != "OggS")
            throw std::runtime_error("Movie export did not produce an Ogg stream");
        stream.seekg(0, std::ios::end);
        if (stream.tellg() < 100)
            throw std::runtime_error("Movie export produced an empty stream");
    }
    try {
        encoder.img2avi1({}, directory + "/empty.ogv", "png", 10, 2);
    } catch (const std::runtime_error&) {
        return 0;
    }
    throw std::runtime_error("Empty movie input was accepted");
}

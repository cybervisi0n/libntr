#include "simulator/sim_g3_NullTexture.hpp"

namespace SIM::G3 {

NullTexture::NullTexture() {
}

NullTexture::~NullTexture() {
}

void NullTexture::SetData(u32 width, u32 height, u8 * data) {
}

unsigned int NullTexture::GetWidth() const {
    return 0;
}

unsigned int NullTexture::GetHeight() const {
    return 0;
}

unsigned int NullTexture::GetId() const {
    return 0;
}

void NullTexture::Activate() const {
}

}
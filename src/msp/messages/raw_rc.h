#ifndef RAW_RC_H
#define RAW_RC_H

#include "base.h"

#ifndef MSP_RC_CHANNEL_COUNT
#define MSP_RC_CHANNEL_COUNT 16
#endif

namespace MSP {

namespace Messages {

class SET_RAW_RC_Request : public MSPBaseV2 {
  public:
    SET_RAW_RC_Request() : MSPBaseV2(0xC8) {}

#pragma pack(push, 1)
    struct Data {
        uint16_t channels[18] = {1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000};
    } data;
#pragma pack(pop)

    const char *payload() const override {
        return reinterpret_cast<const char *>(&data);
    };

    bool setChannelCount(size_t count) {
        if(count<4||count>18)return false;
        channelCount_=count;return true;
    }
    size_t payloadSize() const override { return channelCount_*sizeof(uint16_t); }
  private:
    size_t channelCount_=MSP_RC_CHANNEL_COUNT;
};

class SET_RAW_RC_Response : public MSPBaseV2 {
  public:
    SET_RAW_RC_Response() : MSPBaseV2(0xC8) {}

#pragma pack(push, 1)
    struct Data {
    } data;
#pragma pack(pop)

    const char *payload() const override {
        return reinterpret_cast<const char *>(&data);
    };
    size_t payloadSize() const override { return sizeof(Data); }
};

} // namespace Messages
} // namespace MSP

#endif // RAW_RC_H
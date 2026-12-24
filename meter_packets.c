
#include <stdio.h>
#include <stdint.h>

typedef struct {
    float kwh, peak;
} Energy;

typedef struct {
    float volts, amps, pf;
} Quality;

typedef struct {
    uint32_t code, seconds;
} Tamper;

enum {
    PKT_ENERGY = 1,
    PKT_QUALITY,
    PKT_TAMPER
};

typedef struct {
    uint32_t meter_id, timestamp;
    uint8_t type;
    Energy energy;
    Quality quality;
    Tamper tamper;
} PacketStruct;

typedef struct {
    uint32_t meter_id, timestamp;
    uint8_t type;
    union {
        Energy energy;
        Quality quality;
        Tamper tamper;
    } data;
} PacketUnion;

void print_packet(PacketUnion p) {
    printf("Meter %u | ", p.meter_id);

    switch (p.type) {
        case PKT_ENERGY:
            printf("ENERGY %.1f kWh, peak %.1f kW\n",
                   p.data.energy.kwh, p.data.energy.peak);
            break;

        case PKT_QUALITY:
            printf("QUALITY %.1f V, %.1f A, PF %.2f\n",
                   p.data.quality.volts,
                   p.data.quality.amps,
                   p.data.quality.pf);
            break;

        case PKT_TAMPER:
            printf("TAMPER code %u, %u s\n",
                   p.data.tamper.code,
                   p.data.tamper.seconds);
            break;
    }
}

int main() {
    PacketUnion p1 = {
        .meter_id = 1001,
        .type = PKT_ENERGY,
        .data.energy = {12.5f, 3.2f}
    };

    PacketUnion p2 = {
        .meter_id = 1002,
        .type = PKT_QUALITY,
        .data.quality = {230.4f, 5.1f, 0.96f}
    };

    PacketUnion p3 = {
        .meter_id = 1003,
        .type = PKT_TAMPER,
        .data.tamper = {7, 45}
    };

    print_packet(p1);
    print_packet(p2);
    print_packet(p3);

    printf("\nStruct packet: %zu bytes\n", sizeof(PacketStruct));
    printf("Union packet: %zu bytes\n", sizeof(PacketUnion));

    printf("Saved: %zu bytes (%.0f%%)\n",
        sizeof(PacketStruct) - sizeof(PacketUnion),
        (1.0 - (double)sizeof(PacketUnion) /
        sizeof(PacketStruct)) * 100);

    return 0;
}

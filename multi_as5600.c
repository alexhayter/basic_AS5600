#include <stdio.h>

#include "pico/stdlib.h"
#include "pio_i2c.h"

bool reserved_addr(uint8_t addr) {
    return (addr & 0x78) == 0 || (addr & 0x78) == 0x78;
}

int main() {
    stdio_init_all();

    uint sm[8];
    for(uint i=0;i<8;i++){
        PIO pio= i < 4 ? pio0 : pio1;
        sm[i] = pio_claim_unused_sm(pio,true);
    }

    uint offset0 = pio_add_program(pio0, &i2c_program);
    uint offset1 = pio_add_program(pio1, &i2c_program);

    for(uint i=0;i<4;i++){
        i2c_program_init(pio0, sm[i], offset0, 2*i+2, 2*i+3);
    }

    for(uint i=4;i<8;i++){   
        i2c_program_init(pio1, sm[i], offset1, 2*i+2, 2*i+3);
    }    
while(true){
    sleep_ms(500);
    for (int i=0;i<8;i++){
        PIO pio= i < 4 ? pio0 : pio1;
        printf("\nPIO I2C SM %i \t",i);
        int addr = 0x36;
        int result = -1;
        sleep_ms(20);
        result = pio_i2c_read_blocking(pio, sm[i], addr, NULL, 0);
        sleep_ms(20);
        printf(result < 0 ? "not connected" : "connected");
        if (result==0){
            uint8_t statusReg = 0x0C;
            uint8_t data[2]; // Result byte
            pio_i2c_write_blocking(pio,sm[i], addr, &statusReg, 1);
            pio_i2c_read_blocking(pio,sm[i], addr, data, 2);
            uint16_t rawAngle = data[0];
            rawAngle <<= 8;
            rawAngle |= data[1];
            printf("Raw Angle: %i ",rawAngle);
        }
        sleep_ms(20);
    }    
    }printf("done\n");
    
    //for(uint i=4;i<8;i++){
    //    pio_sm_restart(pio1, 0x3);
    //}

    //for(uint i=0;i<4;i++){
    //    pio_sm_restart(pio0, 0x3);
    //}

    //pio_remove_program(pio0, &i2c_program,offset0);
    //pio_remove_program(pio1, &i2c_program,offset1);
    return 0;
}

#include "main.h"

/**
 * Creates a microsecond delay necessary for 100kHz I2C timing limits
 */
static void i2c_delay(void) {
    _nop_(); _nop_(); _nop_(); _nop_();
}

/**
 * Prepares the bus by forcing lines high safely
 */
void i2c_init(void) {
    SDA = 1;
    SCL = 1;
}

static void i2c_start(void) {
    SDA = 1; SCL = 1; i2c_delay();
    SDA = 0; i2c_delay(); // High-to-low transition while SCL is High = START
    SCL = 0;
}

static void i2c_stop(void) {
    SDA = 0; SCL = 1; i2c_delay();
    SDA = 1; i2c_delay(); // Low-to-high transition while SCL is High = STOP
}

void i2c_write_byte(unsigned char byte_data) {
    unsigned char i;
    for(i = 0; i < 8; i++) {
        SDA = (byte_data & 0x80) ? 1 : 0; // Present current bit
        byte_data <<= 1;
        SCL = 1; i2c_delay();
        SCL = 0; i2c_delay();
    }
    SDA = 1; // Release data line to listen for the hardware Acknowledgement
    SCL = 1; i2c_delay();
    SCL = 0; i2c_delay(); // Ignore ACK bit check for simulation safety
}

unsigned char i2c_read_byte(void) {
    unsigned char i, read_payload = 0;
    SDA = 1; // Configure SDA line as input
    for(i = 0; i < 8; i++) {
        read_payload <<= 1;
        SCL = 1; i2c_delay();
        if(SDA) read_payload |= 0x01; // Sample current bus bit
        SCL = 0; i2c_delay();
    }
    // Issue a NACK (No Acknowledge) to terminate byte stream
    SDA = 1; 
    SCL = 1; i2c_delay();
    SCL = 0; i2c_delay();
    return read_payload;
}

/**
 * Saves a single byte value to a targeted memory address location
 */
void eeprom_write(unsigned char cell_address, unsigned char data_value) {
    i2c_start();
    i2c_write_byte(0xA0);        // Hardware Address Block + Write Flag (0)
    i2c_write_byte(cell_address); // Memory Target Cell Location Address
    i2c_write_byte(data_value);   // Payload Data Byte
    i2c_stop();
    hold_ms(10);                  // Mandatory self-timed non-volatile write wait
}

/**
 * Pulls a single byte value from a targeted memory address location
 */
unsigned char eeprom_read(unsigned char cell_address) {
    unsigned char raw_data = 0;
    
    // Fake write cycle to prime internal memory location register
    i2c_start();
    i2c_write_byte(0xA0);        
    i2c_write_byte(cell_address); 
    
    // Switch over to actual reading sequence
    i2c_start();                 
    i2c_write_byte(0xA1);        // Hardware Address Block + Read Flag (1)
    raw_data = i2c_read_byte();
    i2c_stop();
    
    return raw_data;
}

void eeprom_write_uint32_t(unsigned char cell_address, unsigned long data_value)
{
    // Break down a 32-bit long into four 8-bit bytes and write them to sequential memory cells
    eeprom_write(cell_address,     (unsigned char)(data_value & 0xFF));
    eeprom_write(cell_address + 1, (unsigned char)((data_value >> 8) & 0xFF));
    eeprom_write(cell_address + 2, (unsigned char)((data_value >> 16) & 0xFF));
    eeprom_write(cell_address + 3, (unsigned char)((data_value >> 24) & 0xFF));
}

unsigned long eeprom_read_uint32_t(unsigned char cell_address)
{
    unsigned long first  = eeprom_read(cell_address);
    unsigned long second = eeprom_read(cell_address + 1);
    unsigned long third  = eeprom_read(cell_address + 2);
    unsigned long fourth = eeprom_read(cell_address + 3);
    
    // Shift and recombine the individual bytes back into a true 32-bit unsigned long
    return (first | (second << 8) | (third << 16) | (fourth << 24));
}

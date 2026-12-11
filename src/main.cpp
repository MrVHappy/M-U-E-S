#include "NES.hpp"
#include "Mapper.hpp"
#include "BUS.hpp"
#include "Cartridge.hpp"
#include "PPU.hpp"
#include "register_bit.hpp"
#include <iomanip>
#include <Windows.h>
#define TEST_ROM "C:\\Users\\Sebastian\\OneDrive\\Documents\\GitHub\\M-U-E-S\\TEST\\nestest.nes"
// array for testing:
// Create this in your NES class header or as a module-level constant
// const char* opcode_names[256] = {
//     "BRK",    "ORA",    "NOP",    "SLO",    "NOP",    "ORA",    "ASL",    "SLO",    // 0x00-0x07
//     "PHP",    "ORA",    "ASL",    "NOP",    "NOP",    "ORA",    "ASL",    "SLO",    // 0x08-0x0F
//     "BPL",    "ORA",    "NOP",    "SLO",    "NOP",    "ORA",    "ASL",    "SLO",    // 0x10-0x17
//     "CLC",    "ORA",    "NOP",    "SLO",    "NOP",    "ORA",    "ASL",    "SLO",    // 0x18-0x1F

//     "JSR",    "AND",    "NOP",    "RLA",    "BIT",    "AND",    "ROL",    "RLA",    // 0x20-0x27
//     "PLP",    "AND",    "ROL",    "NOP",    "BIT",    "AND",    "ROL",    "RLA",    // 0x28-0x2F
//     "BMI",    "AND",    "NOP",    "RLA",    "NOP",    "AND",    "ROL",    "RLA",    // 0x30-0x37
//     "SEC",    "AND",    "NOP",    "RLA",    "NOP",    "AND",    "ROL",    "RLA",    // 0x38-0x3F

//     "RTI",    "EOR",    "NOP",    "SRE",    "NOP",    "EOR",    "LSR",    "SRE",    // 0x40-0x47
//     "PHA",    "EOR",    "LSR",    "NOP",    "JMP",    "EOR",    "LSR",    "SRE",    // 0x48-0x4F
//     "BVC",    "EOR",    "NOP",    "SRE",    "NOP",    "EOR",    "LSR",    "SRE",    // 0x50-0x57
//     "CLI",    "EOR",    "NOP",    "SRE",    "NOP",    "EOR",    "LSR",    "SRE",    // 0x58-0x5F

//     "RTS",    "ADC",    "NOP",    "RRA",    "NOP",    "ADC",    "ROR",    "RRA",    // 0x60-0x67
//     "PLA",    "ADC",    "ROR",    "NOP",    "JMP",    "ADC",    "ROR",    "RRA",    // 0x68-0x6F
//     "BVS",    "ADC",    "NOP",    "RRA",    "NOP",    "ADC",    "ROR",    "RRA",    // 0x70-0x77
//     "SEI",    "ADC",    "NOP",    "RRA",    "NOP",    "ADC",    "ROR",    "RRA",    // 0x78-0x7F

//     "NOP",    "STA",    "NOP",    "SAX",    "STY",    "STA",    "STX",    "SAX",    // 0x80-0x87
//     "DEY",    "NOP",    "TXA",    "NOP",    "STY",    "STA",    "STX",    "SAX",    // 0x88-0x8F
//     "BCC",    "STA",    "NOP",    "NOP",    "STY",    "STA",    "STX",    "SAX",    // 0x90-0x97
//     "TYA",    "STA",    "TXS",    "NOP",    "NOP",    "STA",    "NOP",    "NOP",    // 0x98-0x9F

//     "LDY",    "LDA",    "LDX",    "LAX",    "LDY",    "LDA",    "LDX",    "LAX",    // 0xA0-0xA7
//     "TAY",    "LDA",    "TAX",    "LAX",    "LDY",    "LDA",    "LDX",    "LAX",    // 0xA8-0xAF
//     "BCS",    "LDA",    "NOP",    "LAX",    "LDY",    "LDA",    "LDX",    "LAX",    // 0xB0-0xB7
//     "CLV",    "LDA",    "TSX",    "NOP",    "LDY",    "LDA",    "LDX",    "LAX",    // 0xB8-0xBF

//     "CPY",    "CMP",    "NOP",    "DCP",    "CPY",    "CMP",    "DEC",    "DCP",    // 0xC0-0xC7
//     "INY",    "CMP",    "DEX",    "NOP",    "CPY",    "CMP",    "DEC",    "DCP",    // 0xC8-0xCF
//     "BNE",    "CMP",    "NOP",    "DCP",    "NOP",    "CMP",    "DEC",    "DCP",    // 0xD0-0xD7
//     "CLD",    "CMP",    "NOP",    "DCP",    "NOP",    "CMP",    "DEC",    "DCP",    // 0xD8-0xDF

//     "CPX",    "SBC",    "NOP",    "ISB",    "CPX",    "SBC",    "INC",    "ISB",    // 0xE0-0xE7
//     "INX",    "SBC",    "NOP",    "SBC",    "CPX",    "SBC",    "INC",    "ISB",    // 0xE8-0xEF
//     "BEQ",    "SBC",    "NOP",    "ISB",    "NOP",    "SBC",    "INC",    "ISB",    // 0xF0-0xF7
//     "SED",    "SBC",    "NOP",    "ISB",    "NOP",    "SBC",    "INC",    "ISB"     // 0xF8-0xFF
// };


#define DEBUG

int main(int argc, char*argv[]){
    // initialisation of the emulator
    BUS bus = BUS();
    // connect the bus with the cartridge
    Cartridge rom = Cartridge(&bus);
    rom.get_mapper_info().set_cart_info(&rom);
    #ifdef DEBUG
        rom.reset_cart();
    #endif
    // if(!rom.load_ROM("C:\\Users\\Sebastian\\OneDrive\\Documents\\GitHub\\M-U-E-S\\TEST\\nestest.nes")){
    //     // if ROM is invalid load error
    //     std::cout << "Error:\t failed to load ROM" << std::endl;
    //     rom.reset_cart();
    // }
    // // connect the cartridge with the bus
    bus.set_cartridge(&rom);
    // connect bus with PPU
    PPU ppu = PPU(&bus);
    // connect PPU with BUS
    bus.set_ppu(&ppu);
    // connect the bus with the CPU
    NES nes = NES(&bus);
    // reset the CPU
    nes.reset();

    ppu.set_mask(0x08);
    
    std::cout << std::hex << std::setfill('0');

    std::cout << "PPU CPU BUS INTERGRATION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    bus.reset_state();
    ppu.reset_state();

    ppu.set_mask(0x00);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(64);

    ppu.set_low_shift(0x00);
    ppu.set_high_shift(0x00);
    ppu.set_fine_x(0);
    ppu.set_pal_state(0);
    ppu.set_oam_ram(0xFF);

    ppu.write_oam_ram(0,0x00);
    ppu.write_oam_ram(1,0x02);
    ppu.write_oam_ram(2,0x00);
    ppu.write_oam_ram(3,0x08);

    ppu.tick();
    ppu.tick();

    if(ppu.get_sprite_oam()[0] == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_original_oam_index()[0] == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_sprite_pattern_low(0,0xFF);
    ppu.write_sprite_pattern_high(0,0x00);

    ppu.set_mask(0x1E);
    ppu.set_dot_count(9);
    ppu.set_low_shift(0x4000);
    ppu.set_high_shift(0x0000);
    ppu.set_fine_x(0);

    ppu.tick();

    if(ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x40){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << static_cast<int>(ppu.get_status()) << std::endl;
        std::cout << "EXPECTED: " << 0x40 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    int status = bus.read(0x2002);

    if(status == 0x40){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << status << std::endl;
        std::cout << "EXPECTED: " << 0x40 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x40){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << static_cast<int>(ppu.get_status()) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0x40){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << status << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 2" << std::endl;
    ppu.reset_state();
    bus.reset_state();

    ppu.update_v_blank();

    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    ppu.reset_state();
    bus.reset_state();

    ppu.update_sprite_overflow();

    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    ppu.reset_state();
    bus.reset_state();

    ppu.update_sprite_overflow();
    ppu.update_sprite_0_hit();
    ppu.update_v_blank();

    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl; 
    }
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0xE0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0xE0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SPRITE 0 HIT: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x60){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << static_cast<int>(ppu.get_status()) << std::endl;
        std::cout << "EXPECTED: " << 0x60 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    ppu.reset_state();
    bus.reset_state();

    ppu.set_v(0x2000);
    ppu.set_t(0x0000);

    bus.write(0x2005,0x12);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    ppu.reset_state();
    bus.reset_state();

    bus.write(0x2000,0x80);
    
    if(ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    ppu.update_v_blank();
    ppu.update_nmi();

    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_nmi()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << static_cast<int>(ppu.get_status()) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    status = bus.read(0x2002);

    if(status == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_nmi()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "NMI: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << static_cast<int>(ppu.get_status()) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "NMI INTEGRATION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    ppu.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(340);
    ppu.update_nmi_output();
    ppu.clear_v_blank();
    ppu.clear_nmi();

    bus.set_NOP_sys_ram();
    rom.set_PRG_NOP();
    rom.set_FA_FB(0x00,0x80);

    nes.execute();
    
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x1FD) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x1FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(340);
    ppu.clear_nmi_output();
    ppu.clear_v_blank();
    ppu.clear_nmi();

    rom.set_PRG_NOP();
    bus.set_NOP_sys_ram();

    nes.execute();

    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_pc() == 0xC001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.set_scan_ln_count(241);
    ppu.set_dot_count(10);
    ppu.update_v_blank();
    ppu.update_nmi_output();
    ppu.clear_nmi();

    bus.write(0x2000,0x80);

    rom.set_PRG_NOP();
    rom.set_FA_FB(0x00,0x80);

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(true);

    ppu.set_scan_ln_count(241);
    ppu.set_dot_count(10);
    ppu.update_v_blank();
    ppu.update_nmi_output();
    ppu.update_nmi();

    bus.write(0x2000,0x00);

    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_status() == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_nmi()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.update_nmi_output();

    rom.set_PRG_NOP();
    rom.set_FA_FB(0x34,0x12);

    nes.execute();

    if(nes.get_pc() == 0x1234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.set_nmi_output(true);

    rom.set_PRG_NOP();
    rom.set_FA_FB(0x00,0x80);

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    ppu.reset_state();
    nes.reset_state();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.update_nmi_output();

    rom.set_PRG_NOP();
    rom.set_FA_FB(0x00,0x80);

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    ppu.clear_v_blank();
    ppu.update_nmi();

    nes.execute();

    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    ppu.update_v_blank();
    ppu.update_nmi();

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BRK AND RTI TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl; 
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();
    
    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(bus.read(0x01FB) == 0x34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFA);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x40);

    bus.write_sys_ram(0x01FB,0xFF);
    bus.write_sys_ram(0x01FC,0x34);
    bus.write_sys_ram(0x01FD,0x92);

    nes.execute();

    if(nes.get_pc() == 0x9234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0xA1);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x1000,0x40);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0xB1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();
    if(nes.get_pc() == 0xC002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xA1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5 A" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();

    nes.set_pc(0xC000);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x4000,0x58);

    nes.execute();

    if(nes.get_pc() == 0xC001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5 B" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();

    nes.set_pc(0xC000);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x4000,0x78);

    nes.execute();

    if(nes.get_pc() == 0xC001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PASS" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0x00);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x0100) == 0xC0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FF) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FE) == 0x34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFC);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x40);
    
    bus.write_sys_ram(0x01FD,0xFF);
    bus.write_sys_ram(0x01FE,0x34);
    bus.write_sys_ram(0x01FF,0x92);

    nes.execute();

    if(nes.get_pc() == 0x9234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8 A" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC0FE);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x40FE,0x00);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8 B" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC0FF);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x40FF,0x00);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xC1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 A" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x00);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x1000,0x40);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xC002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 B" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0xFF);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x1000,0x40);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();
    
    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xC002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 C" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x41);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x1000,0x40);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xC002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0x61){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 D" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x8A);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x1000,0x40);
    rom.db_write_PRG(0x7FFE,0x00);
    rom.db_write_PRG(0x7FFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xC002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xAA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 10 A" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x7FFE,0x23);
    rom.db_write_PRG(0x7FFF,0x81);

    nes.execute();

    if(nes.get_pc() == 0x8123){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 10 B" << std::endl;
    ppu.reset_state();
    nes.reset_state();
    rom.reset_cart();
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    nes.set_pc(0xC000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_prev_nmi_line(false);

    rom.db_write_PRG(0x4000,0x00);
    rom.db_write_PRG(0x7FFE,0xEF);
    rom.db_write_PRG(0x7FFF,0xBE);

    nes.execute();

    if(nes.get_pc() == 0xBEEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "IRQ REQUEST TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();

    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    nes.set_irq_request(true);

    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    nes.set_irq_request(true);
    
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.set_irq_request(false);

    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.set_irq_request(true);

    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.reset_state();

    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "IRQ SERVICING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    rom.reset_cart();
    bus.reset_state();
    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();
    
    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    rom.reset_cart();
    bus.reset_state();
    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    rom.db_write_PRG(0x8000,0xEA);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0xE9);
    nes.set_irq_request(true);
    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    rom.db_write_PRG(0x8000,0xEA);

    nes.execute();

    if(bus.read(0x01FB) == 0xE9){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    nes.set_pc(0x8000);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFE,0x34);
    rom.db_write_PRG(0xFFFF,0x12);

    nes.execute();

    if(nes.get_pc() == 0x1234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    nes.set_pc(0x8000);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);

    int start_cycle = bus.get_cpu_cycles();
    nes.execute();

    if(bus.get_cpu_cycles() == (start_cycle + 9)){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(false);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);

    start_cycle = bus.get_cpu_cycles();

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_cpu_cycles() == (start_cycle + 2)){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x9000,0x40);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    start_cycle = bus.get_cpu_cycles();

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_cpu_cycles() == (start_cycle + 13)){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x9000,0x40);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    nes.set_irq_request(false);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 10" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.update_nmi_output();

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFA,0x34);
    rom.db_write_PRG(0xFFFB,0x12);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x1234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "IRQ POLLING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);

    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    rom.db_write_PRG(0x8000,0x58);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);
    
    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPETED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    rom.db_write_PRG(0x8000,0x58);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0x78);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0x78);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFC);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0x28);
    rom.db_write_PRG(0x8001,0xEA);

    bus.write(0x01FD,0x20);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    if(bus.read(0x01FD) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFC);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0x28);

    bus.write(0x01FD,0x24);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);

    rom.set_PRG_NOP();
    bus.clear_sys_ram();

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x81);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();
    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
    }
    if(bus.read(0x01FD) == 0x81){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x81 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);
    nes.set_irq_request(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x24);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x81);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x8100){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8100 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x81){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x81 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "NMI and IRQ priority tests" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.set_nmi_output(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0x90);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD" << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC" << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB" << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PREV NMI LINE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.set_nmi_output(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);

    rom.db_write_PRG(0x9000,0x58);
    rom.db_write_PRG(0x9001,0xEA);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0x90);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FALG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.clear_v_blank();
    nes.execute();

    if(nes.get_pc() == 0x9001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF7 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPETED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FA: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F9) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F8) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F8: " << static_cast<int>(bus.read(0x01F8)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_irq_request(false);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.set_nmi_output(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    ppu.reset_state();
    rom.reset_cart();
    bus.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);
    nes.set_prev_nmi_line(false);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);
    nes.set_irq_request(false);
    nes.set_prev_nmi_line(false);

    ppu.update_v_blank();
    ppu.set_nmi_output(true);

    bus.clear_sys_ram();
    rom.set_PRG_NOP();

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x9000,0xEA);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_prev_nmi_line()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PREV NMI: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "NMI AND IRQ INTERACTION WITH RTI TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x40);
    
    bus.write(0x01FB,0xFF);
    bus.write(0x01FC,0x34);
    bus.write(0x01FD,0x92);

    nes.execute();

    if(nes.get_pc() == 0x9234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9234 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0xEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << nes.get_status_flag() << std::endl;
        std::cout << "EXPECTED: " << 0xEF << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x40);
    
    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0xCD);
    bus.write(0x01FD,0xAB);

    nes.execute();

    if(nes.get_pc() == 0xABCD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xABCD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS: " << nes.get_status_flag() << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: FAIL" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x40);
    rom.db_write_PRG(0x9000,0xEA);

    bus.write(0x01FB,0x24);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    nes.set_irq_request(true);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x40);
    
    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    nes.set_irq_request(true);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    nes.set_irq_request(true);

    nes.set_prev_nmi_line(false);
    ppu.set_nmi_output(true);
    ppu.update_v_blank();
    ppu.update_nmi();

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0x80);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "IRQ POLLING BEHAVIOUR TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x58);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x58);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE, 0x00);
    rom.db_write_PRG(0xFFFF, 0xA0);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x1FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x78);
    rom.db_write_PRG(0xFFFE, 0x00);
    rom.db_write_PRG(0xFFFF, 0xA0);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x78);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0x8002,0xEA);
    
    nes.set_irq_request(false);
    
    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0x8002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8002 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8003){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8003 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl; 
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x28);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE, 0x00);
    rom.db_write_PRG(0xFFFF, 0xA0);

    bus.write(0x01FB,0x20);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF8){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF8 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FA: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F9) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x28);
    bus.write(0x01FB,0x24);

    rom.db_write_PRG(0xFFFE, 0x00);
    rom.db_write_PRG(0xFFFF, 0xA0);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF8){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF8 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FA: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F9) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x28);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE, 0x00);
    rom.db_write_PRG(0xFFFF, 0xA0);

    bus.write(0x01FB,0x20);

    nes.set_irq_request(false);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF8){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF8 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FA: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    if(bus.read(0x01F9) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0x8002,0xEA);
    rom.db_write_PRG(0x8003,0xEA);

    nes.set_irq_request(true);

    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8002 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8003){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8003 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8004){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8004 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "RTI AND NMI/IRQ INTERACTION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x40);
    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x34);
    bus.write(0x01FD,0x92);

    nes.execute();

    if(nes.get_pc() == 0x9234){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9234 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0x40);
    rom.db_write_PRG(0x9000,0xEA);

    bus.write(0x01FB,0x24);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    nes.execute();

    if(nes.get_pc() == 0x9001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    nes.set_irq_request(false);

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    nes.set_irq_request(false);

    rom.db_write_PRG(0x8000,0x40);
    rom.db_write_PRG(0x9000,0xEA);
    rom.db_write_PRG(0x9001,0xEA);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0xB0);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    nes.set_irq_request(true);
    ppu.set_nmi_output(true);
    ppu.update_v_blank();
    ppu.update_nmi();
    
    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x9000,0x40);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0xEA);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0x9000,0x40);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.set_irq_request(false);
    nes.execute();

    if(nes.get_pc() == 0x8001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8002 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "RTI DMA INTERACTION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x40);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    bus.set_dma_timer(2);
    bus.dma_activate();

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: DISABLED" << std::endl;
        std::cout << "EXPECTED: ENABLED" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_timer() == 1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA TIMER: " << bus.get_dma_timer() << std::endl;
        std::cout << "EXPECTED: " << 1 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: ACTIVATED" << std::endl;
        std::cout << "EXPECTED: DEACTIVATED" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_timer() == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA TIMER: " << bus.get_dma_timer() << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x40);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0xB0);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    ppu.set_nmi_output(true);
    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(338);

    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    if(bus.read(0x01FD) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "NMI OUTPUT: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_nmi()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "NMI: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFA);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x40);
    rom.db_write_PRG(0x9000,0xEA);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0xB0);

    bus.write(0x01FB,0x20);
    bus.write(0x01FC,0x00);
    bus.write(0x01FD,0x90);

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_nmi_output(true);
    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(338);

    bus.set_dma_timer(2);
    bus.dma_activate();

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: DEACTIVATED" << std::endl;
        std::cout << "EXPECTED: ACTIVATED" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x9000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x9000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: ACTIVATED" << std::endl;
        std::cout << "EXPECTED: DEACTIVATED" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x90){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x90 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BRK AND DMA INTERACTION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    bus.set_dma_timer(2);
    bus.dma_activate();

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: DEACTIVE" << std::endl;
        std::cout << "EXPECTED: ACTIVE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_timer() == 1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA TIMER: " << bus.get_dma_timer() << std::endl;
        std::cout << "EXPECTED: " << 1 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: ACTIVE" << std::endl;
        std::cout << "EXPECTED: DEACTIVE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_timer() == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA TIMER: " << bus.get_dma_timer() << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x30){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x30 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0xA000,0xEA);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    bus.set_dma_timer(1);
    bus.dma_activate();

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: ACTIVE" << std::endl;
        std::cout << "EXPECTED: DEACTIVE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.get_dma_timer() == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA TIMER: " << bus.get_dma_timer() << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x30){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x30 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FALG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x24);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xB0);

    bus.write(0x01FD,0xAA);
    bus.write(0x01FC,0xBB);
    bus.write(0x01FB,0xCC);

    bus.set_dma_timer(2);
    bus.dma_activate();

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS REGISTER: " << nes.get_status_flag() << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xAA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0xAA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0xBB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0xBB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0xCC){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0xCC << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0x8000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0x8000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag() == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "STATUS REGISTER: " << nes.get_status_flag() << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0xAA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0xAA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0xBB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0xBB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0xCC){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0xCC << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!bus.get_dma_active()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DMA: ACTIVATED" << std::endl;
        std::cout << "EXPECTED: DEACTIVATED" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BRK AND NMI/IRQ INTERACTION TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);
    rom.db_write_PRG(0xA000,0xEA);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    nes.execute();

    if(nes.get_pc() == 0xA000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x30){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x30 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    nes.execute();

    if(nes.get_pc() == 0xA001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xA001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xFA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0xB0);

    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(338);
    ppu.set_nmi_output(true);

    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF7 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x30){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x30 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0xA0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0xA0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F9) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F8) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F8: " << static_cast<int>(bus.read(0x01F8)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    nes.set_pc(0x8000);
    nes.set_stack_ptr(0xFD);
    nes.set_status_flag(0x20);
    nes.set_irq_request(true);

    rom.db_write_PRG(0x8000,0x00);
    rom.db_write_PRG(0x8001,0xEA);

    rom.db_write_PRG(0xFFFE,0x00);
    rom.db_write_PRG(0xFFFF,0xA0);

    rom.db_write_PRG(0xFFFA,0x00);
    rom.db_write_PRG(0xFFFB,0xB0);

    ppu.set_scan_ln_count(240);
    ppu.set_dot_count(338);
    ppu.set_nmi_output(true);

    nes.execute();

    if(nes.get_pc() == 0xB000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PC: " << static_cast<int>(nes.get_pc()) << std::endl;
        std::cout << "EXPECTED: " << 0xB000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_stack_ptr() == 0xF7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SP: " << static_cast<int>(nes.get_stack_ptr()) << std::endl;
        std::cout << "EXPECTED: " << 0xF7 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FD) == 0x80){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FD: " << static_cast<int>(bus.read(0x01FD)) << std::endl;
        std::cout << "EXPECTED: " << 0x80 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FC) == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FC: " << static_cast<int>(bus.read(0x01FC)) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FB) == 0x30){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FB: " << static_cast<int>(bus.read(0x01FB)) << std::endl;
        std::cout << "EXPECTED: " << 0x30 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01FA) == 0xA0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01FA: " << static_cast<int>(bus.read(0x01FA)) << std::endl;
        std::cout << "EXPECTED: " << 0xA0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F9) == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F9: " << static_cast<int>(bus.read(0x01F9)) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(bus.read(0x01F8) == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RAM 0x01F8: " << static_cast<int>(bus.read(0x01F8)) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_irq_requested()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "IRQ: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::I)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "I FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!nes.get_status_flag()[bit_index(register_bit::B)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "B FLAG: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(nes.get_status_flag()[bit_index(register_bit::DASH)]){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "DASH FLAG: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }


    std::cout << "PPU REGISTER CORRECTNESS TESTS" << std::endl;
    std::cout << "TEST 1 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2000,0x96);

    if(ppu.get_ctrl() == 0x96){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CTRL REGISTER: " << static_cast<int>(ppu.get_ctrl()) << std::endl;
        std::cout << "EXPECTED: " << 0x96 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x0C00) == 0x0800){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x0C00: " << static_cast<int>(ppu.get_t() & 0x0C00) << std::endl;
        std::cout << "EXPECTED: " << 0x0800 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_nmi_output()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "NMI OUTPUT: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl; 
    }

    std::cout << "TEST 1 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2000,0x03);

    if(ppu.get_ctrl() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CTRL REGISTER: " << static_cast<int>(ppu.get_ctrl()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x0C00) == 0x0C00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x0C00: " << static_cast<int>(ppu.get_t() & 0x0C00) << std::endl;
        std::cout << "EXPECTED: " << 0x0C00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2000,0x00);

    if(ppu.get_ctrl() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CTRL REGISTER: " << static_cast<int>(ppu.get_ctrl()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x0C00) == 0x0000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x0C00: " << static_cast<int>((ppu.get_t() & 0x0C00)) << std::endl;
        std::cout << "EXPECTED: " << 0x0000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2001,0x1E);

    if(ppu.get_mask() == 0x1E){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "MASK: " << static_cast<int>(ppu.get_mask()) << std::endl;
        std::cout << "EXPECTED: " << 0x1E << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2001,0xE7);

    if(ppu.get_mask() == 0xE7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "MASK: " << static_cast<int>(ppu.get_mask()) << std::endl;
        std::cout << "EXPECTED: " << 0xE7 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    bus.write(0x2001,0x00);

    if(ppu.get_mask() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "MASK: " << static_cast<int>(ppu.get_mask()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.update_sprite_overflow();
    ppu.update_sprite_0_hit();
    ppu.update_v_blank();

    int result = bus.read(0x2002);

    if(result == 0xE0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "0x2002 READ: " << result << std::endl;
        std::cout << "EXPECTED: " << 0xE0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SPRITE OVER FLOW: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SPRITE 0 HIT: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.update_sprite_overflow();

    result = bus.read(0x2002);

    if(result == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "0x2002 READ: " << result << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_sprite_overflow()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SPRITE OVERFLOW: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    if(!ppu.get_sprite_0_hit()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "SPRITE 0 HIT: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE " << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_v_blank()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V BLANK: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3 C" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2005,0x55);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.read(0x2002);

    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2003,0xFE);

    if(ppu.get_oam_adrr() == 0xFE){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADDR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFE << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2004,0xAB);

    if(ppu.read_oam_ram(0xFE) == 0xAB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM RAM 0xFE: " << static_cast<int>(ppu.read_oam_ram(0xFE)) << std::endl;
        std::cout << "EXPECTED: " << 0xAB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_oam_adrr() == 0xFF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADDR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFF << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    bus.write(0x2004,0xCD);

    if(ppu.read_oam_ram(0xFF) == 0xCD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM RAM 0xFF: " << static_cast<int>(ppu.read_oam_ram(0xFF)) << std::endl;
        std::cout << "EXPECTED: " << 0xCD << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    if(ppu.get_oam_adrr() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2004,0xCD);

    if(ppu.read_oam_ram(0x00) == 0xCD){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM RAM 0x00: " << static_cast<int>(ppu.read_oam_ram(0x00)) << std::endl;
        std::cout << "EXPECTED: " << 0xCD << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_oam_adrr() == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2004,0xEF);
    
    if(ppu.read_oam_ram(0x01) == 0xEF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM RAM 0x01: " << static_cast<int>(ppu.read_oam_ram(0x01)) << std::endl;
        std::cout << "EXPECTED: " << 0xEF << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_oam_adrr() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2003,0x20);
    bus.write(0x2004,0xAB);

    if(ppu.get_oam_adrr() == 0x21){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0x21 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2003,0x20);

    result = bus.read(0x2004);

    if(result == 0xAB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "READ 0x2004: " << result << std::endl;
        std::cout << "EXPECTED: " << 0xAB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_oam_adrr() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2005,0x2D);

    if(ppu.get_fine_x() == 0x05){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FINE X: " << static_cast<int>(ppu.get_fine_x()) << std::endl;
        std::cout << "EXPECTED: " << 0x05 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x001F) == 0x0005){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x001F: " << static_cast<int>(ppu.get_t() & 0x001F) << std::endl;
        std::cout << "EXPECTED: " << 0x0005 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2005,0x2D);
    bus.write(0x2005,0xB6);

    if(ppu.get_fine_x() == 0x05){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FINE X" << static_cast<int>(ppu.get_fine_x()) << std::endl;
        std::cout << "EXPECTED: " << 0x05 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x001F) == 0x0005){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x001F: " << static_cast<int>(ppu.get_t() & 0x001F) << std::endl;
        std::cout << "EXPECTED: " << 0x0005 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x03E0) == 0x02C0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x03E0: " << static_cast<int>(ppu.get_t() & 0x03E0) << std::endl;
        std::cout << "EXPECTED: " << 0x02C0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x7000) == 0x6000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x7000: " << static_cast<int>(ppu.get_t() & 0x7000) << std::endl;
        std::cout << "EXPECTED: " << 0x6000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2006,0xFF);

    if((ppu.get_t() & 0x7F00) == 0x3F00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x7F00: " << static_cast<int>(ppu.get_t() & 0x7F00) << std::endl;
        std::cout << "EXPECTED: " << 0x3F00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2006,0x3F);
    bus.write(0x2006,0x20);

    if(ppu.get_t() == 0x3F20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T REGISTER: " << static_cast<int>(ppu.get_t()) << std::endl;
        std::cout << "EXPECTED: " << 0x3F20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v() == 0x3F20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x3F20 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2006,0xFF);
    bus.write(0x2006,0xAA);

    if(ppu.get_t() == 0x3FAA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T REGISTER: " << static_cast<int>(ppu.get_t()) << std::endl;
        std::cout << "EXPECTED: " << 0x3FAA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v() == 0x3FAA){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x3FAA << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2006,0x21);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2005,0x40);

    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_fine_x() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "FINE X: " << static_cast<int>(ppu.get_fine_x()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if((ppu.get_t() & 0x03E0) == 0x0100){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "T AND 0x03E0: " << static_cast<int>(ppu.get_t() & 0x03E0) << std::endl;
        std::cout << "EXPECTED: " << 0x0100 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2005,0x28);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2006,0x21);

    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 10" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2005,0x28);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    result = bus.read(0x2002);

    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2006,0x21);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 11 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x2008,0x96);

    if(ppu.get_ctrl() == 0x96){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CTRL REGISTER: " << static_cast<int>(ppu.get_ctrl()) << std::endl;
        std::cout << "EXPECTED: " << 0x96 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2009,0xA5);

    if(ppu.get_mask() == 0xA5){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "MASK REGISTER: " << static_cast<int>(ppu.get_mask()) << std::endl;
        std::cout << "EXPECTED: " << 0xA5 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x200B,0xFE);

    if(ppu.get_oam_adrr() == 0xFE){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFE << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x200C,0xAB);

    if(ppu.read_oam_ram(0xFE) == 0xAB){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM RAM 0xFE: " << static_cast<int>(ppu.read_oam_ram(0xFE)) << std::endl;
        std::cout << "EXPECTED: " << 0xAB << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_oam_adrr() == 0xFF){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "OAM ADRR: " << static_cast<int>(ppu.get_oam_adrr()) << std::endl;
        std::cout << "EXPECTED: " << 0xFF << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 11 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    bus.write(0x3456,0x03);

    if(ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: FALSE" << std::endl;
        std::cout << "EXPECTED: TRUE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x3456,0x20);

    if(ppu.get_v() == 0x0320){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0320 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(!ppu.get_write_toggle()){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "WRITE TOGGLE: TRUE" << std::endl;
        std::cout << "EXPECTED: FALSE" << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "CHR MEMORY MAPPING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x0000,12);
    rom.get_mapper_info().write_CHR(0x0100,34);
    rom.get_mapper_info().write_CHR(0x1000,56);
    rom.get_mapper_info().write_CHR(0x1FFF,78);

    rom.set_CHR(1);

    if(rom.get_mapper_info().read_CHR(0x0000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x0100) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0100: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0100)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1000) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1000)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1FFF) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1FFF: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1FFF)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x0000,12);
    rom.get_mapper_info().write_CHR(0x0100,34);
    rom.get_mapper_info().write_CHR(0x1FFF,56);

    rom.set_CHR(1);

    rom.get_mapper_info().write_CHR(0x0000,0xAA);
    rom.get_mapper_info().write_CHR(0x1000,0xBB);
    rom.get_mapper_info().write_CHR(0x1FFF,0xCC);

    if(rom.get_mapper_info().read_CHR(0x0000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x0100) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0100: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0100)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1FFF) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1000)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x0000,12);
    rom.get_mapper_info().write_CHR(0x0100,34);
    rom.get_mapper_info().write_CHR(0x1000,56);
    rom.get_mapper_info().write_CHR(0x1FFF,78);

    if(rom.get_mapper_info().read_CHR(0x0000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x0100) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0100: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0100)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1000) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1000)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1FFF) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1FFF: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1FFF)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_v(0);

    bus.write(0x2007,12);

    if(ppu.get_v() == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    bus.write(0x2007,34);

    if(ppu.get_v() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_v(0x1000);

    bus.write(0x2007,56);
    if(ppu.get_v() == 0x1001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x1001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    ppu.set_v(0x1FFF);

    bus.write(0x2007,78);

    if(ppu.get_v() == 0x2000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x2000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    if(rom.get_mapper_info().read_CHR(0x0000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x0001) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0001: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0001)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1000) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1000)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1FFF) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1FFF: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1FFF)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x0000,12);
    rom.get_mapper_info().write_CHR(0x1000,34);
    rom.get_mapper_info().write_CHR(0x1FFF,56);

    rom.set_CHR(1);

    ppu.set_v(0);
    bus.write(0x2007,0xAA);

    ppu.set_v(0x1000);
    bus.write(0x2007,0xBB);

    ppu.set_v(0x1FFF);
    bus.write(0x2007,0xCC);

    if(rom.get_mapper_info().read_CHR(0x0000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x0000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x0000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    if(rom.get_mapper_info().read_CHR(0x1000) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1000: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1000)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(rom.get_mapper_info().read_CHR(0x1FFF) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "CHR @ 0x1FFF: " << static_cast<int>(rom.get_mapper_info().read_CHR(0x1FFF)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6 A" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x0000,12);
    ppu.set_v(0);

    bus.read(0x2007);
    result = bus.read(0x2007);

    if(result == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RESULT: " << result << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v() == 2){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 2 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6 B" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x1000,56);
    ppu.set_v(0x1000);

    bus.read(0x2007);
    result = bus.read(0x2007);

    if(result == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RESULT: " << result << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v() == 0x1002){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x1002 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6 C" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x1FFF,78);
    ppu.set_v(0x1FFF);

    bus.read(0x2007);
    result = bus.read(0x2007);

    if(result == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "RESULT: " << result << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_v() == 0x2001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x2001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "NAMETABLE MEMORY MAPPING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(0);

    ppu.write_vram(0x2000,12);

    if(ppu.read_vram(0x2000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2400) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2400: " << static_cast<int>(ppu.read_vram(0x2400)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x2800,34);

    if(ppu.read_vram(0x2800) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2C00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(0);

    ppu.write_vram(0x2000,12);
    ppu.write_vram(0x2800,34);

    if(ppu.read_vram(0x2000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2800) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2400) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2400: " << static_cast<int>(ppu.read_vram(0x2400)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2C00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2000,12);

    if(ppu.read_vram(0x2800) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x2400,34);

    if(ppu.read_vram(0x2C00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2000,12);
    ppu.write_vram(0x2400,34);

    if(ppu.read_vram(0x2000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2400) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2400: " << static_cast<int>(ppu.read_vram(0x2400)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2800) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2C00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2000,11);
    ppu.write_vram(0x23FF,22);
    ppu.write_vram(0x2400,33);
    ppu.write_vram(0x27FF,44);

    if(ppu.read_vram(0x2000) == 11){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 11 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x23FF) == 22){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x23FF: " << static_cast<int>(ppu.read_vram(0x23FF)) << std::endl;
        std::cout << "EXPECTED: " << 22 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2400) == 33){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2400: " << static_cast<int>(ppu.read_vram(0x2400)) << std::endl;
        std::cout << "EXPECTED: " << 33 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x27FF) == 44){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x27FF: " << static_cast<int>(ppu.read_vram(0x27FF)) << std::endl;
        std::cout << "EXPECTED: " << 44 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2800) == 11){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 11 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2BFF) == 22){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2BFF: " << static_cast<int>(ppu.read_vram(0x2BFF)) << std::endl;
        std::cout << "EXPECTED: " << 22 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2C00) == 33){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 33 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x2FFF) == 44){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2FFF: " << static_cast<int>(ppu.read_vram(0x2FFF)) << std::endl;
        std::cout << "EXPECTED: " << 44 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "PPU 0x3000-3EFF MIRRORING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(0);

    ppu.write_vram(0x2000,12);

    if(ppu.read_vram(0x3000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3000: " << static_cast<int>(ppu.read_vram(0x3000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    
    ppu.write_vram(0x3000,34);

    if(ppu.read_vram(0x2000) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(0);

    ppu.write_vram(0x2000,12);
    ppu.write_vram(0x2400,34);
    ppu.write_vram(0x2800,56);
    ppu.write_vram(0x2C00,78);

    if(ppu.read_vram(0x3000) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3000: " << static_cast<int>(ppu.read_vram(0x3000)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3400) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3400: " << static_cast<int>(ppu.read_vram(0x3400)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3800) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3800: " << static_cast<int>(ppu.read_vram(0x3800)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3C00) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3C00: " << static_cast<int>(ppu.read_vram(0x3C00)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2000,12);
    ppu.write_vram(0x2400,34);
    ppu.write_vram(0x2800,56);
    ppu.write_vram(0x2C00,78);

    if(ppu.read_vram(0x3000) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3000: " << static_cast<int>(ppu.read_vram(0x3000)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3400) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3400: " << static_cast<int>(ppu.read_vram(0x3400)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3800) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3800: " << static_cast<int>(ppu.read_vram(0x3800)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3C00) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3C00: " << static_cast<int>(ppu.read_vram(0x3C00)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x3000,12);

    if(ppu.read_vram(0x2000) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2000: " << static_cast<int>(ppu.read_vram(0x2000)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x3400,34);

    if(ppu.read_vram(0x2400) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2400: " << static_cast<int>(ppu.read_vram(0x2400)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x3800,56);

    if(ppu.read_vram(0x2800) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2800: " << static_cast<int>(ppu.read_vram(0x2800)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }

    ppu.write_vram(0x3C00,78);

    if(ppu.read_vram(0x2C00) == 78){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2C00: " << static_cast<int>(ppu.read_vram(0x2C00)) << std::endl;
        std::cout << "EXPECTED: " << 78 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2EFF,11);
    ppu.write_vram(0x2EFE,22);

    if(ppu.read_vram(0x3EFF) == 11){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3EFF: " << static_cast<int>(ppu.read_vram(0x3EFF)) << std::endl;
        std::cout << "EXPECTED: " << 11 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_vram(0x3EFE) == 22){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3EFE: " << static_cast<int>(ppu.read_vram(0x3EFE)) << std::endl;
        std::cout << "EXPECTED: " << 22 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x3EFF,33);

    if(ppu.read_vram(0x3EFF) == 33){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 3EFF: " << static_cast<int>(ppu.read_vram(0x3EFF)) << std::endl;
        std::cout << "EXPECTED: " << 33 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x3EFE,44);
    
    if(ppu.read_vram(0x3EFE) == 44){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3EFE: " << static_cast<int>(ppu.read_vram(0x3EFE)) << std::endl;
        std::cout << "EXPECTED: " << 44 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2EFF,12);

    if(ppu.read_vram(0x3EFF) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x3EFF: " << static_cast<int>(ppu.read_vram(0x3EFF)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_vram(0x3F00,34);

    if(ppu.read_vram(0x2F00) == 0){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2F00: " << static_cast<int>(ppu.read_vram(0x2F00)) << std::endl;
        std::cout << "EXPECTED: " << 0 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "PPU PALLETE RAM CORRECTNESS TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.write_pal_ram(0x3F00,12);

    if(ppu.read_pal_ram(0x3F00) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F01,34);

    if(ppu.read_pal_ram(0x3F01) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F01: " << static_cast<int>(ppu.read_pal_ram(0x3F01)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F1F,56);

    if(ppu.read_pal_ram(0x3F1F) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F1F: " << static_cast<int>(ppu.read_pal_ram(0x3F1F)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.write_pal_ram(0x3F00,12);
    
    if(ppu.read_pal_ram(0x3F10) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F10: " << static_cast<int>(ppu.read_pal_ram(0x3F10)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F10,34);

    if(ppu.read_pal_ram(0x3F00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PPU PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.write_pal_ram(0x3F04,12);

    if(ppu.read_pal_ram(0x3F14) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F14: " << static_cast<int>(ppu.read_pal_ram(0x3F14)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F14,34);

    if(ppu.read_pal_ram(0x3F04) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F04: " << static_cast<int>(ppu.read_pal_ram(0x3F04)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F08,56);

    if(ppu.read_pal_ram(0x3F18) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F18: " << static_cast<int>(ppu.read_pal_ram(0x3F18)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F18,42);

    if(ppu.read_pal_ram(0x3F08) == 42){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F08: " << static_cast<int>(ppu.read_pal_ram(0x3F08)) << std::endl;
        std::cout << "EXPECTED: " << 42 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F0C,55);

    if(ppu.read_pal_ram(0x3F1C) == 55){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F1C: " << static_cast<int>(ppu.read_pal_ram(0x3F1C)) << std::endl;
        std::cout << "EXPECTED: " << 55 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F1C,21);

    if(ppu.read_pal_ram(0x3F0C) == 21){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F0C: " << static_cast<int>(ppu.read_pal_ram(0x3F0C)) << std::endl;
        std::cout << "EXPECTED: " << 21 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.write_pal_ram(0x3F00,12);

    if(ppu.read_pal_ram(0x3F20) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F20: " << static_cast<int>(ppu.read_pal_ram(0x3F20)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_pal_ram(0x3F40) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F40: " << static_cast<int>(ppu.read_pal_ram(0x3F40)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_pal_ram(0x3F80) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F80: " << static_cast<int>(ppu.read_pal_ram(0x3F80)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_pal_ram(0x3FC0) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3FC0: " << static_cast<int>(ppu.read_pal_ram(0x3FC0)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F01,34);

    if(ppu.read_pal_ram(0x3F21) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F01: " << static_cast<int>(ppu.read_pal_ram(0x3F21)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F1F,34);

    if(ppu.read_pal_ram(0x3FFF) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3FFF: " << static_cast<int>(ppu.read_pal_ram(0x3FFF)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F20,42);

    if(ppu.read_pal_ram(0x3F00) == 42){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 42 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.write_pal_ram(0x3F00,12);

    if(ppu.read_pal_ram(0x3F00) == 12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F1F,34);

    if(ppu.read_pal_ram(0x3F1F) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F1F: " << static_cast<int>(ppu.read_pal_ram(0x3F1F)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F20,56);

    if(ppu.read_pal_ram(0x3F20) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F20: " << static_cast<int>(ppu.read_pal_ram(0x3F20)) <<std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3FFF,42);

    if(ppu.read_pal_ram(0x3F1F) == 42){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F20: " << static_cast<int>(ppu.read_pal_ram(0x3F1F)) << std::endl;
        std::cout << "EXPECTED: " << 42 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.write_vram(0x2F00,56);
    ppu.write_pal_ram(0x3F00,34);

    if(ppu.read_vram(0x2F00) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2F00: " << static_cast<int>(ppu.read_vram(0x2F00)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_pal_ram(0x3F00) == 34){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 34 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.write_pal_ram(0x3F00,42);

    if(ppu.read_vram(0x2F00) == 56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "VRAM @ 0x2F00" << static_cast<int>(ppu.read_vram(0x2F00)) << std::endl;
        std::cout << "EXPECTED: " << 56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.read_pal_ram(0x3F00) == 42){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL RAM @ 0x3F00: " << static_cast<int>(ppu.read_pal_ram(0x3F00)) << std::endl;
        std::cout << "EXPECTED: " << 42 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BACKGROUND PATTERN FETCHING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(5);
    ppu.set_v(0x5000);

    ppu.write_tile_buffer(0,0x2A);

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x02A5,0xA5);
    
    ppu.tick();

    if(ppu.get_pattern_low() == 0xA5){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0xA5 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x10);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(5);
    ppu.set_v(0);

    ppu.write_tile_buffer(0,0x2A);

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x12A0,0x5A);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x5A){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTREN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x5A << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(7);
    ppu.set_v(0);

    ppu.write_tile_buffer(0,0x2A);

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x02A8,0xC3);

    ppu.tick();

    if(ppu.get_pattern_high() == 0xC3){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0xC3 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x10);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(7);
    ppu.set_v(0);

    ppu.write_tile_buffer(0,0x2A);

    rom.set_CHR(0);

    rom.get_mapper_info().write_CHR(0x12A8,0x96);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x96){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x96 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_ctrl(0);

    ppu.write_tile_buffer(0,0x2A);

    ppu.set_dot_count(5);
    ppu.set_v(0);

    rom.get_mapper_info().write_CHR(0x02A0,0x10);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x10){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x10 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x1000);

    rom.get_mapper_info().write_CHR(0x02A1,0x11);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x11){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x11 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x2000);

    rom.get_mapper_info().write_CHR(0x02A2,0x12);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x12){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x12 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x3000);

    rom.get_mapper_info().write_CHR(0x02A3,0x13);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x13){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x13 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x4000);

    rom.get_mapper_info().write_CHR(0x02A4,0x14);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x14){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x14 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x5000);

    rom.get_mapper_info().write_CHR(0x02A5,0x15);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x15){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x15 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_dot_count(5);
    ppu.set_v(0x6000);

    rom.get_mapper_info().write_CHR(0x02A6,0x16);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x16){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x16 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }
    
    ppu.set_dot_count(5);
    ppu.set_v(0x7000);

    rom.get_mapper_info().write_CHR(0x02A7,0x17);

    ppu.tick();

    if(ppu.get_pattern_low() == 0x17){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN LOW: " << static_cast<int>(ppu.get_pattern_low()) << std::endl;
        std::cout << "EXPECTED: " << 0x17 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "PATTERN HIGH FINE Y EXTRACTION TESTS" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.write_tile_buffer(0,0x2A);

    std::cout << "TEST 1" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x0000);

    rom.get_mapper_info().write_CHR(0x02A8,0x20);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x20){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x20 << std::endl; 
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x1000);

    rom.get_mapper_info().write_CHR(0x02A9,0x21);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x21){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x21 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x2000);

    rom.get_mapper_info().write_CHR(0x02AA,0x22);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x22){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x22 << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x3000);

    rom.get_mapper_info().write_CHR(0x02AB,0x23);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x23){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x23 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x4000);

    rom.get_mapper_info().write_CHR(0x02AC,0x24);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x24){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x24 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x5000);

    rom.get_mapper_info().write_CHR(0x02AD,0x25);
    
    ppu.tick();

    if(ppu.get_pattern_high() == 0x25){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x25 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x6000);

    rom.get_mapper_info().write_CHR(0x02AE,0x26);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x26){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x26 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    ppu.set_dot_count(7);
    ppu.set_v(0x7000);

    rom.get_mapper_info().write_CHR(0x02AF,0x27);

    ppu.tick();

    if(ppu.get_pattern_high() == 0x27){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PATTERN HIGH: " << static_cast<int>(ppu.get_pattern_high()) << std::endl;
        std::cout << "EXPECTED: " << 0x27 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BACKGROUND ATTRIBUTE FETCHING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(3);
    
    ppu.set_v(0x0000);

    ppu.write_vram(0x23C0,0xE4);

    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xE4){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xE4 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(3);

    ppu.set_v(0x0004);

    ppu.write_vram(0x23C1,0xA5);

    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xA5){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xA5 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(3);

    ppu.set_v(0x0080);

    ppu.write_vram(0x23C8,0xB6);

    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xB6){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xB6 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_header(1);

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_dot_count(3);

    ppu.set_v(0x0400);

    ppu.write_vram(0x27C0,0x96);

    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0x96){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0x96 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0000);
    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_pal_state() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0002);

    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_pal_state() == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0040);

    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_pal_state() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0042);

    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_pal_state() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BACKGROUND ATTRIBUTE FETCHING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0000);
    ppu.write_vram(0x23C0,0x1B);

    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_v(0x0004);
    ppu.write_vram(0x23C1,0x4E);

    ppu.set_dot_count(11);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0x1B){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 0: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0x1B << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_attribute_buffer()[1] == 0x4E){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 1: " << static_cast<int>(ppu.get_attribute_buffer()[1]) << std::endl;
        std::cout << "EXPECTED: " << 0x4E << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0000);
    ppu.write_vram(0x23C0,0x1B);
    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_v(0x0004);
    ppu.write_vram(0x23C1,0x4E);
    ppu.set_dot_count(11);
    ppu.tick();

    ppu.set_v(0x0008);
    ppu.write_vram(0x23C2,0xB1);
    ppu.set_dot_count(19);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0x1B){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 0: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0x1B << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_attribute_buffer()[1] == 0x4E){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 1: " << static_cast<int>(ppu.get_attribute_buffer()[1]) << std::endl;
        std::cout << "EXPECTED: " << 0x4E << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_attribute_buffer()[2] == 0xB1){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 2: " << static_cast<int>(ppu.get_attribute_buffer()[2]) << std::endl;
        std::cout << "EXPECTED: " << 0xB1 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0);
    ppu.write_vram(0x23C0,0x1B);
    ppu.set_dot_count(3);
    ppu.tick();

    ppu.set_v(0x0004);
    ppu.write_vram(0x23C1,0x4E);
    ppu.set_dot_count(11);
    ppu.tick();

    ppu.set_v(0x0000);
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_pal_state() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    ppu.set_v(0x0004);
    ppu.set_dot_count(16);
    ppu.tick();

    if(ppu.get_pal_state() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0008);
    ppu.write_vram(0x23C2,0xB1);
    ppu.set_dot_count(19);
    ppu.tick();

    ppu.set_v(0x0008);
    ppu.set_dot_count(24);
    ppu.tick();

    if(ppu.get_pal_state() == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BACKGROUND ATTRIBUTE FETCHING TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0000);
    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xE4){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xE4 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x00){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x00 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0002);
    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xE4){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xE4 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x01){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x01 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0042);

    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xE4){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xE4 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_ctrl(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0040);
    ppu.write_vram(0x23C0,0xE4);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xE4){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xE4 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0100);

    ppu.write_vram(0x23D0,0xC3);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0xC3){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0xC3 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0x00);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0400);

    ppu.write_vram(0x27C0,0x56);

    ppu.set_dot_count(3);
    ppu.tick();
    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_attribute_buffer()[0] == 0x56){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE: " << static_cast<int>(ppu.get_attribute_buffer()[0]) << std::endl;
        std::cout << "EXPECTED: " << 0x56 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x02){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x02 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);
    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x0004);
    ppu.write_vram(0x23C1,0xB7);
    ppu.set_dot_count(11);
    ppu.tick();
    ppu.set_dot_count(16);
    ppu.tick();

    if(ppu.get_attribute_buffer()[1] == 0xB7){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "ATTRIBUTE 1: " << static_cast<int>(ppu.get_attribute_buffer()[1]) << std::endl;
        std::cout << "EXPECTED: " << 0xB7 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    if(ppu.get_pal_state() == 0x03){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "PAL STATE: " << static_cast<int>(ppu.get_pal_state()) << std::endl;
        std::cout << "EXPECTED: " << 0x03 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "BACKGROUND SCROLLING AND VRAM ADDRESS INCREMENT TESTS" << std::endl;
    std::cout << "TEST 1" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x0005);

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_v() == 0x0006){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0006 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 2" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x001F);

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_v() == 0x0400){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0400 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 3" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x041F);

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_v() == 0x0000){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0000 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 4" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x3000);

    ppu.set_dot_count(256);
    ppu.tick();

    if(ppu.get_v() == 0x4001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x4001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 5" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x7000);

    ppu.set_dot_count(256);
    ppu.tick();

    if(ppu.get_v() == 0x0021){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0021 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 6" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x73A0);

    ppu.set_dot_count(256);
    ppu.tick();

    if(ppu.get_v() == 0x0801){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0801 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 7" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x73E0);

    ppu.set_dot_count(256);
    ppu.tick();

    if(ppu.get_v() == 0x0001){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x0001 << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 8" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x00);
    ppu.set_scan_ln_count(0);
    ppu.set_v(0x001F);

    ppu.set_dot_count(8);
    ppu.tick();

    if(ppu.get_v() == 0x001F){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x001F << std::endl;
        std::cout << "FAIL" << std::endl;
    }

    std::cout << "TEST 9" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(0);

    ppu.set_v(0x73E2);
    ppu.set_t(0x0415);

    ppu.set_dot_count(257);
    ppu.tick();

    if(ppu.get_v() == 0x77F5){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x77F5 << std::endl;
        std::cout << "FAIL" << std::endl; 
    }

    std::cout << "TEST 10" << std::endl;
    nes.reset_state();
    bus.reset_state();
    rom.reset_cart();
    ppu.reset_state();

    rom.set_CHR(0);

    ppu.set_mask(0x08);
    ppu.set_scan_ln_count(261);

    ppu.set_v(0x0415);
    ppu.set_t(0x73A0);

    ppu.set_dot_count(280);
    ppu.tick();

    if(ppu.get_v() == 0x77B5){
        std::cout << "PASS" << std::endl;
    }
    else{
        std::cout << "V REGISTER: " << static_cast<int>(ppu.get_v()) << std::endl;
        std::cout << "EXPECTED: " << 0x77B5 << std::endl;
        std::cout << "FAIL" << std::endl;
    }
    return 0;
}
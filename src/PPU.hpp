#ifndef PPU_H
#define PPU_H
#include <array>
#include <bitset>
// references:
// https://www.nesdev.org/wiki/PPU_registers
class PPU{
    private:
        // registers:
        // control register at address 0x2000
        uint8_t ctrl;
        // render register at address 0x2001
        uint8_t mask;
        // status register at address 0x2002
        uint8_t status;
        // OAM address at address 0x2003
        uint8_t oam_addr;
        // OAM data at address 0x2004
        uint8_t oam_data;
        // current VRAM address at addresses 0x2006/0x2007
        uint16_t v;
        // temp VRAM address at addresses 0x2005/0x2006
        uint16_t t;
        // horizontal scroll at address 0x2005
        uint8_t fine_x;
        // VRAM data
        uint8_t vram_data;
        // background pattern registers
        // pattern low
        uint8_t pattern_low;
        // pattern high
        uint8_t pattern_high;
        // sprite pattern registers
        // sprite pattern low
        std::array<uint8_t,8> sprite_pattern_low;
        // sprite pattern high
        std::array<uint8_t,8> sprite_pattern_high;
        // pattern low shift register
        uint16_t low_shift;
        // pattern high shift register
        uint16_t high_shift;
        // pallet state register
        uint8_t pal_state;
        // RAM
        // name table memory 2KiB
        std::array<uint8_t,2048> vram;
        // 32B pallet RAM
        std::array<uint8_t,32> pal_ram;
        // 256B of sprite RAM
        std::array<uint8_t,256> oam_ram;
        // secondary oam for sprite data
        std::array<uint8_t,32> sprite_oam;
        // store the original sprite oam index
        std::array<uint8_t,8> original_oam_index;
        // 32B tile buffer
        std::array<uint8_t,32> tile_buffer;
        // 32B attribute buffer
        std::array<uint8_t,32> attribute_buffer;
        // Frame buffer
        std::array<std::array<uint8_t,256>,240> frame_buffer;
        // scanline counter
        int scan_ln_count;
        // cycle count
        int cycle_count;
        // dot count
        int dot_count;
        // boolean flags
        bool v_blank, nmi, nmi_output, sprite_overflow, sprite_0_hit, write_toggle;
        // link PPU to bus
        class BUS *bus;
        // sprite evaluation members
        // current primary index of oam_ram
        uint8_t sprite_eval_index;
        // current byte within sprite oam ram @ sprite eval index
        uint8_t sprite_eval_byte;
        // current write position in secondary oam (sprite_oam)
        uint8_t sprite_eval_2nd_oam_addr;
        // number of sprites selected (max 8)
        uint8_t sprite_eval_count;
        // holds the byte read from oam_ram
        uint8_t sprite_eval_oam_data;
        // tracks progress of copying a selected sprites's remaining bytes
        uint8_t sprite_eval_copy_progress;

    public:
        // constructor:
        PPU(class BUS *bus); 
        // advance cycle
        void tick();

        // getters
        uint8_t get_ctrl();
        uint8_t get_mask();
        uint8_t get_status();
        uint8_t get_oam_adrr();
        uint8_t get_oam_data();
        uint16_t get_v();
        uint16_t get_t();
        uint8_t get_fine_x();
        uint8_t get_vram_data();
        bool get_write_toggle();
        bool get_nmi();
        bool get_sprite_overflow();
        bool get_v_blank();
        bool get_sprite_0_hit();
        bool get_nmi_output();
        int get_scan_ln_count();
        int get_dot_count();
        const std::array<uint8_t,32> & get_tile_buffer();
        const std::array<uint8_t,32> & get_attribute_buffer();
        uint8_t get_pattern_low();
        uint8_t get_pattern_high();
        uint16_t get_low_shift();
        uint16_t get_high_shift();
        const std::array<std::array<uint8_t,256>,240>& get_frame_buffer();
        uint8_t get_pal_state();
        const std::array<uint8_t,32> & get_sprite_oam();
        const std::array<uint8_t,8> & get_sprite_pattern_low();
        const std::array<uint8_t,8> & get_sprite_pattern_high();
        const std::array<uint8_t,8> & get_original_oam_index();

        // setters
        void set_ctrl(uint8_t value);
        void set_mask(uint8_t value);
        void set_status(uint8_t value);
        void set_oam_addr(uint8_t value);
        void set_oam_data(uint8_t value);
        void set_v(uint16_t value);
        void set_t(uint16_t value);
        void set_fine_x(uint8_t value);
        void set_vram_data(uint8_t value);
        void set_cycle_count(int value);
        void set_scan_ln_count(int value);
        void set_dot_count(int value);
        void set_nmi_output(bool value);
        void set_pattern_low(uint8_t value);
        void set_pattern_high(uint8_t value);
        void set_low_shift(uint16_t value);
        void set_high_shift(uint16_t value);
        void set_pal_state(uint8_t value);

        // clears
        void clear_v_blank();
        void clear_write_toggle();
        void clear_nmi();
        void clear_nmi_output();
        void clear_sprite_overflow();
        void clear_sprite_0_hit();

        // updates
        void update_oam_addr();
        void update_write_toggle();
        void update_nmi();
        void update_nmi_output();
        void update_sprite_overflow();
        void update_sprite_0_hit();
        void update_v_blank();

        // writes to RAM
        void write_vram(uint16_t address, uint8_t value);
        void write_pal_ram(uint16_t address, uint8_t value);
        void write_oam_ram(uint8_t address, uint8_t value);
        void write_sprite_oam(uint8_t address, uint8_t value);

        // reads to RAM
        uint8_t read_vram(uint16_t address);
        uint8_t read_pal_ram(uint16_t address);
        uint8_t read_oam_ram(uint8_t address);

        // horizontal flip:
        void horizontal_flip(uint8_t &value);

        // DEBUG FUNCTIONS
        void clear_tile_buffer();
        void clear_attribute_buffer();
        void clear_frame_buffer();
        void write_tile_buffer(uint8_t addr, uint8_t val);
        void write_attribute_buffer(uint8_t addr, uint8_t val);
        void set_oam_ram(uint8_t value);
        void clear_sprite_patterns();
        void clear_sprite_oam();
        void write_sprite_pattern_low(uint8_t addr, uint8_t val);
        void write_sprite_pattern_high(uint8_t addr, uint8_t val);
        void write_frame_buffer(uint16_t y, uint16_t x, uint8_t val);
        void set_sprite_patterns(uint8_t val);
        void clear_pal_ram();
        void clear_vram();
        void reset_state();

        // DEBUG READS AND WRITES:
        void db_write_vram(uint16_t address, uint8_t value);
        void db_write_pal_ram(uint16_t address, uint8_t value);
        uint8_t db_read_vram(uint16_t address);
        uint8_t db_read_pal_ram(uint16_t address);
};
#endif
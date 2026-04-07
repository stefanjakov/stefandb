#ifndef PAGE_HPP
#define PAGE_HPP

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

struct ItemIdData
{
    uint16_t lp_off;
    uint16_t lp_len;
};

class Page
{
    static constexpr size_t PAGE_SIZE          = 8192;

    static constexpr size_t OFFSET_PD_LOWER    = 0;
    static constexpr size_t OFFSET_PD_UPPER    = 2;
    static constexpr size_t OFFSET_PD_SPECIAL  = 4;

    static constexpr size_t HEADER_SIZE        = 6;
    static constexpr size_t SPECIAL_SPACE_SIZE = 16;

    std::byte               _data[PAGE_SIZE];

    // helper funcs
    void _write_uint16(size_t off, uint16_t val)
    {
        std::memcpy(_data + off, &val, sizeof(uint16_t));
    }

    uint16_t _read_uint16(size_t off) const
    {
        uint16_t val;
        std::memcpy(&val, _data + off, sizeof(uint16_t));
        return val;
    }

    void _init_header()
    {
        _write_uint16(OFFSET_PD_LOWER, HEADER_SIZE);
        _write_uint16(OFFSET_PD_UPPER, PAGE_SIZE - SPECIAL_SPACE_SIZE);
        _write_uint16(OFFSET_PD_SPECIAL, PAGE_SIZE - SPECIAL_SPACE_SIZE);
    }

    uint16_t _find_slot_pos()
    {
        uint16_t pd_lower  = get_pd_lower();
        size_t   slot_size = sizeof(ItemIdData);
        size_t   slot_count =
            (static_cast<size_t>(pd_lower) - HEADER_SIZE) / slot_size;

        for (size_t i = 0; i < slot_count; ++i)
        {
            size_t   off    = HEADER_SIZE + i * slot_size;
            uint16_t lp_len = _read_uint16(off + 2);
            if (lp_len == 0)
                return off;
        }

        return pd_lower;
    }

    void _allocate_to_slot_arr(uint16_t pd_lower)
    {
        pd_lower += sizeof(ItemIdData);
        _write_uint16(OFFSET_PD_LOWER, pd_lower);
    }

    void _create_new_slot(uint16_t destination, uint16_t lp_off,
                          uint16_t lp_len)
    {
        _write_uint16(destination, lp_off);
        _write_uint16(destination + 2, lp_len);
    }

    bool _add_to_slot_arr(uint16_t lp_off, uint16_t lp_len)
    {
        uint16_t pd_lower  = get_pd_lower();
        uint16_t pd_upper  = get_pd_upper();
        uint16_t off       = _find_slot_pos();
        size_t   slot_size = sizeof(ItemIdData);

        if (pd_upper < pd_lower + lp_len)
        {
            return false;
        }

        if (off == pd_lower)
        {
            if (pd_upper < pd_lower + lp_len + slot_size)
            {
                return false;
            }
            _allocate_to_slot_arr(pd_lower);
        }

        _create_new_slot(off, lp_off, lp_len);

        return true;
    }

  public:
    Page()
    {
        _init_header();
    }

    uint16_t get_pd_lower() const
    {
        return _read_uint16(OFFSET_PD_LOWER);
    }

    uint16_t get_pd_upper() const
    {
        return _read_uint16(OFFSET_PD_UPPER);
    }

    uint16_t get_pd_special() const
    {
        return _read_uint16(OFFSET_PD_SPECIAL);
    }

    bool add_record(std::byte *input, size_t input_len)
    {
        // TODO: way better error handling
        if (input == nullptr || input_len == 0)
        {
            return false;
        }

        uint16_t pd_upper     = get_pd_upper();
        uint16_t new_pd_upper = pd_upper - input_len;

        if (!_add_to_slot_arr(new_pd_upper, input_len))
        {
            return false;
        }

        _write_uint16(OFFSET_PD_UPPER, new_pd_upper);
        std::memcpy(_data + new_pd_upper, input, input_len);

        return true;
    }

    std::pair<const std::byte *, uint16_t> get_record(size_t slot_idx) const
    {
        uint16_t pd_lower  = get_pd_lower();
        size_t   slot_size = sizeof(ItemIdData);
        size_t   slot_count =
            (static_cast<size_t>(pd_lower) - HEADER_SIZE) / slot_size;

        // checking if invalid slot
        if (slot_idx >= slot_count)
        {
            return {nullptr, 0};
        }

        uint16_t lp_off =
            _read_uint16(HEADER_SIZE + (sizeof(ItemIdData) * slot_idx));
        uint16_t lp_len =
            _read_uint16(HEADER_SIZE + (sizeof(ItemIdData) * slot_idx) + 2);

        if (lp_len == 0)
        {
            return {nullptr, 0};
        }

        return {_data + lp_off, lp_len};
    }
    // delete record
};

#endif // PAGE_HPP

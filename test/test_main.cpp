#include "../src/page.h"
#include <gtest/gtest.h>

bool BytesEqual(const std::byte *a, const std::byte *b, size_t len)
{
    return std::memcmp(a, b, len) == 0;
}

TEST(PageTest, BasicInsertAndRead)
{
    Page      p;

    std::byte record[] = {std::byte{0x01}, std::byte{0x02}, std::byte{0x03}};

    ASSERT_TRUE(p.add_record(record, sizeof(record)));

    auto [data, len] = p.get_record(0);

    ASSERT_NE(data, nullptr);
    ASSERT_EQ(len, sizeof(record));
    ASSERT_TRUE(BytesEqual(data, record, len));
}

TEST(PageTest, MultipleInserts)
{
    Page      p;

    std::byte r1[] = {std::byte{0x01}, std::byte{0x02}};
    std::byte r2[] = {std::byte{0x03}, std::byte{0x04}, std::byte{0x05}};

    ASSERT_TRUE(p.add_record(r1, sizeof(r1)));
    ASSERT_TRUE(p.add_record(r2, sizeof(r2)));

    auto [d1, l1] = p.get_record(0);
    auto [d2, l2] = p.get_record(1);

    ASSERT_TRUE(BytesEqual(d1, r1, l1));
    ASSERT_TRUE(BytesEqual(d2, r2, l2));
}

TEST(PageTest, InvalidInputs)
{
    Page      p;

    std::byte record[] = {std::byte{0x01}};

    ASSERT_FALSE(p.add_record(nullptr, sizeof(record)));
    ASSERT_FALSE(p.add_record(record, 0));
}

TEST(PageTest, InvalidSlotAccess)
{
    Page      p;

    std::byte record[] = {std::byte{0x01}};
    ASSERT_TRUE(p.add_record(record, sizeof(record)));

    auto [data, len] = p.get_record(999);

    ASSERT_EQ(data, nullptr);
    ASSERT_EQ(len, 0);
}

TEST(PageTest, FillPageUntilFull)
{
    Page      p;

    std::byte record[100]; // moderate size
    std::memset(record, 0xAB, sizeof(record));

    int count = 0;

    while (p.add_record(record, sizeof(record)))
    {
        count++;
    }

    ASSERT_GT(count, 0);

    for (int i = 0; i < count; i++)
    {
        auto [data, len] = p.get_record(i);
        ASSERT_NE(data, nullptr);
        ASSERT_EQ(len, sizeof(record));
        ASSERT_TRUE(BytesEqual(data, record, len));
    }
}

TEST(PageTest, ExactFit)
{
    Page                   p;

    uint16_t               pd_lower    = p.get_pd_lower();
    uint16_t               pd_upper    = p.get_pd_upper();

    size_t                 slot_size   = sizeof(ItemIdData);

    size_t                 free_space  = pd_upper - pd_lower;

    size_t                 record_size = free_space - slot_size;

    std::vector<std::byte> record(record_size, std::byte{0xCD});

    ASSERT_TRUE(p.add_record(record.data(), record.size()));

    std::byte extra = std::byte{0x01};
    ASSERT_FALSE(p.add_record(&extra, 1));
}

TEST(PageTest, SmallRecordsStress)
{
    Page      p;

    std::byte record[] = {std::byte{0xFF}};

    int       count    = 0;

    while (p.add_record(record, sizeof(record)))
    {
        count++;
    }

    ASSERT_GT(count, 0);

    for (int i = 0; i < count; i++)
    {
        auto [data, len] = p.get_record(i);
        ASSERT_NE(data, nullptr);
        ASSERT_EQ(len, sizeof(record));
        ASSERT_EQ(data[0], std::byte{0xFF});
    }
}

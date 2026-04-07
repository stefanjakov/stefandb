#include "../src/page.h"
#include <gtest/gtest.h>

TEST(PageTest, TestingInit)
{
    Page p;
    ASSERT_EQ(p.get_pd_lower(), 6);
    ASSERT_EQ(p.get_pd_upper(), 8192 - 16);
    ASSERT_EQ(p.get_pd_special(), 8192 - 16);
}

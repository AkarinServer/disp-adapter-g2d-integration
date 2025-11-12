/*
 * drivers/char/sun4i_g2d/g2d_d1.c
 * 
 * D1 适配版本的 G2D 时钟和初始化代码
 * 使用设备树时钟 API，替代旧的 mach/clock.h
 *
 * Based on:
 * - Allwinner official G2D driver
 * - V4L2 G2D driver (sunxi-g2d-v4l2)
 */

#include <linux/module.h>
#include <linux/clk.h>
#include <linux/reset.h>
#include <linux/device.h>
#include <linux/of_clk.h>
#include "g2d_driver_i.h"

/* 使用 g2d_driver_i.h 中定义的 ERR, WARNING, INFO 宏 */

/* D1 适配：使用设备树时钟 */
struct g2d_clocks {
	struct clk *bus_clk;   /* 总线时钟 */
	struct clk *mod_clk;   /* 模块时钟 */
	struct clk *ram_clk;   /* RAM 时钟（可选） */
	struct reset_control *rstc;  /* 复位控制（可选） */
};

static struct g2d_clocks g2d_clks;
static bool g2d_clocks_initialized = false;

/* D1 适配：从设备树获取时钟 */
int g2d_openclk_dt(struct device *dev)
{
	int ret;

	if (g2d_clocks_initialized) {
		WARNING("G2D clocks already initialized\n");
		return 0;
	}

	/* 获取总线时钟 - 优先使用正确的时钟名称 "bus-g2d" */
	g2d_clks.bus_clk = devm_clk_get(dev, "bus-g2d");
	if (IS_ERR(g2d_clks.bus_clk)) {
		WARNING("Failed to get 'bus-g2d' clock, trying alternatives\n");
		/* 尝试其他可能的名称 */
		g2d_clks.bus_clk = devm_clk_get(dev, "bus");
		if (IS_ERR(g2d_clks.bus_clk)) {
			g2d_clks.bus_clk = devm_clk_get(dev, "ahb-g2d");
			if (IS_ERR(g2d_clks.bus_clk)) {
				g2d_clks.bus_clk = devm_clk_get(dev, "ahb");
			}
			if (IS_ERR(g2d_clks.bus_clk)) {
				/* 最后尝试按索引获取 */
				g2d_clks.bus_clk = of_clk_get(dev->of_node, 0);
				if (IS_ERR(g2d_clks.bus_clk)) {
					ERR("Failed to get bus clock (all methods failed, error: %ld)\n", PTR_ERR(g2d_clks.bus_clk));
					return PTR_ERR(g2d_clks.bus_clk);
				}
			}
			INFO("Got bus clock by alternative method\n");
		}
	} else {
		INFO("Got bus clock 'bus-g2d'\n");
	}

	/* 获取模块时钟 - 优先使用正确的时钟名称 "g2d" */
	g2d_clks.mod_clk = devm_clk_get(dev, "g2d");
	if (IS_ERR(g2d_clks.mod_clk)) {
		WARNING("Failed to get 'g2d' clock, trying alternatives\n");
		/* 尝试其他可能的名称 */
		g2d_clks.mod_clk = devm_clk_get(dev, "mod");
		if (IS_ERR(g2d_clks.mod_clk)) {
			g2d_clks.mod_clk = devm_clk_get(dev, "mod-g2d");
			if (IS_ERR(g2d_clks.mod_clk)) {
				g2d_clks.mod_clk = devm_clk_get(dev, "de-mix");
			}
			if (IS_ERR(g2d_clks.mod_clk)) {
				/* 最后尝试按索引获取 */
				g2d_clks.mod_clk = of_clk_get(dev->of_node, 1);
				if (IS_ERR(g2d_clks.mod_clk)) {
					ERR("Failed to get mod clock (all methods failed, error: %ld)\n", PTR_ERR(g2d_clks.mod_clk));
					return PTR_ERR(g2d_clks.mod_clk);
				}
			}
			INFO("Got mod clock by alternative method\n");
		}
	} else {
		INFO("Got mod clock 'g2d'\n");
	}

	/* 尝试获取 RAM 时钟（可选） */
	g2d_clks.ram_clk = devm_clk_get(dev, "ram");
	if (IS_ERR(g2d_clks.ram_clk)) {
		WARNING("RAM clock not available, continuing without it\n");
		g2d_clks.ram_clk = NULL;
	}

	/* 尝试获取复位控制（可选） */
	g2d_clks.rstc = devm_reset_control_get_optional(dev, NULL);
	if (IS_ERR(g2d_clks.rstc)) {
		WARNING("Reset control not available\n");
		g2d_clks.rstc = NULL;
	}

	/* 释放复位（如果存在） */
	if (g2d_clks.rstc) {
		ret = reset_control_deassert(g2d_clks.rstc);
		if (ret) {
			WARNING("Failed to deassert reset\n");
		}
	}

	/* 设置模块时钟频率（参考 V4L2 驱动使用 300MHz） */
	ret = clk_set_rate(g2d_clks.mod_clk, 300000000);
	if (ret) {
		WARNING("Failed to set mod clock rate to 300MHz, using default\n");
		/* 继续执行，使用默认频率 */
	}

	g2d_clocks_initialized = true;
	INFO("G2D clocks initialized successfully\n");
	return 0;
}

int g2d_closeclk_dt(void)
{
	if (!g2d_clocks_initialized)
		return 0;

	if (g2d_clks.rstc) {
		reset_control_assert(g2d_clks.rstc);
	}

	/* 时钟使用 devm_clk_get，会自动释放 */
	g2d_clocks_initialized = false;
	return 0;
}

int g2d_clk_on_dt(void)
{
	int ret;

	if (!g2d_clocks_initialized) {
		ERR("G2D clocks not initialized\n");
		return -EINVAL;
	}

	ret = clk_prepare_enable(g2d_clks.bus_clk);
	if (ret) {
		ERR("Failed to enable bus clock\n");
		return ret;
	}

	ret = clk_prepare_enable(g2d_clks.mod_clk);
	if (ret) {
		ERR("Failed to enable mod clock\n");
		clk_disable_unprepare(g2d_clks.bus_clk);
		return ret;
	}

	if (g2d_clks.ram_clk) {
		ret = clk_prepare_enable(g2d_clks.ram_clk);
		if (ret) {
			WARNING("Failed to enable ram clock\n");
			/* 继续执行，RAM 时钟可能不是必需的 */
		}
	}

	return 0;
}

int g2d_clk_off_dt(void)
{
	if (!g2d_clocks_initialized)
		return 0;

	if (g2d_clks.ram_clk)
		clk_disable_unprepare(g2d_clks.ram_clk);

	clk_disable_unprepare(g2d_clks.mod_clk);
	clk_disable_unprepare(g2d_clks.bus_clk);

	return 0;
}

/* 注意：这些函数使用 devm_* API，资源会在设备释放时自动清理 */


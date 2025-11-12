#
# Makefile for the kernel mixer device drivers.
#

obj-$(CONFIG_SUN4I_G2D) 	+= g2d_23.o

# D1 适配：添加 D1 特定的时钟代码
# 如果编译失败，可以注释掉 g2d_d1.o，使用原始的 g2d.c
g2d_23-objs	:= g2d_driver.o g2d.o g2d_bsp.o g2d_d1.o 

# Ereader

![](assets/3d.png)

Ultra-low powered ereader that is powered by an stm32u073 and an eink screen. With a 3Ah battery, together with its power-optimized circuit it is projected to have 4+ months of battery life

There's a 32.768kHz crystal for the RTC, so you can sleep for hours and still wake up with minimal power change. It has integrated power switching mosfets too, ensuring true minimal power consumtion during sleep.

![](assets/schem.png)

# Specs
- STM32U073 USB Crystalless
    - Arm Cortex-M0+ @ 56MHz
    - 64KB Flash, 40KB SRAM
    - USB full speed, crystal-less
    - 12bit ADC, comparators, op-amp, LCD controller
- 3Ah LiPo
- Integrated charging circuit
- SD Card & USB uploading
- Touch controls and button controls
- On-demand power switching
- Thin 3d-printed case

![](assets/pcb.png)

# Case

![](assets/cad.png)

A simple 3D printable case is provided. The design is mainly for minimlistic and followes the common ereader design pricncipals. It is made to be easily held with one hand, and be comfortable to grip.

It might recieve a metalic case in the future.

# Firmware

Full firmware is under the firmware folder. It can be compiled with standard arm gcc toolchain, while passing in the linker script.

# Hardware

KiCad files are in hardware/, production files are in hardware/production/. CAD files are under cad/

# BOM

| Item | Price | Link |
| - | - | - |
| PCB & PCBA | 209.70$ | https://cart.jlcpcb.com/quote |
| Eink Screen | 50.23$ | https://www.good-display.com/product/483.html |
| LiPo 307010 | 31$ | https://de.aliexpress.com/item/1005012277397079.html |
| Case | 0.5$ | Home |
| Total | 290.93$ | - |



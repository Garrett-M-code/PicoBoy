# PicoBoy
### A Raspberry Pi Pico based GameBoy Rebuild.
![ ](https://img.shields.io/badge/_-Active-brightgreen?style=for-the-badge&logo=github)


This project originally started back in Fall or 2024. I was standing in line at a store where I noticed one of those "500-in-1" consoles. My original plan was to reverse engineer one of those consoles. After a bit more research... and ~2 years... we landed here. 

This project uses a Raspberry Pi Pico (RP2040) to do both NES and GB/GBC emulation. If you would like to rebuild this project yourself, feel free to use whatever microcontroller you have on hand. The project was designed to be as portable as possible, only requiring the inc/hal and src/hal to be written per your boards communication interfaces. Likewise, if you come upon any issues feel free to let me know, or modify the code yourself. This project is licensed under GPL v3.

I set out on this project with the goal of using no custom libraries or pre-written code. Instead, relying on the Pico's C SDK and documentation online. Likewise, as this was intended to be a learning project, no AI code was used.

The parts can be found in the table below, as well as links to where I got them from (or similar). I suggest you look around to find the best deal for compatible parts. Likewise I make **NO*** commission off of these links. Enjoy!

| Part | Link |
| ---- | ---- |
| Raspberry Pi Pico | https://www.amazon.com/Raspberry-Pi-Pico-Development-Integrated/dp/B0BDLHMQ9C/ref=sr_1_1?sr=8-1 |
| ILI9341 2.8" 320x240 SPI Screen | https://www.amazon.com/DIANN-ILI9341-Display-320x240-Screen/dp/B0BNQBKFCT/ref=sr_1_2?sr=8-2 |
| Micro SD Card Reader | https://www.amazon.com/dp/B0989SM146 |
| MAX9857A I2S Amplifier | https://www.amazon.com/dp/B0912CWB7Z |
| 1W 8Ohm Speaker | https://www.amazon.com/Full-Range-Advertising-JST-PH2-54mm-2-Interface-Electronic/dp/B0D7S8FFKY/ref=sr_1_1?sr=8-1 |
| TRRS 3.5mm Headphone Jack | https://www.amazon.com/dp/B08SLPBLZ2 |
| TP4056 USB-C Lithium Battery Charger | https://www.amazon.com/dp/B07PKND8KG?ref=ppx_yo2ov_dt_b_fed_asin_title |
| 3.7v 2000mah Li-ion Battery | https://www.amazon.com/dp/B08214DJLJ |
| Tactile Push Buttons | https://www.amazon.com/dp/B00R17XUFC |
| 100k Trim Potentiometer | https://www.amazon.com/a13082300ux1503-Trimpot-Variable-Resistor-Potentiometer/dp/B00GMOICOY/ref=sr_1_6_mod_primary_new?sbo=RZvfv%2F%2FHxDF%2BO5021pAnSA%3D%3D&sr=8-6 |

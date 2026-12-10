---
title: "Eink reader"
github: "https://github.com/cyao1234/ereader"
description: "Ultra-low powered ereader that is powered by an stm32u073 and an eink screen"
created_at: "2026-11-23"
total_time: "44h 24m"
---

# November 23, 2026: Drew version 1 of the schem

![](https://fabricate.hackclub-assets.com/1ea20433dcfc1a43a7ba511eb1b76ea6b506a3e56ec035d399152ff3b9555628/image-png/image.png)

Forgot to journal - work from today and yesterday.

Drew the schem. stm32 as main mcu. I'm gonna use an eink with touch - the eink circuit matched for the screen. SD and eink both got pwr switches, 

![](https://fabricate.hackclub-assets.com/ade4ac0da30b1dfe458628d8503fcfad9dcdc32736c9525ee33d2816fc964ef5/image-png/image.png)

Caps n res for inrush control.

![](https://fabricate.hackclub-assets.com/93111ee27a707e06a2835bb142cfd6666142e432dc53a5f652f8727989a7781f/image-png/image.png)


Got a small pwr budget

![](https://fabricate.hackclub-assets.com/cabafe64f348ec98b59d813749f325033e7da914ee2d4d8388c4dd8186f948a3/image-png/image.png)

Custom footprint for ulp switch

![](https://fabricate.hackclub-assets.com/835b53f8449f0c212e154a8021b1e163d01d676011275b702e3d5b75cc5b2bf8/image-png/image.png)

And side switch

**Total time spent: 7h 24m**

# November 25, 2026: Started laying down PCB

![](https://fabricate.hackclub-assets.com/00a97c9d951883aaf41f7d42bcf3dc22cf274bd6f7ac096e1d8c61120dda8a87/image-png/image.png)

Started to lay down the foundations of the PCB. Grouped stuff by module and determined dimensions of the board.

Look at pic for more info. Just did natural routing

**Total time spent: 2h 30m**

# November 25, 2026: Redesigned outlines and placement

![](https://fabricate.hackclub-assets.com/2107bdc97b6e6e7956d637bc9d725fef7baac1324ba8945cacb47e308c322f88/image-png/image.png)

Redesigned outline 4 pcb. leaved ~10mm margin asymmetrical. 

![](https://fabricate.hackclub-assets.com/9254dd2fc80cb2c5801a95b153ac1b9163b6d0e1165f6e49e1ad4f1d698d132a/image-png/image.png)

calced dist to two flex conn, tcl going to have a fold. 

![](https://fabricate.hackclub-assets.com/f36db5e9b36ad766ce5009241235b1a0fe814ff8b547004b4128184b3f4df338/image-png/image.png)

Placed screen for the sm stf to have enough margins.


![](https://fabricate.hackclub-assets.com/72ef94dbfe02369f0e496ccf772dd59a8095b881c71c6775e8279c12728ee61d/image-png/image.png)


Partially routed n decoupled mcu

**Total time spent: 4h 30m**

# November 26, 2026: Routed most of the PCB

![](https://fabricate.hackclub-assets.com/69f176488cbd4748f014f5352b3c11b6415f8703e40b0c680b03c4a06992e727/image-png/image.png)

Routed most stuff out

![](https://fabricate.hackclub-assets.com/d6e6140937d348ec66468697cd9a228f8748fa9b4d4260fceef5bd99ee355e79/image-png/image.png)

Near optimal sol with min splits.

![](https://fabricate.hackclub-assets.com/4426d8c442f680b51f27c1a344f9d980b711a04814294b53f9c4d48f7450551b/image-png/image.png)

Pwr near gnd plane to keep integrity under traces

![](https://fabricate.hackclub-assets.com/df050e4fbf7294a6b74b8ca977e0eeff6b84e1e970aab9090b4a1ce0c024837f/image-png/image.png)


USB diff pairs done too
![](https://fabricate.hackclub-assets.com/a67a46a467d134431dcb7a55225157064191b212a0e053586bb78dea7f2fbeec/image-png/image.png)
2.54mm spaced debugging pins for pogo programmer

![](https://fabricate.hackclub-assets.com/3da234ae71ea3f47b67570619fa1801b47338fe2c6d8c9c9a0a9c4c04b4ce36e/image-png/image.png)
Continuous power routing

**Total time spent: 5h 18m**

# November 27, 2026: Finished PCB Routing

![](https://fabricate.hackclub-assets.com/942edeaadce2b44f784128a986a1d287ba5299e168526a756987c5404242c91a/image-png/image.png)

Finished PCB routing.

Placed out most stuff and left space for battery 
![](https://fabricate.hackclub-assets.com/bcfb68855bc3ffd50b1cb9a972e157b38e54bd0465b8c9fc965869efa5d55033/image-png/image.png)

pwr done too so thats that

![](https://fabricate.hackclub-assets.com/ee237d25bfff0a2ab1a971a7dba934b44795601774bf8e7e2ded31e0d47172bb/image-png/image.png)

added ress

![](https://fabricate.hackclub-assets.com/44112da3c55eb7ef5e47a8d523bad8e6c6ecbafa9e2f450bbe3b056ae3cd6a4f/image-png/image.png)

Updated schem see diff urs4 the diff

main opt pd n added pres

**Total time spent: 3h 24m**

# November 28, 2026: Imrpoved pcb

![](https://fabricate.hackclub-assets.com/d77225300d04fc8168384a3840e23aac4edcd759546371ced15b4cd36eb8cec7/image-png/image.png)

Updated button placement

![](https://fabricate.hackclub-assets.com/0d218061939d9246738931ba73611dbf3df53b8a0b96335eba27825dfa04d719/image-png/image.png)

stiched gnd vias

![](https://fabricate.hackclub-assets.com/433c8b0b1b0c717fbd6d0e01d47d9cc5742267e2281c427f0eb91e6b308ce702/image-png/image.png)


improved routing of pcb

![](https://fabricate.hackclub-assets.com/0ff719df10f52b370b09d84b882d0800824f34a7807a2e15aa6474926ec19eab/image-png/image.png)


Cleared dc errors too so everythign is good

![](https://fabricate.hackclub-assets.com/bd119893667fcccccf1ecde4aac768afd8395dfa48cf778161d59acaecf3a8b6/image-png/image.png)
also added in mounting holes.

![](https://fabricate.hackclub-assets.com/6443b94b30964fb446f70f66083eb28f2cb96ab915881abe308071c6d2f77d07/image-png/image.png)
cleaned up schem and updated pd table

**Total time spent: 5h 48m**

# November 29, 2026: started case

![](https://fabricate.hackclub-assets.com/48ee2bba78964daa9ad6bfdbd15bd362a7a52bba46704cbc99b7de34d4d27c8f/image-png/image.png)

Made 3d case

![](https://fabricate.hackclub-assets.com/fdbc83cd850bfda970ff3c984631feafa1889bdc3b1090b5f886527dbff4d773/image-png/image.png)

first fixed positions

![](https://fabricate.hackclub-assets.com/645e4b74f2cd47f1e5b7cf725f16b290a1f619d3834ee7ee436c369aeb05ef96/image-png/image.png)
![](https://fabricate.hackclub-assets.com/3c825dbd728b1be997d8536e2d9c23ba4d3ee6f28d6924f93dda8462b5571f38/image-png/image.png)

added holes into the case for all the ports and stuff

![](https://fabricate.hackclub-assets.com/b6ca3e0d6cc21de36c58b2b3cf90eb9f6541a8dca90086905c846d8c56dcf9dd/image-png/image.png)

also added a small top to cover the rest of the parts so they arent exposed

**Total time spent: 5h**

# November 30, 2026: Started firmware

![](https://fabricate.hackclub-assets.com/a29f0411a8cd9e1aff9194a600b8bd1dad5fc020c669af11933c9e9b60f9790f/image-png/image.png)

Generated code for the firmware for stm32

![](https://fabricate.hackclub-assets.com/b3113e697d8f517cd1c124d812f0936e04ae8c1269110c1bd719c9aff1a68dcf/image-png/image.png)

Customized link script a bit

![](https://fabricate.hackclub-assets.com/55b3122d79068ccc6a1ec292c7a72272c56e93bfb1a57fc7cdcda9f555246ca3/image-png/image.png)

Assigned IO pins with cubemx

![](https://fabricate.hackclub-assets.com/9b11808694ee90687d7a88e4b2ca042612f8ffe31ed4b4b1894bc0db646d49ed/image-png/image.png)

incl configuring settings for all peripherals

![](https://fabricate.hackclub-assets.com/473b05b463c696b6dfe652e913315092dc03b827aa09c7214fa511fb9c4806ec/image-png/image.png)

Set up clock tree for lowest power consumption

![](https://fabricate.hackclub-assets.com/0beb9defbc982995f2e362ebe335b8b47df98ed96797b79e4e37ea1898439cd8/image-png/image.png)

Flash and heap options also opted

![](https://fabricate.hackclub-assets.com/8811502fcd7f50e8655c3c6b046daf74dca706e8bf4d786551c146fb6722fa6a/image-png/image.png)
Configured low-power sleep modes for power optimization. Also optimized pin placements for hardware routing

![](https://fabricate.hackclub-assets.com/55b1c2ed14f8261e4def19a04b11d4f686e81c8d82c25aa3627000518b4c97ca/image-png/image.png)
Filled out BOM too. with esr, voltage current considerations and vderail calcs.

**Total time spent: 6h 48m**

# December 1, 2026: Finalize

![](https://fabricate.hackclub-assets.com/577388932d06bf05d1ecd842cb119aee91c8878399f26c226f17df90e1b7501b/image-png/image.png)
Fixed a couple bugs in the schematic

![](https://fabricate.hackclub-assets.com/4cad1bc57bd195ea9a64f0833cc59722ddea378bb1a4fad0ee9194160b6dc1de/image-png/image.png)
Final polish for PCB and implement bug fixes.

![](https://fabricate.hackclub-assets.com/c5073326f31b5af8d63ba67e1cfa27aac34757912f591e0964cea8077e84db8c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/ce466778cce6b2ff3194d20e6fd5303582718c912b8975e2b7963743050112ce/image-png/image.png)
Wrote bom and readme for the project. Also formatted repo structure. Now the proj is ready to be shipped

**Total time spent: 3h 30m**

# December 9, 2026: Added cart image

![](https://fabricate.hackclub-assets.com/cd2de7b93e4d82d4bfdd99e09e988c8ea2c90d8e863c4bb318d502e6933826e7/image-png/image.png)
Added cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart imageAdded cart image

**Total time spent: 6m**

# December 10, 2026: Bom to 2 qty

![](https://fabricate.hackclub-assets.com/08d8ef3b29ccbe68dd06517659aa88acd5a26b5dd27c28a2656a1859983d5af0/image-png/image.png)

Bom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qtyBom to 2 qty

**Total time spent: 6m**


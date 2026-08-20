## Sensor适配说明<a name="ZH-CN_TOPIC_0000001942824450"></a>

由于版本默认sensor为HY006-3814-0011，如需适配新sensor，主要涉及以下适配改动：

1. 修改sensor时钟，相关寄存器配置说明参考《Hi3516CV610 超高清智慧视觉 SoC 用户指南》的“3.2.4 CRG寄存器概览”小节（基址是 0x1101\_0000）。

   <a name="table20273135818548"></a>

   <table><thead align="left"><tr id="row1129035818547"><th class="cellrowborder" valign="top" width="15.310000000000002%" id="mcps1.1.4.1.1"><p id="p82901589543"><a name="p82901589543"></a><a name="p82901589543"></a>偏移地址</p>
   </th>
   <th class="cellrowborder" valign="top" width="29.59%" id="mcps1.1.4.1.2"><p id="p9290958125419"><a name="p9290958125419"></a><a name="p9290958125419"></a>名称</p>
   </th>
   <th class="cellrowborder" valign="top" width="55.1%" id="mcps1.1.4.1.3"><p id="p1229035811544"><a name="p1229035811544"></a><a name="p1229035811544"></a>描述</p>
   </th>
   </tr>
   </thead>
   <tbody><tr id="row42909582547"><td class="cellrowborder" valign="top" width="15.310000000000002%" headers="mcps1.1.4.1.1 "><p id="p1829018583543"><a name="p1829018583543"></a><a name="p1829018583543"></a>0x8440</p>
   </td>
   <td class="cellrowborder" valign="top" width="29.59%" headers="mcps1.1.4.1.2 "><p id="p1729075818546"><a name="p1729075818546"></a><a name="p1729075818546"></a>PERI_CRG8464</p>
   </td>
   <td class="cellrowborder" valign="top" width="55.1%" headers="mcps1.1.4.1.3 "><p id="p16290115820549"><a name="p16290115820549"></a><a name="p16290115820549"></a>SENSOR0时钟复位配置寄存器</p>
   </td>
   </tr>
   <tr id="row729145817544"><td class="cellrowborder" valign="top" width="15.310000000000002%" headers="mcps1.1.4.1.1 "><p id="p1529185812546"><a name="p1529185812546"></a><a name="p1529185812546"></a>0x8460</p>
   </td>
   <td class="cellrowborder" valign="top" width="29.59%" headers="mcps1.1.4.1.2 "><p id="p229115835416"><a name="p229115835416"></a><a name="p229115835416"></a>PERI_CRG8472</p>
   </td>
   <td class="cellrowborder" valign="top" width="55.1%" headers="mcps1.1.4.1.3 "><p id="p5291558195413"><a name="p5291558195413"></a><a name="p5291558195413"></a>SENSOR1时钟复位配置寄存器</p>
   </td>
   </tr>
   </tbody>
   </table>


   适配sys\_config，参考SENSOR\_NAME\_HY006\_3814\_0011宏定义适配新增新sensor宏定义SENSOR\_NAME\_xxx和对应代码流程，以下以sensor时钟24M为例：

   1. sys\_config修改

      位置：soc/drivers/interdrv/sysconfig/sys_cfg.c

      修改点：

      ![](figures/zh-cn_image_0000002232412844.png)

   2. load3516cv610\_xx适配传参

      位置：output/mpp/ko/load_ko/

      修改点：

      ![](figures/zh-cn_image_0000002267290785.png)

      

2. 适配sample

   编译sample前，需要确定使用哪种sensor，默认为HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT，如新增sensor，可搜索参考HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT宏定义相关修改适配，确定下来后才能对sample进行编译，并在加载ko前修改load脚本或通过传入命令参数的方式进行加载。

   修改的文件：Makefile.param

   位置：samples/mpp/Makefile.param

   修改点：

   ![](figures/zh-cn_image_0000002267295221.png)
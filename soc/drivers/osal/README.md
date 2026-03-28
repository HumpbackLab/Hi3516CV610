说明：
1、include文件作为共用的头文件，提供给src/linux/kernel和src/linux/userspace共用
2、由于src/linux/kernel和src/linux/userspace的license分别为GPLv2和Apache2.0，因此include的lincense遵循实际使用它的文件的license
3、也就是当处于src/linux/kernel使用时，include的遵循GPLv2，当src/linux/userspace使用时，include的遵循Apache2.0
(1)homework_4_1对应必做作业1
  keil:
    temperture函数：
      HAL_I2C_Mem_Read如果是HAL_OK,如果是，返回：第一行把高字节移到高位，低字节拼到低位，第二行右移5位扔掉无效位，再乘0.125得到摄氏度
      如果不是就打印Noooo,返回-114.514
    HAL_I2C_IsDeviceReady判断0x48到0x4F有没有调试好，如果不是就打印404 Not Found，如果是就打印Oh yeah,got 0x%02X
    最后打印finish表示结束
    while(1)里面：
      把读到的温度给t
      如果t<-100，也就是返回的如果是-114.514就打印failed
      如果不是就打印temp=（读到的温度）
      延时500ms

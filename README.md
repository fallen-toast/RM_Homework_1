（1）homework_3_1
  Keil:
  pares状态机：
    判断cmd_idx:
      是0就表示是帧头，判断是不是规定的帧头，是就变为1进入下一步，存入cmd[0]
      是1就判断是不是180以内的角度，是就存入cmd[1],cmd_idx变2到下一步
      是2就把crc存入cmd[2]，最后把cmd_idx重新变成0，进而循环
      校验通过：
        存入cmd[1]的角度驱动舵机
        把cmd[]的数据复制给reply_2[]
        reply_1变1，回传
  主循环判断reply_1是不是1，是就把reply_1变0，再HAL_UART_Transmit
  接收回调，并HAL_UART_Receive_IT重新启动
（2）homework_3_2
  Keil:
    定义每行最多32个字符
    line_rx接收：
      忽略/r
      line_now是0还是2判断在读第几行
      忽略空行
      判断有没有超过max_line
      在哪一行就让line1[len1++] = b或者line2[len2++] = b,记下数据
    if (run)里面：
      两个for循环找到最大的公共连续子串，有一样的就保留先出现的
      len =0,也就是没有就回复NONE
      有就一个一个复制给reply[],最后HAL_UART_Transmit
      最后清空等下一组
    接收回调重启
      
  
      
  
    

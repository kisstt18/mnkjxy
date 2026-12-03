package com.supermarket.test;
import com.supermarket.entity.OrderStatus;
public class EnumDemo {
    public static void main(String[] args) {
        for(OrderStatus status:OrderStatus.values()){
            System.out.println(status.name()+" - "+status.getDescription());
        }
        System.out.println("----状态分支提示----");
        OrderStatus currentStatus=OrderStatus.PAID;
        switch (currentStatus){
            case PENDING:
                System.out.println("订单待支付，请尽快完成支付");
                break;
            case PAID:
                System.out.println("订单已支付,准备出库");
                break;
            case SHIPPED:
                System.out.println("订单已发货，请注意查收");
                break;
            case COMPLETED:
                System.out.println("订单已完成，欢迎再次购买");
                break;
            default:
                System.out.println("未知状态");
        }
    }
}

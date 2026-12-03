package com.supermarket.view;

import java.util.Scanner;

public class AdminMenu extends BaseMenu {

    public AdminMenu(Scanner sc) {
        super(sc);
    }

    @Override
    protected int itemCount() {
        return 6;
    }

    @Override
    public void showMenu() {
        System.out.println("===== 管理员菜单 =====");
        System.out.println("  1. 新增商品");
        System.out.println("  2. 查询商品");
        System.out.println("  3. 修改商品");
        System.out.println("  4. 删除商品");
        System.out.println("  5. 查看全部订单");
        System.out.println("  0. 返回首页");
    }

    @Override
    protected boolean handleChoice(int choice) {
        switch (choice) {
            case 1:
                System.out.println("进入新增商品功能...");
                break;
            case 2:
                System.out.println("进入查询商品功能...");
                break;
            case 3:
                System.out.println("进入修改商品功能...");
                break;
            case 4:
                System.out.println("进入删除商品功能...");
                break;
            case 5:
                System.out.println("进入查看全部订单功能...");
                orderDao.showOrders();
                break;
            case 0:
                System.out.println("返回系统首页。");
                return true;
            default:
                System.out.println("选择无效，请重新输入！");
        }
        return false;
    }
}

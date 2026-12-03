package com.supermarket.view;

import java.util.Scanner;

public class CustomerMenu extends BaseMenu {

    public CustomerMenu(Scanner sc) {
        super(sc);
    }

    @Override
    protected int itemCount() {
        return 4;
    }

    @Override
    public void showMenu() {
        System.out.println("===== 顾客菜单 =====");
        System.out.println("  1. 删除单个商品");
        System.out.println("  2. 修改购买数量");
        System.out.println("  3. 确认清单进入结算");
        System.out.println("  0. 返回首页");
    }

    @Override
    protected boolean handleChoice(int choice) {
        switch (choice) {
            case 1:
                System.out.println("进入删除单个商品功能...");
                break;
            case 2:
                System.out.println("进入修改购买数量功能...");
                break;
            case 3:
                System.out.println("进入结算功能...");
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

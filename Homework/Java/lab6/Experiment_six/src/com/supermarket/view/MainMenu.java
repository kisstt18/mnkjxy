package com.supermarket.view;

import java.util.Scanner;

public class MainMenu {

    public static void main(String[] args) {
        login();
    }

    public static void login() {
        Scanner sc = new Scanner(System.in);

        while (true) {
            System.out.println("===== 欢迎进入无人超市结算系统 =====");
            System.out.println("  1. 管理员登录");
            System.out.println("  2. 顾客登录");
            System.out.println("  0. 退出系统");
            System.out.print("请选择登录身份：");

            int role = sc.nextInt();

            BaseMenu menu;
            if (role == 1) {
                System.out.println("[提示] 管理员登录成功");
                menu = new AdminMenu(sc);
            } else if (role == 2) {
                System.out.println("[提示] 顾客登录成功");
                menu = new CustomerMenu(sc);
            } else if (role == 0) {
                System.out.println("系统已退出。");
                break;
            } else {
                System.out.println("身份选择错误，请重新选择。");
                continue;
            }

            // 多态：父类引用指向子类对象，同一句 menu.start() 执行不同子类行为
            menu.start();
        }

        sc.close();
    }
}

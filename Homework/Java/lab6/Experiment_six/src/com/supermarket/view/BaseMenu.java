package com.supermarket.view;

import com.supermarket.dao.GoodsDao;
import com.supermarket.dao.OrderDao;

import java.util.Scanner;

/**
 * 菜单抽象父类。
 * 统一持有 Scanner、DAO 与启动流程 start()，
 * 把“打印菜单”和“处理选择”留给子类实现，运行时由多态决定行为。
 */
public abstract class BaseMenu {

    protected Scanner sc;
    protected GoodsDao goodsDao;
    protected OrderDao orderDao;

    public BaseMenu(Scanner sc) {
        this.sc = sc;
        this.goodsDao = new GoodsDao();
        this.orderDao = new OrderDao();
    }

    /**
     * 统一启动流程：显示菜单 -> 读取并校验输入 -> 处理业务。
     * 这里只写一次，子类通过重写 showMenu() 和 handleChoice() 注入各自行为，
     * 所以同一句 menu.start() 就能执行不同子类的逻辑，这正是多态。
     */
    public void start() {
        while (true) {
            showMenu();
            int choice = readInt(itemCount());
            if (handleChoice(choice)) {
                break;
            }
        }
    }

    /**
     * 读取整数并校验，合法范围为 0 ~ choiceNumber-1，非法则提示后重读。
     */
    public int readInt(int choiceNumber) {
        while (true) {
            System.out.print("请输入选择：");
            if (sc.hasNextInt()) {
                int choice = sc.nextInt();
                if (choice >= 0 && choice < choiceNumber) {
                    return choice;
                }
            } else {
                sc.next();
            }
            System.out.println("选择无效，请重新输入！");
        }
    }

    /** 菜单功能数量，子类返回各自的值 */
    protected abstract int itemCount();

    /** 打印本菜单，子类实现 */
    public abstract void showMenu();

    /** 处理选择，返回 true 表示退出本菜单（返回首页），子类实现 */
    protected abstract boolean handleChoice(int choice);
}

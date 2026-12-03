package com.supermarket.test;

import com.supermarket.dao.IGoodsDao;
import com.supermarket.entity.Goods;

public class InnerClassDemo {

    private String systemName = "无人超市结算系统";

    class MemberInner {
        public void printSystemName() {
            System.out.println("系统名称：" + systemName);
        }
    }

    public void testLocalInner() {
        final int testCount = 10;

        class LocalInner {
            public void printTestCount() {
                System.out.println("测试次数：" + testCount);
            }
        }

        LocalInner localInner = new LocalInner();
        localInner.printTestCount();
    }

    public static void main(String[] args) {
        InnerClassDemo demo = new InnerClassDemo();

        MemberInner memberInner = demo.new MemberInner();
        memberInner.printSystemName();

        demo.testLocalInner();

        IGoodsDao goodsDao = new IGoodsDao() {
            @Override
            public Goods findByGoodsId(String id) {
                return new Goods(id, "匿名类测试商品", 9.9, 99);
            }

            @Override
            public boolean updateGoods(Goods goods) {
                return false;
            }
        };

        Goods goods = goodsDao.findByGoodsId("TEST-001");
        System.out.println("匿名内部类查询结果：");
        goods.printInfo();
    }
}
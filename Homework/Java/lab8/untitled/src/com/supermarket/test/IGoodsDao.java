package com.supermarket.dao;

import com.supermarket.entity.Goods;

public interface IGoodsDao {

    Goods findByGoodsId(String id);

    boolean updateGoods(Goods goods);
}
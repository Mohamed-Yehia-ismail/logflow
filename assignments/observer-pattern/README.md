# Assignment 10: The Observer Design Pattern

When the status of an `Order` changes, everyone who subscribed to it is notified
automatically. `Order` does not know who they are: it only knows the `Observer` interface.

| Role in the pattern | Class |
|---------------------|-------|
| Subject | `Subject`: `attach`, `detach`, `notify` |
| Concrete subject | `Order`: notifies when its status changes |
| Observer | `Observer`: `update(orderId, status)` |
| Concrete observers | `CustomerNotifier`, `WarehouseScreen`, `SalesReport` |

![Class diagram](class-diagram.png)

## Build and run

```bash
make run
```

```
Order status -> Paid
  [Customer]  Dear Ali, your order #1001 is now: Paid
  [Warehouse] Pack order #1001
Order status -> Shipped
  [Customer]  Dear Ali, your order #1001 is now: Shipped
(the customer turns notifications off)
Order status -> Delivered
  [Report]    Delivered orders so far: 1
```

The submitted document (Turkish) is `Odev10_Gozlemci_2304040472.pdf`.

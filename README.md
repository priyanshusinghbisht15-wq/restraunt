# restraunt

# Restaurant Order Management System

A simple, menu-driven console-based project developed in C using Data Structures.

## Data Structures Used

### 1. Queue (Takeaway Orders)
- Follows FIFO (First In, First Out).
- New orders are added at the rear.
- Orders are served from the front.

### 2. Circular Queue (Dine-in Orders)
- Used to manage dine-in orders.
- Reuses empty spaces using circular movement.
- Uses the modulo (%) operator.

### 3. Deque (Special Orders)
- Deque means Double Ended Queue.
- Urgent orders are added at the front.
- Normal orders are added at the rear.
- Orders are served from the front.
- The last special order can be cancelled from the rear.

## Features

- Add takeaway orders.
- Add dine-in orders.
- Add urgent and normal special orders.
- Serve customer orders.
- Cancel the last special order.
- Display all pending orders.
- Display front and rear positions.
- Generate unique order IDs.
- Calculate the total bill.
- Validate customer input.

## Order Information

Each order contains:
- Order ID
- Customer Name
- Food Item
- Quantity
- Price

**Total Bill = Quantity × Price**

## Requirements

- C Compiler (GCC recommended)
- VS Code or any C IDE

## How to Compile and Run

### Windows
```bash
gcc -std=c11 restaurant.c -o restaurant.exe
.\restaurant.exe
```

### Linux
```bash
gcc -std=c11 restaurant.c -o restaurant
./restaurant
```

## Conclusion

This project demonstrates the practical use of Queue, Circular Queue, and Deque in a restaurant order management system. It helps manage different types of orders efficiently using basic Data Structures.

## Project Details

- **Project Name:** Restaurant Order Management System
- **Language:** C
- **Project Type:** Console-Based Application
- **Subject:** Data Structures and Algorithms (DSA)

# System Requirements

## 1. Introduction

The Inventory Management System is a simple C-based application designed to help small business owners manage product records and available stock.

## 2. Functional Requirements

The system should be able to:

1. Add new products.
2. Display all recorded products.
3. Search for a product using its ID.
4. Update product quantities.
5. Save product records to a file.
6. Load previously saved records when the program starts.

## 3. Non-Functional Requirements

The system should:

1. Be simple and easy to use.
2. Process user inputs correctly.
3. Prevent invalid stock quantities.
4. Preserve product records after the program closes.
5. Display understandable messages to users.

## 4. Product Information

Each product will have the following details:

- Product ID
- Product Name
- Product Price
- Product Quantity

## 5. System Rules

1. Every product must have a unique ID.
2. A product's quantity must not be negative.
3. The system must not allow users to update a product that does not exist.
4. Users cannot reduce stock below zero.
5. Existing product records must be preserved when new products are added.

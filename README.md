

## 📦🛠️ Instructions

### ⚙️ Compilation

```bash
make

Cleaning (because mess is unacceptable):

make clean
make fclean

▶️🚀 Execution

./push_swap 4 67 3 87 23

Verify correctness like a responsible adult:

./push_swap 4 67 3 87 23 | checker_os 4 67 3 87 23

Results:

    ✅ OK → You are built different 😎

    ❌ KO → Skill issue 💀 (try again)

🔧🎛️ Allowed Operations (The Only Buttons You’re Allowed to Press)
Operation	Description
sa	🔄 Swap top 2 elements of stack A
sb	🔄 Swap top 2 elements of stack B
ss	🔄 sa + sb (double trouble 😈)
pa	⬆️ Push top of B to A
pb	⬆️ Push top of A to B
ra	🔁 Rotate A (top → bottom)
rb	🔁 Rotate B
rr	🔁 Rotate both (because efficiency 💪)
rra	🔁 Reverse rotate A
rrb	🔁 Reverse rotate B
rrr	🔁 Reverse rotate both (maximum chaos)

No arrays ❌
No cheating ❌
No mercy ❌
🧱🧩 Data Structure

Stacks are implemented using linked lists, because:

    Arrays are forbidden 🚫

    Linked lists are flexible 🧘

    Pain is part of the curriculum 😌

typedef struct s_node
{
	int             value;
	int             index;
	struct s_node   *next;
}	t_node;

Each stack keeps:

    🔝 a top pointer

    📏 a size counter
    (no excuses for bad bookkeeping)

🧠⚙️ Algorithm Choices & Justification
🐣 Small Inputs (≤ 5 numbers)

Hand-crafted optimal logic

Functions:

    sort_three()

    sort_five()

Why?

    🧮 Predictable cases

    🎯 Minimal operations

    💎 Perfect score territory

⚡ Medium Inputs

Chunk-based sorting

Strategy:

    📦 Split numbers into chunks

    ⬇️ Push chunks to stack B

    ⬆️ Pull them back intelligently

Why?

    ❌ O(n²) is cringe

    ✅ Better scalability

    🧠 Smart positioning

🚀 Large Inputs

Radix Sort (Binary-based) 🧮⚡

How it works:

    🔢 Values are normalized into indexes

    🧠 Sorting is done bit by bit

    0️⃣ → pushed to stack B

    1️⃣ → rotated in stack A

Complexity:

    ⏱️ O(n log n)

Why radix?

    🔥 Insanely efficient

    🧠 Very predictable

    🏆 Carries your score hard

🧩🧠 Function Overview
🧠 Parsing & Validation

    check_args() → checks input sanity

    is_number() → confirms numeric values

    has_duplicates() → duplicate detector 🚨

    ft_atoi() → safe conversion (no overflow jumpscares 👻)

🧱 Stack Management

    init_stack() → initializes stacks

    new_node() → allocates memory 🌱

    add_back() → appends node

    stack_size() → counts nodes

    free_stack() → frees everything (Valgrind approved ✅)

🔄 Stack Operations

Every operation prints its name because transparency 😌

    sa() / sb() → swap

    ss() → double swap

    pa() / pb() → push

    ra() / rb() → rotate

    rr() → double rotate

    rra() / rrb() → reverse rotate

    rrr() → double reverse rotate (menace behavior)

🧮 Indexing

    assign_index() → maps values to sorted indexes
    (aka making radix sort possible 🔓)

🧠 Disorder Detection

    is_sorted() → checks if stack A is already clean ✨

    get_disorder() → measures how cursed the stack is 📉

🧪🧪 Optional Flags

    --simple → 🐢 force simple algorithm (for debugging or fear)

    --bench → 📊 shows algorithm used + operation count (ego check)

🧼🧹 Memory Management

✔️ No leaks
✔️ No double frees
✔️ Valgrind clean

Because memory leaks are also a skill issue 💀
📚📎 Resources
📖 Classic References

    Radix Sort → https://en.wikipedia.org/wiki/Radix_sort

    Stack ADT → https://en.wikipedia.org/wiki/Stack_(abstract_data_type)

    Linked Lists → https://www.geeksforgeeks.org/data-structures/linked-list/

    Big-O Cheatsheet → https://www.bigocheatsheet.com/

🤖 AI Usage Disclosure

AI (ChatGPT) was used for:

    🧠 Explaining algorithm theory

    🧹 Reviewing structure & readability

    📝 Improving documentation

    🎨 Making this README less boring

AI was NOT used to blindly generate final logic.
All algorithms were implemented, tested, broken, fixed, and retested manually 😤
🎯🔥 Final Notes

    This project rewards thinking over brute force

    Fewer operations = more flex 💎

    Clean logic > ugly hacks 👑

    If checker says KO…
    👉 skill issue 😌

🧑‍💻👑 Author

raaalali
42 Irbid 🏫

    “If it sorts, it ships.” 🚢😎
    “If it doesn’t… skill issue.” 💀

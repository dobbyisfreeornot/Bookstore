#!/bin/bash
# 指定使用 Bash 来执行这个脚本。
# 注意：这不是 C++，而是一种 Shell 脚本语言。


# 获取当前脚本所在的项目根目录。
# $0 表示当前脚本的路径。
# dirname "$0" 提取脚本所在的文件夹。
# cd 进入这个文件夹。
# pwd 获取这个文件夹的绝对路径。
# 最后通过 $(...) 获取命令的执行结果。
ROOT="$(cd "$(dirname "$0")" && pwd)"


# 拼接可执行文件的完整路径。
# 假设项目根目录是 Bookstore，那么这里就是 Bookstore/build/Bookstore。
BIN="$ROOT/build/Bookstore"


# 拼接测试文件夹的完整路径。
CASE_DIR="$ROOT/testcases"


# 初始化两个计数器。
# total 表示总共运行了多少个测试点。
# passed 表示通过了多少个测试点。
total=0
passed=0


# 遍历 testcases 文件夹下的所有子文件夹。
# "$CASE_DIR"/*/ 表示所有直接位于 testcases 下的文件夹。
# 每次循环，group_dir 就代表其中一个测试组的路径。
for group_dir in "$CASE_DIR"/*/; do

    # basename 用来提取路径最后面的文件夹名称。
    # 例如：
    # /Bookstore/testcases/BasicTestCase-1/
    # 提取后得到 BasicTestCase-1。
    group=$(basename "$group_dir")


    # 输出当前正在测试的组。
    echo
    echo "========== $group =========="


    # 初始化当前测试组的计数器。
    group_total=0
    group_passed=0


    # 遍历当前测试组中的所有 .in 文件。
    # 例如 BasicTestCase-1/1.in、BasicTestCase-1/2.in。
    for input in "$group_dir"/*.in; do

        # 检查当前文件是否真的存在。
        # -e 表示判断文件或路径是否存在。
        # 如果不存在，就跳过这次循环。
        # 这样可以避免没有 .in 文件时把 *.in 当成普通字符串。
        [ -e "$input" ] || continue


        # 把输入文件的后缀 .in 替换成 .out。
        # 例如：
        # 1.in -> 1.out
        # 这就是对应的标准答案文件。
        expected="${input%.in}.out"


        # 提取输入文件的文件名，不包含路径和 .in 后缀。
        # 例如：
        # /Bookstore/testcases/BasicTestCase-1/1.in
        # 得到 1。
        name=$(basename "$input" .in)


        # 创建一个临时文件夹。
        # mktemp -d 会创建一个随机名称的文件夹。
        # 每个测试点都使用独立的文件夹。
        # 这样不同测试点之间不会共用程序运行时产生的数据文件。
        workdir=$(mktemp -d)


        # 进入临时文件夹，然后运行 Bookstore。
        # < "$input" 表示把测试文件作为标准输入。
        # > actual.out 表示把程序输出保存到 actual.out。
        # timeout 10s 表示最多运行 10 秒，超时就终止。
        # if 用来判断程序是否正常结束。
        if (cd "$workdir" && timeout 10s "$BIN" < "$input" > actual.out); then


            # diff -q 比较两个文件。
            # 第一个是标准答案，第二个是程序实际输出。
            # 如果完全一致，diff 返回 0。
            # > /dev/null 表示不显示 diff 自己的输出。
            # if 根据返回值判断是否通过。
            if diff -q "$expected" "$workdir/actual.out" > /dev/null; then

                # 输出 AC，表示当前测试点通过。
                echo "$name: AC"

                # 当前测试组通过数量加一。
                ((group_passed++))

            else

                # 如果两个文件不同，就输出 WA。
                echo "$name: WA"

                # 输出具体差异。
                # -u 表示使用统一格式显示不同的地方。
                diff -u "$expected" "$workdir/actual.out"

            fi

        else

            # 如果程序异常退出或者运行超时，就进入这里。
            # 这里暂时统一标记为 RE / TLE。
            echo "$name: RE / TLE"

        fi


        # 删除当前测试点使用的临时文件夹。
        # -r 表示递归删除文件夹及其内部文件。
        # -f 表示强制删除，不询问。
        rm -rf "$workdir"


        # 当前测试组的测试点数量加一。
        ((group_total++))

        # 所有测试点的总数量加一。
        ((total++))

    # 当前测试组的所有 .in 文件遍历结束。
    done


    # 输出当前测试组的通过情况。
    # 例如 BasicTestCase-1: 1 / 1。
    echo "$group: $group_passed / $group_total"


    # 将当前测试组的通过数量累加到总通过数量。
    ((passed += group_passed))


# 所有测试组遍历结束。
done


# 输出最终统计结果。
echo
echo "========== FINAL RESULT =========="

# 输出通过的测试点数量和总测试点数量。
echo "Passed: $passed / $total"

#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys
import os
import csv
from collections import defaultdict

SECTIONS = ['.text', '.rodata', '.data', '.bss']

# 匹配：段名  地址  大小  路径
SECTION_RE = re.compile(r'^\s*(\.[\w\.]+)\s+0x[0-9a-fA-F]+\s+0x([0-9a-fA-F]+)\s+(.+)$')

# 提取 .o 文件名
OBJ_RE   = re.compile(r'.*[/\\]([^/\\]+\.o)$')

# 提取 .a 库文件名
LIB_RE   = re.compile(r'.*[/\\]([^/\\]+\.a)\([^)]+\)$')

def parse_map(map_file):
    obj_size = defaultdict(lambda: {s: 0 for s in SECTIONS})
    lib_size = defaultdict(lambda: {s: 0 for s in SECTIONS})

    with open(map_file, 'r', encoding='utf-8', errors='ignore') as f:
        for line in f:
            m = SECTION_RE.match(line)
            if not m:
                continue
            sec, size_hex, path = m.groups()
            if sec not in SECTIONS:
                continue
            size = int(size_hex, 16)

            # 按 .o 统计
            o = OBJ_RE.match(path)
            if o:
                obj_name = o.group(1)
                obj_size[obj_name][sec] += size

            # 按 .a 统计
            l = LIB_RE.match(path)
            if l:
                lib_name = l.group(1)
                lib_size[lib_name][sec] += size

    # 过滤 0 字节
    obj_size = {o: sz for o, sz in obj_size.items() if any(sz[s] for s in SECTIONS)}
    lib_size = {l: sz for l, sz in lib_size.items() if any(sz[s] for s in SECTIONS)}

    return obj_size, lib_size

def print_rank(title, items):
    print(f"\n========== {title} ==========")
    for idx, (name, size) in enumerate(items, 1):
        print(f"{idx:2}. {name:<40} {size:>10,} 字节")

def export_to_csv(filename, data_dict, title, headers):
    """将数据导出到CSV文件"""
    with open(filename, 'w', newline='', encoding='utf-8') as csvfile:
        writer = csv.writer(csvfile)
        # 写入标题行
        writer.writerow([title])
        # 写入表头
        writer.writerow(headers)
        # 写入数据
        for idx, (name, size) in enumerate(sorted(data_dict.items(), key=lambda x: x[1], reverse=True), 1):
            writer.writerow([idx, name, size])

def main():
    # 确定要分析的map文件路径
    map_file = None
    if len(sys.argv) == 2:
        # 命令行运行，使用指定的文件
        map_file = sys.argv[1]
    else:
        # 双击运行，尝试使用当前目录下的map.txt
        current_dir = os.path.dirname(os.path.abspath(__file__)) if getattr(sys, 'frozen', False) else os.path.dirname(os.path.abspath(__file__))
        map_file = os.path.join(current_dir, 'map.txt')
        
        # 检查map.txt是否存在
        if not os.path.exists(map_file):
            print("用法: python map_analyzer.py <map.txt>")
            print(f"或者将脚本放在包含map.txt的目录下双击运行")
            if len(sys.argv) != 1:  # 非双击运行情况下才退出
                sys.exit(1)
            # 双击运行时等待用户按任意键退出
            input("按任意键退出...")
            sys.exit(1)
    
    print(f"正在分析文件: {map_file}")

    osz, lsz = parse_map(map_file)

    # 计算 Code/RAM
    o_code = {o: osz[o]['.text'] + osz[o]['.rodata'] for o in osz}
    o_ram  = {o: osz[o]['.data'] + osz[o]['.bss'] for o in osz}
    l_code = {l: lsz[l]['.text'] + lsz[l]['.rodata'] for l in lsz}
    l_ram  = {l: lsz[l]['.data'] + lsz[l]['.bss'] for l in lsz}

    # 排序
    o_code_sorted = sorted(o_code.items(), key=lambda x: x[1], reverse=True)
    o_ram_sorted  = sorted(o_ram.items(),  key=lambda x: x[1], reverse=True)
    l_code_sorted = sorted(l_code.items(), key=lambda x: x[1], reverse=True)
    l_ram_sorted  = sorted(l_ram.items(),  key=lambda x: x[1], reverse=True)

    # 打印结果
    print_rank("Code 占用（按 .o 文件）", o_code_sorted)
    print_rank("RAM  占用（按 .o 文件）", o_ram_sorted)
    print_rank("Code 占用（按 .a 库）", l_code_sorted)
    print_rank("RAM  占用（按 .a 库）", l_ram_sorted)

    total_code = sum(o_code.values()) + sum(l_code.values())
    total_ram  = sum(o_ram.values())  + sum(l_ram.values())
    print(f"\n========== 总览 ==========")
    print(f"总 Code（Flash）：{total_code:,} 字节")
    print(f"总 RAM（.data+.bss）：{total_ram:,} 字节")
    
    # 询问用户是否要导出CSV文件
    export_csv = input("\n是否要导出CSV文件？(y/n): ").strip().lower()
    if export_csv == 'y':
        # 导出到CSV文件
        csv_dir = os.path.dirname(os.path.abspath(map_file))
        csv_prefix = os.path.splitext(os.path.basename(map_file))[0]
        
        export_to_csv(os.path.join(csv_dir, f'{csv_prefix}_object_code.csv'), o_code, 'Code 占用（按 .o 文件）', ['序号', '文件名', '大小(字节)'])
        export_to_csv(os.path.join(csv_dir, f'{csv_prefix}_object_ram.csv'), o_ram, 'RAM 占用（按 .o 文件）', ['序号', '文件名', '大小(字节)'])
        export_to_csv(os.path.join(csv_dir, f'{csv_prefix}_lib_code.csv'), l_code, 'Code 占用（按 .a 库）', ['序号', '库名', '大小(字节)'])
        export_to_csv(os.path.join(csv_dir, f'{csv_prefix}_lib_ram.csv'), l_ram, 'RAM 占用（按 .a 库）', ['序号', '库名', '大小(字节)'])
        
        # 导出总览信息
        with open(os.path.join(csv_dir, f'{csv_prefix}_summary.csv'), 'w', newline='', encoding='utf-8') as csvfile:
            writer = csv.writer(csvfile)
            writer.writerow(['总览'])
            writer.writerow(['项目', '大小(字节)'])
            writer.writerow(['总 Code（Flash）', total_code])
            writer.writerow(['总 RAM（.data+.bss）', total_ram])
        
        print(f"\nCSV文件已导出到 {csv_dir} 目录")
    else:
        print("\n已取消CSV文件导出")

if __name__ == '__main__':
    main()
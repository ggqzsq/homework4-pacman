import re
from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt

ROOT = Path(__file__).resolve().parents[1]
TEMPLATE = ROOT / "tools" / "report_template.docx"
OUTPUT = ROOT / "doc" / "数据结构课程设计报告.docx"
FIGURES = ROOT / "doc" / "figures"
SOURCE = ROOT / "src" / "pacman.c"
LINE_COUNT = len(SOURCE.read_text(encoding="utf-8").splitlines())
SELFTEST = ROOT / "doc" / "outputs" / "selftest.txt"
TEST_COUNT = int(re.search(r"Self-test:\s*(\d+)\s+checks", SELFTEST.read_text(encoding="utf-8")).group(1))

BODY_FONT = "宋体"
HEAD_FONT = "黑体"
CODE_FONT = "Consolas"
BODY_SIZE = 10.5


def set_font(run, name=BODY_FONT, size=BODY_SIZE, bold=False):
    run.font.name = name
    run.font.size = Pt(size)
    run.bold = bold
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.find(qn("w:rFonts"))
    if rfonts is None:
        rfonts = OxmlElement("w:rFonts")
        rpr.insert(0, rfonts)
    for attr in ("w:ascii", "w:hAnsi", "w:eastAsia", "w:cs"):
        rfonts.set(qn(attr), name)
    rfonts.set(qn("w:hint"), "eastAsia")


def disable_grid(paragraph):
    ppr = paragraph._p.get_or_add_pPr()
    snap = OxmlElement("w:snapToGrid")
    snap.set(qn("w:val"), "0")
    ppr.insert_element_before(
        snap,
        "w:spacing",
        "w:ind",
        "w:contextualSpacing",
        "w:mirrorIndents",
        "w:suppressOverlap",
        "w:jc",
        "w:textDirection",
        "w:textAlignment",
        "w:textboxTightWrap",
        "w:outlineLvl",
        "w:divId",
        "w:cnfStyle",
        "w:rPr",
        "w:sectPr",
        "w:pPrChange",
    )


def add_paragraph(cell, text, bold=False, indent=True, before=0, after=0, line=1.15,
                  align=WD_ALIGN_PARAGRAPH.JUSTIFY, size=BODY_SIZE, font=BODY_FONT,
                  keep_with_next=False, page_break_before=False):
    paragraph = cell.add_paragraph()
    paragraph.alignment = align
    pf = paragraph.paragraph_format
    pf.space_before = Pt(before)
    pf.space_after = Pt(after)
    pf.line_spacing = line
    pf.keep_with_next = keep_with_next
    pf.page_break_before = page_break_before
    if indent:
        pf.first_line_indent = Pt(size * 2)
    disable_grid(paragraph)
    if text:
        run = paragraph.add_run(text)
        set_font(run, name=font, size=size, bold=bold)
    return paragraph


def add_heading(cell, text, first=False):
    return add_paragraph(cell, text, bold=True, indent=False, before=0 if first else 8, after=3,
                         align=WD_ALIGN_PARAGRAPH.LEFT, size=11, font=HEAD_FONT,
                         keep_with_next=True)


def add_subheading(cell, text):
    return add_paragraph(cell, text, bold=True, indent=False, before=5, after=2,
                         align=WD_ALIGN_PARAGRAPH.LEFT, size=10.5, keep_with_next=True)


def add_body(cell, text):
    return add_paragraph(cell, text, indent=True)


def add_item(cell, text):
    return add_paragraph(cell, text, indent=True, before=0, after=0)


def add_picture(cell, filename, caption, width_cm):
    paragraph = cell.add_paragraph()
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    pf = paragraph.paragraph_format
    pf.space_before = Pt(6)
    pf.space_after = Pt(2)
    pf.keep_with_next = True
    disable_grid(paragraph)
    run = paragraph.add_run()
    run.add_picture(str(FIGURES / filename), width=Cm(width_cm))
    cap = cell.add_paragraph()
    cap.alignment = WD_ALIGN_PARAGRAPH.CENTER
    cap.paragraph_format.space_before = Pt(0)
    cap.paragraph_format.space_after = Pt(4)
    cap.paragraph_format.keep_with_next = False
    disable_grid(cap)
    set_font(cap.add_run(caption), name=BODY_FONT, size=9)


def fill_cover(doc):
    paragraph = doc.paragraphs[17]
    paragraph.runs[0].text = "题目："
    paragraph.runs[1].text = "  基于C语言的吃豆人游戏"
    for run in paragraph.runs[2:]:
        run.text = ""
    fields = {
        24: "计算机科学与技术",
        25: "f250113",
        26: "龚冠旗",
        27: "f25011324",
    }
    for index, value in fields.items():
        field_paragraph = doc.paragraphs[index]
        field_paragraph.runs[1].text = "  " + value
        for run in field_paragraph.runs[2:]:
            run.text = ""
    for index in range(23, 28):
        doc.paragraphs[index].paragraph_format.line_spacing = 1.15


def build_body(cell):
    add_heading(cell, "一、实验目的和要求：", first=True)
    add_body(cell, "本次课程设计以“数据结构吃豆人（Pacman）”游戏为载体，在给定的 C 语言控制台框架上补全数据结构层，并完善游戏逻辑、交互和测试。课程设计要求把线性表、队列、图、排序和二叉树等知识应用到同一个完整程序中，培养用数据结构分析和解决实际问题的能力。")
    add_item(cell, "（1）链表：使用单链表保存所有豆子的位置，支持初始化、头部插入、按坐标删除、遍历和释放，并通过计数变量维护豆子总数。")
    add_item(cell, "（2）循环队列与图：使用循环队列作为广度优先搜索的工作队列，在网格图上完成 BFS 最短路径搜索，并将结果用于幽灵自动追踪吃豆人。")
    add_item(cell, "（3）顺序表与排序：用顺序表保存玩家姓名和成绩，按成绩从高到低排序并输出排行榜；同分时再按姓名字典序排列，使结果确定、可复现。")
    add_item(cell, "（4）二叉树：创建技能树，实现先序遍历以及节点总数、树深度和叶子节点数量统计。")
    add_item(cell, "（5）工程能力：程序应能在 Windows 控制台下交互运行，正确处理边界、碰撞、暂停、退出、内存释放，并具备可重复执行的自动测试和演示模式。")

    add_heading(cell, "二、实验环境：")
    add_body(cell, "操作系统：Windows 10/11 64 位；开发语言：C（C11）；编译器：MinGW-w64 GCC 8.1.0；编译选项：-std=c11 -Wall -Wextra -Wpedantic -O2；运行环境：Windows 控制台，使用 Windows Console API 与 GetAsyncKeyState 处理颜色、字体和键盘输入；版本管理：Git；报告结果图由 Python 3、python-docx 与 Pillow 根据程序真实输出重绘。")

    add_heading(cell, "三、实验内容及步骤：")
    add_subheading(cell, "（一）需求分析")
    add_body(cell, "题目要求在给定的 C 语言代码框架中补全数据结构相关函数，并实现一个可玩的吃豆人游戏。核心功能包括：① 豆子管理，用链表存储所有豆子位置，支持插入、删除、遍历和数量统计；② 幽灵追踪，用循环队列实现图上的 BFS，让幽灵自动沿最短路径接近吃豆人；③ 排行榜，用顺序表记录玩家分数并排序输出；④ 技能树，用二叉树展示技能层级，计算节点数、深度和叶子数。除补全空函数外，还要求程序能正确编译、运行并给出可视化结果。")
    add_subheading(cell, "（二）总体设计")
    add_body(cell, "程序采用单文件分层组织，自底向上包括常量与类型定义层、数据结构层、逻辑层、界面层、主函数和自动测试模块。初始化时，map_init 将 21×20 的地图复制到 Map.grid，并按行扫描所有豆子字符“.”，依次插入豆子链表。主循环每帧检测 WASD 或方向键，移动吃豆人并调用 map_eat_dot 维护链表和分数；每两帧调用一次 ghost_move，由 BFS 更新四个幽灵的位置；当豆子吃完或生命耗尽时结束游戏，随后排序并显示排行榜、输出技能树及统计信息。")
    add_body(cell, "为避免显示层修改业务数据，每一帧先创建 Map display = map 的浅拷贝，再在 display.grid 上写入吃豆人和幽灵字符后绘制。原始的 map.grid 与豆子链表始终保持一致，幽灵经过豆子时不会把豆子从地图中抹掉。")
    add_subheading(cell, "（三）核心数据结构与算法实现")
    add_body(cell, "1. 链表管理豆子。Dot 保存行列坐标，ListNode 保存 Dot 和 next 指针，LinkedList 保存头指针 head 与节点数 count。初始化使 head=NULL、count=0；头部插入时申请新节点，把原头节点接到新节点之后，时间复杂度 O(1)；按坐标删除时使用 prev、cur 两个指针遍历，命中后修改链接并释放节点，count 减一，未找到返回 0，时间复杂度 O(n)；释放时逐个保存 next 后 free，并将头指针和计数复位。所有删除和释放操作均避免内存泄漏。")
    add_body(cell, "2. 循环队列。队列使用 Point data[QUEUE_MAX] 存储元素，QUEUE_MAX 为 21×20=420，front、rear 为数组下标，并约定保留一个空单元以区分队空与队满。初始 front=rear=0；队空条件 front==rear；队满条件 (rear+1)%QUEUE_MAX==front；入队执行 data[rear]=p、rear=(rear+1)%QUEUE_MAX；出队执行 p=data[front]、front=(front+1)%QUEUE_MAX。入队、出队均为 O(1)，下标取模实现循环复用，有效容量为 419。地图中可达格子为 218 个，小于队列有效容量，BFS 期间不会溢出。")
    add_body(cell, "3. 图与 BFS 最短路径。Graph 用二维字符数组保存地图，每个非墙格子与上下左右四个相邻格子构成隐式无向图。bfs_core 创建并初始化循环队列，把起点入队并标记 vis=1；队列非空时出队一个点 p，若 p 为终点则返回 1；否则按上、下、左、右扩展邻点，满足“不越界、不是墙、未访问”时标记已访问、记录前驱 pre[nr][nc]=p 并入队。backtrack_path 从终点沿前驱数组回到起点得到逆序路径，再反转存入 path；graph_bfs 返回路径长度，不可达返回 0。网格中每条边代价相同，因此 BFS 首次到达目标时得到的路径就是最短路径，时间复杂度 O(RC)，空间复杂度 O(RC)。")
    add_body(cell, "4. 排行榜排序。LeaderboardEntry 保存玩家姓名和成绩。sort 采用快速排序：取中间元素为枢轴，把成绩较高的记录放在左侧、较低的放在右侧；成绩相同时按姓名字典序升序排列，使输出确定且可复现。平均时间复杂度 O(n log n)，最坏 O(n²)，本题固定为 5 条记录，排序开销很小。界面层在调用 sort 后按顺序输出排行榜，并把第一名用黄色高亮。")
    add_body(cell, "5. 二叉树技能树。BinaryTreeNode 保存技能名称以及左右孩子指针。BinaryTree_create 动态创建节点，BinaryTree_insert_left、BinaryTree_insert_right 建立父子关系，创建和插入操作均为 O(1)。BinaryTree_preorder 按“根—左—右”顺序递归输出；BinaryTree_depth 对空树返回 0，否则返回左右子树较大深度加一；BinaryTree_count 返回 1 加左右子树节点数；BinaryTree_leaf_count 在节点没有孩子时返回 1，否则递归累加左右子树的叶子数；遍历和统计操作的时间复杂度均为 O(n)。示例技能树共 7 个节点、深度为 3、叶子节点为 4 个。")
    add_subheading(cell, "（四）游戏逻辑与界面完善")
    add_body(cell, "游戏初始化时吃豆人位于 (10,10)，生命值为 3、得分为 0；四个幽灵分别位于 (1,2)、(1,16)、(19,2)、(19,16)，四个出生点均为可走格且与吃豆人所在区域连通。主循环每 120 ms 刷新一帧，按住 WASD 或方向键即可持续移动，每次移动一格；每吃到一颗豆子加 10 分并从链表删除，幽灵每两帧调用一次 BFS 向吃豆人前进一步。按 P 键暂停或继续，按 Q 或 Esc 退出。")
    add_body(cell, "碰撞处理进行了专门设计：每帧在玩家移动和幽灵移动之后检测位置重合，只要重合就生命减一；若生命仍大于 0，则把吃豆人重置到出生点、四个幽灵重置到各自出生点，并设置 8 帧无敌时间，避免同一格内连续扣掉多条生命。吃到最后一颗豆子时优先判胜并立即结束，避免与同帧碰撞产生歧义。游戏结束后输出胜利或失败提示，调用 leaderboard_ui 显示排序后的排行榜，调用 binarytree_ui 输出技能树及节点数、深度、叶子数。界面使用控制台颜色区分墙、豆子、吃豆人和幽灵，并在启动时设置窗口标题与 Consolas 字体。键盘轮询增加了前台窗口判断，避免切换到其他程序后误触发游戏操作。")
    add_body(cell, "程序另提供两个非交互入口：--test 运行内置自测，--demo start/play/leaderboard/skilltree 输出确定性结果，用于回归验证和报告结果图生成，不影响默认的双击运行游戏模式。")

    add_heading(cell, "四、实验过程和结果：")
    add_subheading(cell, "（一）实现与自动化测试")
    add_body(cell, f"按照课程框架共补全 15 个待实现函数，并完善图形显示、碰撞处理和测试模块。最终源文件 {LINE_COUNT} 行，在 GCC 8.1.0 下以 -std=c11 -Wall -Wextra -Wpedantic -O2 编译，退出码为 0 且无编译警告，同时在 Dev-C++ 自带 GCC 4.9.2 下验证通过。内置自测对队列、排序、链表、二叉树、BFS、地图、幽灵移动和碰撞处理进行断言检查，共 {TEST_COUNT} 项，结果全部通过。")
    add_body(cell, "测试覆盖：队列初态、FIFO 顺序、跨数组回绕、满队判定、满队出队、空队哨兵；排序降序、同分姓名顺序、剩余顺序；链表头插、删中间节点、删头节点、删不存在节点、删尾节点、释放重置；二叉树空树、示例树、单链退化树的节点数、深度和叶子数；BFS 可达性、已知最短路长度、路径首尾、相邻步合法、path 为 NULL、相同起终点、墙起点与相同墙终点、越界端点、NULL 图、全部 218 颗豆子可达；吃豆后地图与计数同步、重复吃豆无副作用、越界吃豆保护；四个幽灵出生点可走且可达、四个幽灵均沿 BFS 路径追到吃豆人；碰撞扣命、位置重置、无敌帧设置以及生命耗尽结束游戏。")
    add_subheading(cell, "（二）运行结果")
    add_body(cell, "图1 至图5 均由程序 --demo 或 --test 的真实文本输出重绘，用于清晰展示运行结果。图1 为游戏初始画面：蓝色字符构成 21×20 迷宫，白色圆点表示豆子，黄色 C 表示吃豆人，彩色 G 表示四个幽灵；地图下方信息显示初始豆子 218 颗、玩家 You、得分 0、生命 3。图2 为 --demo play 模拟吃豆人向左移动 8 格后的画面，此时吃掉 8 颗豆子，得分变为 80，剩余豆子 210 颗，链表删除与地图状态保持一致。")
    add_picture(cell, "fig1_game_start.png", "图1  游戏初始界面（--demo 输出重绘）", 9.8)
    add_picture(cell, "fig2_game_play.png", "图2  向左移动 8 格后的游戏界面（--demo 输出重绘）", 9.8)
    add_body(cell, f"游戏结束后调用顺序表排序输出排行榜。图3 中玩家记录为 You=80、Test=0，加上三个预置样例后按分数降序排列为 Bob 200、Carol 150、Alice 120、You 80、Test 0，验证了快速排序的降序输出。同分时按姓名升序的规则由内置自测中的 Alice/Bob 同分用例单独验证。图4 为技能树先序遍历结果及统计：RootSkill 为根，左右子树为 Attack 与 Defense，共 7 个节点、深度 3、叶子节点 4 个，与预期完全一致。自动化测试的最终结果如图5 所示，{TEST_COUNT} 项检查全部通过。")
    add_picture(cell, "fig3_leaderboard.png", "图3  排行榜排序结果（--demo 输出重绘）", 14.2)
    add_picture(cell, "fig4_skilltree.png", "图4  技能树遍历及节点、深度、叶子统计（--demo 输出重绘）", 14.2)
    add_picture(cell, "fig5_selftest.png", f"图5  自动自测结果（--test 输出重绘，{TEST_COUNT} 项检查，0 项失败）", 14.2)

    add_heading(cell, "五、实验中的问题及解决：")
    add_body(cell, "（1）右侧幽灵出生在墙格。框架原定的 (1,17) 与 (19,17) 在地图中是墙“#”，BFS 会拒绝墙格起点，导致第 2、4 个幽灵始终不动，画面上只是幽灵字符覆盖了墙。复核发现后将出生点调整为同为右侧且可走、连通的 (1,16) 与 (19,16)，并增加“四个出生点非墙且可达”“四个幽灵都能追到吃豆人”的自动断言。")
    add_body(cell, "（2）BFS 返回值的语义问题。graph_bfs 成功时返回路径长度，而不是固定返回 1。自测最初用 found==1 判断导致路径长度 18 被误判为失败，后将断言改为 found>0，全部通过。由此明确了接口约定：返回 0 表示不可达，非 0 表示路径长度。")
    add_body(cell, "（3）path 为 NULL 时的路径回溯问题。原框架的回溯函数会直接写入 path，若调用者只需要路径长度而传入 NULL，会造成空指针访问。解决方法是回溯时先写入临时数组，只在 path 非空时拷贝；同时增加坐标越界和前驱链异常保护，保证极端情况下也能安全返回 0。另将相同起终点的合法性判断统一交给 bfs_core，修复了“相同墙格或越界点也被判为成功”的边界错误。")
    add_body(cell, "（4）幽灵经过豆子导致豆子丢失。原框架把 P、G 字符直接写入 map.grid，下一帧再把它们清成空格。幽灵踩到豆子格时会把“.”覆盖后清成空格，但链表中的豆子节点仍存在，导致地图状态和链表数量不一致，最后出现“豆子数不为 0 却无法再吃到”的问题。解决方法是每帧复制一份 display 地图专门绘制角色，原地图和链表不被显示层修改。")
    add_body(cell, "（5）同一格内连续扣命。原逻辑在幽灵与吃豆人重合后只减少生命，不重置位置，下一轮幽灵仍与吃豆人重合，可能在很短时间内连续扣完三条命。现改为碰撞后重置吃豆人和幽灵的出生点，并给予 8 帧无敌时间，游戏体验更合理；碰撞处理提取为独立函数并纳入自动测试。")
    add_body(cell, "（6）地图行宽不一致。框架中有 3 行地图字符串只有 19 个字符，而 MAP_COLS 为 20，字符串末尾会补 NUL 导致最右列墙壁缺失。将其补齐为 20 列后，边界完整，初始豆子数为 218。")
    add_body(cell, "（7）编译警告与输入稳定性。删除未使用的墙体字符表和 conio.h 依赖，并简化技能树打印函数参数、为二叉树节点创建增加内存分配与字符串长度保护；键盘轮询增加前台窗口判断，避免在别的程序中按键误触发游戏。程序在 -Wall -Wextra -Wpedantic 下无警告，队列、链表、树、地图和碰撞模块均通过自测和边界用例验证。")

    add_heading(cell, "六、实验总结和思考：")
    add_body(cell, "通过本次课程设计，我把链表、循环队列、图、排序和二叉树从孤立的课堂知识串联成了一个完整应用。链表部分体会到“维护 count 与节点实际数量一致”这一不变式的重要性；循环队列通过取模和保留哨兵单元解决了假溢出问题；BFS 让我理解了队列在无权图最短路中的核心作用，以及前驱数组在路径还原中的用途；快速排序的同分处理说明了排序结果的确定性同样需要设计；二叉树的递归遍历和统计则体现了递归定义的简洁。")
    add_body(cell, "程序能够顺利完成，主要原因是先明确每个函数的输入、输出和不变量，再用内置自测逐项验证；同时在游戏逻辑中把显示数据和业务数据分离，避免相互污染。遇到的问题也说明，只会照框架填空还不够，必须检查数据之间的一致性、边界条件和异常路径。")
    add_body(cell, "目前程序仍有提升空间：角色显示为字符界面，幽灵 AI 都采用单一目标的最短路径追踪，排行榜为预置数据且未持久化到文件。后续可以增加多关卡地图、幽灵个性和协同策略、文件存档、技能树实际效果、图形界面和更丰富的动画，使程序在趣味性和工程完整度上进一步提高。")

    page_break = cell.add_paragraph()
    page_break.add_run().add_break(WD_BREAK.PAGE)
    add_paragraph(cell, "附件：程序源代码", bold=True, indent=False, before=0, after=4,
                  align=WD_ALIGN_PARAGRAPH.LEFT, size=11, font=HEAD_FONT,
                  keep_with_next=True)
    add_body(cell, f"以下为 src/pacman.c 的完整源代码，共 {LINE_COUNT} 行。")
    for source_line in SOURCE.read_text(encoding="utf-8").splitlines():
        paragraph = cell.add_paragraph()
        paragraph.alignment = WD_ALIGN_PARAGRAPH.LEFT
        pf = paragraph.paragraph_format
        pf.space_before = Pt(0)
        pf.space_after = Pt(0)
        pf.line_spacing = Pt(9.2)
        pf.left_indent = Pt(0)
        pf.first_line_indent = Pt(0)
        disable_grid(paragraph)
        run = paragraph.add_run(source_line if source_line else " ")
        set_font(run, name=CODE_FONT, size=7.5, bold=False)


def main():
    doc = Document(TEMPLATE)
    fill_cover(doc)
    for paragraph in list(doc.paragraphs[28:]):
        paragraph._element.getparent().remove(paragraph._element)
    break_paragraph = doc.add_paragraph()
    break_paragraph.add_run().add_break(WD_BREAK.PAGE)
    doc.tables[0]._tbl.addprevious(break_paragraph._p)
    cell = doc.tables[0].cell(0, 0)
    tc = cell._tc
    for child in list(tc):
        if child.tag == qn("w:p"):
            tc.remove(child)
    build_body(cell)
    doc.core_properties.title = "数据结构课程设计报告——基于C语言的吃豆人游戏"
    doc.core_properties.subject = "数据结构课程设计"
    doc.core_properties.author = "龚冠旗"
    doc.core_properties.last_modified_by = "龚冠旗"
    doc.save(OUTPUT)
    print(OUTPUT)


if __name__ == "__main__":
    main()

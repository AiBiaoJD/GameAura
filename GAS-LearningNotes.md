# GAS 架构学习笔记


## 目录

- [一、GAS 启动流程](#一gas-启动流程)
- [二、角色生命周期](#二角色生命周期)
- [三、GAS 核心模块](#三gas-核心模块)
- [四、一次攻击的完整数据流](#四一次攻击的完整数据流)
- [五、数据传递方式对比](#五数据传递方式对比)
- [六、GE 三种计算方式](#六ge-三种计算方式)
- [七、Source vs Target vs Server vs Client](#七source-vs-target-vs-server-vs-client)
- [八、C++ 与蓝图的职责分工](#八c-与蓝图的职责分工)
- [九、BlueprintCallable vs BlueprintPure](#九blueprintcallable-vs-blueprintpure)
- [十、GameplayCue 注意事项](#十gameplaycue-注意事项)
- [十一、关键踩坑](#十一关键踩坑)
- [十二、UI 架构：HUD → WidgetController → Widget（完整版）](#十二ui-架构hud-widgetcontroller-widget完整版)
- [十三、virtual vs BlueprintNativeEvent vs BlueprintImplementableEvent vs BlueprintCallable](#十三virtual-vs-blueprintnativeevent-vs-blueprintimplementableevent-vs-blueprintcallable)
- [十四、Live Coding 与 CDO 缓存](#十四live-coding-与-cdo-缓存)
- [十五、接口在游戏开发中的使用](#十五接口在游戏开发中的使用)
- [十六、GA 实例化策略（Instancing Policy）](#十六ga-实例化策略instancing-policy)
- [十七、Lyra 武器射击流程与 GAS 预测机制](#十七lyra-武器射击流程与-gas-预测机制)
- [十八、Model→Controller→Widget 委托架构深度解析](#十八modelcontrollerwidget-委托架构深度解析)
- [十九、InputTag → Ability 激活完整链路](#十九inputtag-ability-激活完整链路)
- [二十、Ability Commit、Cost/Cooldown 与 GE Tag 容器详解](#二十ability-commitcostcooldown-与-ge-tag-容器详解)
- [二十一、AbilityTask 体系与 AsyncTask 深入](#二十一abilitytask-体系与-asynctask-深入)
- [二十二、编辑器与工具技巧](#二十二编辑器与工具技巧)
- [二十三、Attribute 越界防护与异步任务 UI 集成](#二十三attribute-越界防护与异步任务-ui-集成)
- [二十四、属性复制完整链路：OnRep → REPNOTIFY → Delegate → UI](#二十四属性复制完整链路onrep-repnotify-delegate-ui)
- [二十五、PlayerState XP/Level 委托 → WidgetController → Widget 完整链路](#二十五playerstate-xplevel-委托-widgetcontroller-widget-完整链路)
- [二十六、敌人 XP 奖励 & Meta Attribute & Passive Ability 事件监听](#二十六敌人-xp-奖励-meta-attribute-passive-ability-事件监听)
- [二十七、PlayerInterface 桥接：AttributeSet → Character → PlayerState](#二十七playerinterface-桥接attributeset-character-playerstate)
- [二十八、接口 BlueprintNativeEvent、网络策略、冷却机制](#二十八接口-blueprintnativeevent网络策略冷却机制)
- [二十九、UE5 相机系统：SpringArm + Camera 完全指南](#二十九ue5-相机系统springarm-camera-完全指南)
- [三十、Niagara 粒子面向相机 & 构造函数组件创建细节](#三十niagara-粒子面向相机-构造函数组件创建细节)
- [三十一、AttributePoint/SpellPoint 点数系统 + 菜单初始广播](#三十一attributepointspellpoint-点数系统-菜单初始广播)
- [三十二、网络架构：客户端/服务器分工、Ability UI 显示链路、InputTag 一物三用](#三十二网络架构客户端服务器分工ability-ui-显示链路inputtag-一物三用)
- [三十三、WidgetController 架构深入 + UMG ViewModel（MVVM）对比](#三十三widgetcontroller-架构深入-umg-viewmodelmvvm对比)
- [三十四、SpellMenu 技能解锁：为什么判断放 C++，而不是把 Level 传蓝图](#三十四spellmenu-技能解锁为什么判断放-c而不是把-level-传蓝图)
- [三十五、SpellMenu 点击技能球 → 按钮 Enable：ASC/PS 复制时序与缓存策略](#三十五spellmenu-点击技能球-按钮-enableascps-复制时序与缓存策略)
- [三十六、代码规范踩坑：委托 Signature / GameplayTag 空格 / 文件编码](#三十六代码规范踩坑委托-signature-gameplaytag-空格-文件编码)
- [三十七、Spec复制 vs ClientRPC时序：描述不能依赖spec + GameMode只在服务器](#三十七spec复制-vs-clientrpc时序描述不能依赖spec--gamemode只在服务器)
- [三十八、C++ 中文字面量的多引号拼接坑（RichText 描述乱码终极定位）](#三十八c-中文字面量的多引号拼接坑richtext-描述乱码终极定位)
- [三十九、RPC 判断框架 + 复制机制 + 装备功能完整拆解](#三十九rpc-判断框架--复制机制--装备功能完整拆解)
- [四十、装备功能 My_ 版实现 + 缓存策略 + 代码复查](#四十装备功能-my_-版实现--缓存策略--代码复查)
- [四十一、异步节点与委托：C++ 怎么通知蓝图（深度版）](#四十一异步节点与委托c-怎么通知蓝图深度版)
- [四十二、SpellMenu 功能收尾（完成）](#四十二spellmenu-功能收尾完成)
- [四十三、构建速度排查：磁盘、UBT 并行、.uproject vs .sln](#四十三构建速度排查磁盘ubt-并行uproject-vs-sln)
- [四十四、伤害全链路 + 两套属性回调](#四十四伤害全链路--两套属性回调)
- [四十五、GA 数据传输三阶段：Params → Spec → Context](#四十五ga-数据传输三阶段params--spec--context)
- [四十六、ASC 的身份：AbilityActorInfo 与双端初始化](#四十六asc-的身份abilityactorinfo-与双端初始化)
- [四十七、Debuff 功能完整实现：动态 GE + Context 三段接力](#四十七debuff-功能完整实现动态-ge--context-三段接力)
- [四十八、GAS 语义澄清：Source/Target、IsDead 守卫、类型系统](#四十八gas-语义澄清sourcetargetisdead-守卫类型系统)
- [四十九、状态型特效与委托生命周期](#四十九状态型特效与委托生命周期)
- [五十、UE 接口的 U 类与 I 类](#五十ue-接口的-u-类与-i-类)
- [五十一、灼烧期间不播 HitReact：Activation Blocked Tags 机制](#五十一灼烧期间不播-hitreactactivation-blocked-tags-机制)
- [五十二、三条链路总览：Debuff / DeathImpulse / Knockback](#五十二三条链路总览debuff--deathimpulse--knockback)
- [五十三、FireBolt 多火球生成 + 追踪（Homing）](#五十三firebolt-多火球生成--追踪homing)
- [五十四、网络复制实战：从「服务器对、客户端不对」到 Homing 修复](#五十四网络复制实战从服务器对客户端不对到-homing-修复)
- [五十五、ASC 输入三入口（Pressed / Held / Released）与任务回调时序](#五十五asc-输入三入口pressed--held--released与任务回调时序)
- [五十六、GameplayCue 的网络模型：预测与广播的双触发陷阱](#五十六gameplaycue-的网络模型预测与广播的双触发陷阱)
- [五十七、GameplayCue 的预测去重与回滚：key「只回原主」+ 回执对账](#五十七gameplaycue-的预测去重与回滚key只回原主-回执对账)
- [五十八、C++ 中文编码规矩（从 CLAUDE.md 迁入）](#五十八c-中文编码规矩从-claudemd-迁入)
- [五十九、动态 GE 的致命缺陷：无法网络复制（★重要）](#五十九动态-ge-的致命缺陷无法网络复制重要)
- [六十、ASC 复制的两套过滤机制（★修正第 59 章）](#六十asc-复制的两套过滤机制修正第-59-章)
- [六十一、投射物追踪的复制方案简化（SetReplicateMovement）](#六十一投射物追踪的复制方案简化setreplicatemovement)
- [六十二、长按电击蓝量耗尽 → `TargetASC == nullptr`：弱指针 + PendingKill](#六十二长按电击蓝量耗尽--targetasc--nullptr弱指针--pendingkill)
- [六十三、电击连锁只打敌人：多目标筛选与阵营判定](#六十三电击连锁只打敌人多目标筛选与阵营判定)
- [六十四、能力结束时的清理：位置决定一切（★ 本章最有价值）](#六十四能力结束时的清理位置决定一切-本章最有价值)
- [六十五、`0x80000003`：GameplayCue 参数里的等级只有 5 bit（★）](#六十五0x80000003gameplaycue-参数里的等级只有-5-bit)
- [六十六、主动能力 vs 被动能力：两条生命周期（★ 实现被动能力前的必读）](#六十六主动能力-vs-被动能力两条生命周期-实现被动能力前的必读)
- [六十七、技能槽位系统：InputTag 驱动的 UI 与装备链（★）](#六十七技能槽位系统inputtag-驱动的-ui-与装备链)
- [六十八、`ServerEquipAbility` 重写 + FastArray 标脏机制（★）](#六十八serverequipability-重写--fastarray-标脏机制)
- [六十九、被动技能特效：为什么不用 tag 事件，而用 Multicast RPC（★）](#六十九被动技能特效为什么不用-tag-事件而用-multicast-rpc)
- [七十、Decal 组件、Actor 载体与魔法阵指示器（★）](#七十decal-组件actor-载体与魔法阵指示器)
- [七十一、原生 Tag 结构体重排：技能树内 vs 技能树外（★）](#七十一原生-tag-结构体重排技能树内-vs-技能树外)
- [七十二、`WaitInputPress` 的真实触发链 + 法阵重现的根因（★）](#七十二waitinputpress-的真实触发链--法阵重现的根因)
- [七十三、鼠标光标按「是否指着敌人」显隐（★）](#七十三鼠标光标按是否指着敌人显隐)
- [七十四、法阵点位收集器：`GetGroundPoints` 的实现与坑（★）](#七十四法阵点位收集器getgroundpoints-的实现与坑)
- [七十五、自定义碰撞通道：从「圆环抖」到「只打地面」的射线（★）](#七十五自定义碰撞通道从圆环抖到只打地面的射线)
- [七十六、技能描述系统：文案公式、Debuff 几率与多火球追踪点分离（★）](#七十六技能描述系统文案公式debuff-几率与多火球追踪点分离)

---

> 2026-06-20，基于 Aura 项目实战总结

---

## 一、GAS 启动流程

```
游戏启动
  └─ AssetManager::StartInitialLoading()
       ├─ InitializeNativeGameplayTags()         — 注册所有 GameplayTag
       └─ UAbilitySystemGlobals::Get().InitGlobalData()
            ├─ 扫描 GameplayCueNotifyPaths 下的蓝图
            ├─ 缓存 TargetData 的 ScriptStruct
            └─ 注册 EffectContext 工厂（AllocGameplayEffectContext）
```

**关键配置**（`Config/DefaultGame.ini`）：

```ini
[/Script/GameplayAbilities.AbilitySystemGlobals]
+AbilitySystemGlobalsClassName="/Script/Aura.MyAbilitySystemGlobals"
+GameplayCueNotifyPaths=/Game/Blueprints/AbilitySystem/GameplayCueNotifies
+GameplayCueNotifyPaths=/Game/MyBlueprints/AbilitySystem/Enemy/Cue
```

`AbilitySystemGlobalsClassName` 指定自定义 Globals 子类（如果有自定义 EffectContext 必须配）。  
`GameplayCueNotifyPaths` 指定扫描 GameplayCue 蓝图的路径，不在路径里的 Cue 不会被识别。

---

## 二、角色生命周期


### 敌人

```
Constructor → CreateDefaultSubobject(ASC, AttributeSet)
  → AutoPossessAI 检查 AIControllerClass
    → 有值 → 自动创建 My_AuraAIController
        → Possess(Pawn)
            → PossessedBy()
                ├─ InitializeBlackboard
                ├─ RunBehaviorTree()          ← 行为树自动启动
                └─ 设置黑板值(RangeAttack/CombatDistance/HitReacting)
  → BeginPlay()
      ├─ My_InitAbilityActorInfo()
      ├─ InitializeDefaultAttribute()
      └─ GiveStartupAbilities()               ← 从 DataAsset 读
```

- **AutoPossessAI**：`PlacedInWorldOrSpawned` → 两种都自动创建；`PlacedInWorld` → 只关卡放置；`Spawned` → 只 SpawnActor；`Disabled` → 必须手动调 SpawnDefaultController
- **ASC 放 Pawn 上**：敌人死后无需保留属性
- **Ability 初始化走 DataAsset**：敌人通过 `My_DA_CharacterClassInfo` 的 `CommonAbility` + `CharacterClassInformation[CharacterClass].StartupAbilities` 赋予

### 玩家

```
PossessedBy() → My_InitAbilityActorInfo() → AddCharacterAbilities()
OnRep_PlayerState() → My_InitAbilityActorInfo()   ← 客户端走这条
```

- **ASC 放 PlayerState 上**：角色重生切关属性不丢；全客户端可见
- **PossessedBy 时才能拿到 PlayerState**，BeginPlay 时 GetPlayerState() 可能还是 nullptr

### PossessedBy / OnPossess / UnPossessed

| 函数            | 视角         | 时机              |
| ------------- | ---------- | --------------- |
| `PossessedBy` | Pawn       | Controller 接管了我 |
| `OnPossess`   | Controller | 我接管了 Pawn       |
| `UnPossessed` | Pawn       | Controller 释放了我 |
| `OnUnPossess` | Controller | 我释放了 Pawn       |

---


## 三、GAS 核心模块

| 模块                       | 作用                                 | 自定义                                       |
| ------------------------ | ---------------------------------- | ----------------------------------------- |
| **GameplayTags**         | 身份证号，所有通信的基本语言                     | `FMy_AuraGameplayTags`                    |
| **ASC**                  | 发动机，每个角色一个                         | `UMy_AuraAbilitySystemComponent`          |
| **AttributeSet**         | 属性表（血/蓝/攻/防），自动复制                  | `UMy_AuraAttributeSet`                    |
| **GameplayEffect**       | 配方，改变属性的方式                         | `My_GE_CauseDamage`                       |
| **GameplayAbility**      | 技能本体                               | `UMy_AuraDamageGameplayAbility`           |
| **ExeCalc**              | 自定义伤害计算公式                          | `My_ExeCalc_Damage`                       |
| **MMC**                  | 属性推导（如 MaxHealth = Vigor×10 + 100） | `My_MMC_MaxHealth`                        |
| **EffectContext**        | 伤害携带的额外数据包                         | `FMY_AuraGamePlayEffectContext`           |
| **GameplayCue**          | 特效/音效，Tag 映射到蓝图                    | `GC_FireBlast`                            |
| **AbilityTask**          | 异步等待节点                             | `PlayMontageAndWait`, `WaitGameplayEvent` |
| **GameplayEvent**        | Ability 内部信号（AnimNotify→逻辑）        | `Montage.Attack.1`                        |
| **Cost/Cooldown**        | 消耗和冷却，本质也是 GE                      | `GE_Cost_FireBlast`                       |
| **AbilitySystemGlobals** | 全局工厂 + Cue 路径                      | `UMyAbilitySystemGlobals`                 |

---


## 四、一次攻击的完整数据流

```
Ability::ActivateAbility()
  ├─ MakeEffectContext()
  │   → 创建 FMY_AuraGamePlayEffectContext { bCriticalHit, bBlockedHit }
  │
  ├─ MakeOutgoingSpec(My_GE_CauseDamage, Level, Context)
  │   → 创建 FGameplayEffectSpec（伤害数据包）
  │
  ├─ SetByCaller(Damage.Fire, 50)       ← 运行时填伤害值
  │
  ├─ ApplyToTarget(Spec, TargetASC)
  │   → 触发 My_GE_CauseDamage 蓝图
  │       └─ ExeCalc::Execute()
  │           ├─ Spec.GetSetByCallerMagnitude(Damage.Fire) → 50
  │           ├─ IsCriticalHit(Context) → true
  │           ├─ SourceAttr->GetAttackPower() → 25
  │           ├─ TargetAttr->GetArmor() → 8
  │           └─ TargetAttr->SetHealth(Health - Damage)
  │
  └─ ──── 网络 ────→ 客户端
        ├─ Attribute(Health) — 自动复制（GAS 内置）
        └─ Context(bCriticalHit) — 手写 NetSerialize（你的自定义）
              ↓
         UI: 扣血+暴击黄字+GameplayCue 特效
```

---

## 五、数据传递方式对比

### SetByCaller — 传数值（最常用）

**适用**：伤害值、概率、系数、时长。**复制：自动随 GE Spec**。

- GE 蓝图配置：Modifier → MagnitudeCalculationType = SetByCaller，Tag = Damage.Fire
- C++ 填值：`SpecHandle.Data->SetSetByCallerMagnitude(DamageTag, Value)`
- ExeCalc 读取：`Spec.GetSetByCallerMagnitude(DamageTag)`

### MMC — 属性推导

**适用**：值需要从属性动态计算（如 MaxHealth = Vigor×10 + 100）。  
**复制：结果就是 Attribute 值本身，自动复制。**

```cpp
float CalculateBaseMagnitude(const FGameplayEffectSpec& Spec) const
{
    GetCapturedAttributeMagnitude(VigorDef, Spec, Params, Vigor);
    return 100.0f + 8.0f * Vigor + 10.0f * PlayerLevel;
}
```

### ExeCalc — 全手动计算

**适用**：复杂公式（暴击翻倍+护甲减伤+元素克制）。GE 的 Modifiers 全部跳过，一切你手写。

```cpp
void Execute(...)
{
    float Damage = Spec.GetSetByCallerMagnitude(DamageType);
    if (IsCriticalHit(Context)) Damage *= 2;
    Damage -= TargetAttr->GetArmor();
    TargetAttr->SetHealth(Health - Damage);
}
```

### EffectContext — 传自定义字段

**适用**：bool/Class/Actor/Vector 等复杂类型。**复制：必须手写 NetSerialize**。

- 头文件声明：`FMY_AuraGamePlayEffectContext` 继承 `FGameplayEffectContext`，加 UPROPERTY 字段
- NetSerialize：用位标记法 — 服务器先发 9bit"菜单"，客户端按菜单读，跳过空字段节省带宽
- 全局注册：`MyAbilitySystemGlobals::AllocGameplayEffectContext()` 返回自定义类型
- 蓝图桥接：在 `My_AuraAbilitySystemLibrary` 里包 BlueprintCallable

### TargetData — 目标数据

**适用**：AOE 多目标、鼠标指向位置。**复制：Ability 内置网络通道自动同步。**

### GameplayEvent — Ability 内部信号

**适用**：AnimNotify → Ability 逻辑。**不复制**，只在本 Ability 实例内广播。

```cpp
// Montage AnimNotify 触发 → WaitGameplayEvent 等待
SendGameplayEvent("Montage.Attack.1");
```

---

## 六、GE 三种计算方式

```
GE 蓝图 Modifier 配置（三选一或组合）:

  SetByCaller    → GAS 直接从 Tag 取值，不改动（你填 50 就是 50）
  MMC            → GAS 调你的 C++ 类，读属性+算，返回一个 float
  ExeCalc        → GAS 完全放手，Modifiers 全跳过，你全包
```

**关键理解**：GE 就是一张配置表，**Apply 那一刻才触发计算**。Apply 前 Source 已知（施法者），Apply 时 Target 才知道（被打的）。

---

## 七、Source vs Target vs Server vs Client

```
Source  = 攻击者/施法者（游戏角色）
Target  = 受击者（游戏角色）
Server  = 运算权（权威计算）
Client  = 表现权（UI/特效/音效）

两对完全正交的概念。
```

- 服务器持有所有人属性，读 Source → 算 → 改 Target → 复制到所有客户端
- Attribute 传"结果"（血剩多少），Context 传"过程标签"（暴击/格挡），客户端需要两者做表现

---

## 八、C++ 与蓝图的职责分工

| C++                                | 蓝图                         |
| ---------------------------------- | -------------------------- |
| 数据结构定义（EffectContext、AttributeSet） | 能力流程（Montage→Wait→伤害→End）  |
| 复杂计算（ExeCalc、MMC）                  | 节点连线/时序/条件分支               |
| 网络序列化（NetSerialize）                | 数值配置（DamageEffectClass 选取） |
| 蓝图可调的工具函数（GetSpawnLocations）       | 策划快速迭代，不用改 C++             |

**GAS 设计哲学**：C++ 做引擎，蓝图做配表 + 流程。UGameplayAbility 基类是纯框架，不包含任何伤害/治疗逻辑。

---

## 九、BlueprintCallable vs BlueprintPure

|      |              Callable              |              Pure             |
| ---- | :--------------------------------: | :---------------------------: |
| 执行引脚 |            有白色 Execute ▶           |            无，直接数据连线           |
| 副作用  |                 可以有                |              不应有              |
| 节点颜色 |                 蓝色                 |               绿色              |
| 例子   | `GetSpawnLocations()`（做 LineTrace） | `GetRandomMinionClass()`（纯取值） |

---

## 十、GameplayCue 注意事项

- Ability 蓝图里直接 SpawnSystem → **只有服务器能看到，客户端看不见**
- 正确做法：Ability 带 `GameplayCue.xxx` Tag → GAS 通知所有客户端执行 `GC_xxx` 蓝图
- `GC_xxx` 蓝图放 `GameplayCueNotifyPaths` 配置的路径下
- 新建 Cue 不在已有路径下 → 必须加新路径到 DefaultGame.ini

---

## 十一、关键踩坑

1. **UE5.5 Duplicate 蓝图 Bug**：复制蓝图时 CreateDefaultSubobject 组件可能不正确继承，导致 AttributeSet 为 nullptr→崩溃。必须从 C++ 父类右键 Create Blueprint
2. **敌人 Ability 初始化**：走 DataAsset（`CharacterClassInfo`），不调 `AddCharacterAbilities()`
3. **FBlackboardKeySelector**：自定义 BTTask 必须在 `InitializeFromAsset` 中调 `ResolveSelectedKey`
4. **GBK 编码**：C++ 文件是 GBK，不能直接用 Edit/sed 改中文注释
5. **单例模式的 GameplayTags**：同一个 Tag 注册两次会导致冲突

## 十二、UI 架构：HUD → WidgetController → Widget（完整版）

### 核心分层

```
① ASC（数据层）     → 属性变化触发委托
② WidgetController（翻译层）→ GAS 原生委托→自定义委托（蓝图可用）
③ Widget（显示层）   → 蓝图绑定、更新 UI
```

### 为什么需要中间层（委托桥接）

GAS 内置 `GetGameplayAttributeValueChangeDelegate` 返回 **C++ 原生多播委托**（DECLARE_MULTICAST_DELEGATE），蓝图不能直接绑定。  
必须用 WidgetController 将 C++ 原生委托 → `BlueprintAssignable` 动态委托。

```
ASC 原生委托（蓝图不可见）
  → AddLambda → OnHealthChanged.Broadcast(Data.NewValue)
    → 蓝图 Bind Event → SetPercent/SetText
```


### 继承层级

```
AHUD
└── AMy_AuraHUD                            ← 管理器：创建 Widget + WidgetController
      \ 持有: OverlayWidget, OverlayWidgetController, MenuWidgetController

UObject
├── UMy_AuraWidgetController               ← 基类：持有 PC, PS, ASC, AS
│     \ 方法: SetWidgetControllerParams / BroadcastInitiaValues / BindCallbacksToDependencies
│     ├── UMy_OverlayWidgetController      ← 玩家主 HUD：Health/Mana + 消息
│     │     \ 委托: OnHealthChanged, OnMaxHealthChanged, OnManaChanged, OnMaxManaChanged
│     └── UMy_AttributeMenuWidgetController ← 属性面板：所有属性详细信息
│           \ 委托: OnAttributeInfo

UUserWidget
└── UMy_AuraUserWidget                     ← 所有 Widget 基类
      \ 持有: TObjectPtr<UObject> WidgetController
      \ 方法: SetWidgetController() → 存引用 + 触发 BP 事件 WidgetControllerSet()
      \ BP 子类: My_BP_OverlayWidget, My_WBP_EnemyHealthBar
```


### 玩家完整流程

#### 初始化阶段

1. **PlayerState 构造**（My_AuraPlayerState.cpp:15-20）  
   `CreateDefaultSubobject<ASC>` + `CreateDefaultSubobject<AS>`，所有属性初值 = 0
2. **PossessedBy / OnRep_PlayerState**（Aura_Character.cpp:33/49）  
   → `My_InitAbilityActorInfo()`
   - `InitAbilityActorInfo(PlayerState, this)`（:67）告诉 ASC Owner=PS, Avatar=Character
   - `AbilityActorInfoSet()`（:70）绑 GE 应用回调 → RPC（只影响消息 UI）
   - 从 PS 拷贝 ASC/AS 指针（:73-74）
   - **`HUD->InitOverlay(PC, PS, ASC, AS)`（:85）** ← 关键入口
   - `InitializeDefaultAttribute()`（:91）应用初始 GE
3. **HUD::InitOverlay()**（My_AuraHUD.cpp:33-54）：
   - `CreateWidget` 创建 Widget（:39）
   - `GetOverlayWidgetController` 创建 Controller → `BindCallbacksToDependencies()` 绑定 ASC 委托（:16）
   - `Widget->SetWidgetController(OWC)` 关联 Widget 与 Controller（:47）  
     → 触发蓝图 `WidgetControllerSet()` 事件，蓝图里 Bind Event
   - `BroadcastInitiaValues()` 推送当前值（:50）

#### 运行时阶段

1. GE 修改属性 → `PreAttributeChange()`（My_AuraAttributeSet.cpp:82）钳制
2. GAS 内部触发 `GetGameplayAttributeValueChangeDelegate`
3. WidgetController Lambda 收到 → `OnHealthChanged.Broadcast(NewValue)`（My_OverlayWidgetController.cpp:29）
4. Widget 蓝图收到 → 更新血条/文字
5. `PostGameplayEffectExecute()`（AS.cpp:104）
   - 处理 IncomingDamage → SetHealth → 可能再次触发委托
   - 致死判定：`CombatInterface->Die()`
   - 受击标签：`TryActivateAbilitiesByTag(HitReact)`
   - 伤害数字：`ShowDamageText()` → PC RPC 显示

#### 消息 UI 走不同路线

1. GE 应用 → `OnGameplayEffectAppliedDelegateToSelf`（仅服务端触发）
2. `ClientEffectApplied` RPC（My_AuraAbilitySystemComponent.cpp:22-31）
3. 客户端提取 AssetTags → `EffectAssetTags.Broadcast(TagContainer)`
4. WidgetController Lambda 检查 Message 标签（OverlayWidgetController.cpp:52-73）
5. `OnMessageWidgetRow.Broadcast(Row)` → 消息 Widget 显示

### 敌人流程（自身兼任 WidgetController）

**BeginPlay()**（Enemy_Characte.cpp:104-145）：

```
① My_InitAbilityActorInfo()
     → InitAbilityActorInfo(this, this)   ← Owner=Avatar=自己
     → AbilityActorInfoSet()
     → InitializeDefaultAttribute()        ← 从 DataAsset 根据职业/等级选 GE

② UWidgetComponent->GetUserWidgetObject()
     → AuraUserWidget->SetWidgetController(this)   ← 敌人自己是 Controller
       → 触发蓝图 WidgetControllerSet() → Bind Event OnHealthChanged

③ ASC->GetGameplayAttributeValueChangeDelegate(Health).AddLambda(   :123
       [this](auto& Data) { OnHealthChanged.Broadcast(Data.NewValue); }
   )
   ASC->GetGameplayAttributeValueChangeDelegate(MaxHealth).AddLambda( :128)

④ OnHealthChanged.Broadcast(当前值)     :134  推初始值
   OnMaxHealthChanged.Broadcast(当前值)  :135
```


### 玩家 vs 敌人对比

|                  | 玩家                                      | 敌人                                  |
| ---------------- | --------------------------------------- | ----------------------------------- |
| ASC/AS 位置        | PlayerState（跨关卡存活）                      | Character 自身 CreateDefaultSubobject |
| WidgetController | UMy_OverlayWidgetController（独立 UObject） | AEnemy_Characte 自身（this）            |
| 委托绑定             | BindCallbacksToDependencies()           | BeginPlay 里手写 Lambda                |
| HUD              | AMy_AuraHUD 管理                          | 无（WidgetComponent 直接挂角色上）           |
| 委托声明             | OverlayWidgetController.h:52-61         | Enemy_Characte.h:41-45（同一类型）        |
| 调用时机             | PossessedBy / OnRep_PlayerState         | BeginPlay                           |


### 所有委托速查

| 委托                                      | 类型                  | 定义位置                               | 触发者                           | 绑定者                            |
| --------------------------------------- | ------------------- | ---------------------------------- | ----------------------------- | ------------------------------ |
| GetGameplayAttributeValueChangeDelegate | C++ 原生              | GAS 内置                             | ASC 内部自动                      | WidgetController 的 AddLambda   |
| OnHealthChanged                         | BlueprintAssignable | OverlayWidgetController.h:52       | WidgetController/Enemy        | Widget 蓝图 WidgetControllerSet  |
| EffectAssetTags                         | C++ 原生              | My_AuraASC.h                       | ClientEffectApplied RPC       | OverlayWidgetController Lambda |
| OnMessageWidgetRow                      | BlueprintAssignable | OverlayWidgetController.h:64       | OverlayWidgetController       | 消息 Widget 蓝图                   |
| OnAttributeInfo                         | BlueprintAssignable | AttributeMenuWidgetController.h:30 | AttributeMenuWidgetController | 属性面板 Widget 蓝图                 |

### WidgetController 四个参数

`FMY_WidgetControllerParams` 打包 PC, PS, ASC, AS。当前**实际只用到了 ASC 和 AS**。  
PC 和 PS 是预留的（读玩家等级、控制输入等），存了但未使用。

### 为什么不能在 BeginPlay 初始化 UI

- 客户端 BeginPlay 时 PlayerState 可能还没网络复制过来
- PossessedBy（服务端）和 OnRep_PlayerState（客户端）时四个参数才都有效
- 敌人的 BeginPlay 可以——因为 ASC/AS 是自己 CreateDefaultSubobject 的，不依赖网络

### GE 执行顺序与委托触发

```
① PreAttributeChange(Attribute, NewValue)  — 可修改 NewValue（钳制用）
② GAS 写入属性值                            — 触发 GetGameplayAttributeValueChangeDelegate
③ PostAttributeChange(Attribute, Old, New) — 项目未使用
④ PostGameplayEffectExecute(Data)          — IncomingDamage / SetHealth（可能再次触发②）
```


### GAS 上下文结构速查

| 结构                             | 一句话                                              | 位置                        |
| ------------------------------ | ------------------------------------------------ | ------------------------- |
| FAbilityActorInfo              | ASC 的 "我是谁"（Owner, Avatar, PC）                   | ASC 内部                    |
| FGameplayEffectContext         | GE 的 "谁打的"（Instigator, HitResult）                | GE Spec 内部                |
| FGameplayEffectSpec            | GE 完整数据包（等级、Tag、Modifiers、Context）               | 应用 GE 时                   |
| FGameplayEffectModCallbackData | PostGE 回调参数（EffectSpec + EvaluatedData + Target） | PostGameplayEffectExecute |
| FMy_EffectProperties           | 从上面提取的简化版（Source/Target 角色+ASC）                  | AS.cpp:176                |
| FOnAttributeChangeData         | 属性变了多少（OldValue, NewValue, Attribute）            | Lambda 参数 Data.NewValue   |

### TSubclassOf vs TObjectPtr

```cpp
UPROPERTY(EditAnywhere)
TSubclassOf<UMy_AuraUserWidget> OverlayWidgetClass;  // 配方：蓝图里选"哪个类"

UPROPERTY()
TObjectPtr<UMy_AuraUserWidget> OverlayWidget;         // 蛋糕：运行时 CreateWidget 造出来的实例
```

### PlayerState 和 PlayerController 在 GAS 中的角色

- **PlayerState** = 替身。Characters 会销毁，PS 跨关卡存活，ASC/AS 放 PS 上不丢
- **PlayerController** = 执剑人。处理输入、拥有 HUD、有网络权限发 RPC
- **HUD** 由 GameMode 的 HUDClass 配置，引擎自动 spawn 并挂到 PlayerController，不需要手动创建

### MVVM 简介

Model-View-ViewModel，UE5.5 成熟。把手动委托翻译自动化：

- 变量标记 `FieldNotify` → 引擎自动通知
- Widget 属性右键 Create Binding → 选 ViewModel 变量
- 不需要自定义委托、不需要 Lambda 转发、不需要 BroadcastInitiaValues
- ViewModel 本质上就是 WidgetController，只是通知机制从手动变为引擎自动

### 初始值推送的必要性

`GetGameplayAttributeValueChangeDelegate` 只在值**变化**时触发。初始化时属性已是 100，  
Widget 绑定时不会收到回调。所以必须手动 `BroadcastInitiaValues()` 推一次当前值。  
`BindCallbacksToDependencies` = 管线（管将来），`BroadcastInitiaValues` = 快照（推当前）。


### 两种调用时机模式

`BindCallbacksToDependencies` 和 `BroadcastInitiaValues` 都在 **HUD** 里调用，但推送初始值的时机不同：

**Overlay（常驻 HUD）— C++ 侧全包**（My_AuraHUD.cpp:33-54）：

```
InitOverlay()
  ├─ GetOverlayWidgetController()  → BindCallbacksToDependencies()  // 绑管线
  ├─ Widget->SetWidgetController(OWC)                               // Widget 关联 Controller
  └─ OWC->BroadcastInitiaValues()                                   // 推快照（HUD 初始化时立即推）
```

Overlay 常驻显示，HUD 初始化时 Widget 已创建好，所以在 C++ 里直接推初始值。

**AttributeMenu（按需打开的面板）— BP 侧推快照**（My_AuraHUD.cpp:21-29）：

```
GetMenuWidgetController()
  └─ BindCallbacksToDependencies()   // 只绑管线，不推快照

// 蓝图 Widget 的 Construct 事件：
Construct
  ├─ SetWidgetController(MenuWidgetController)   // 关联 Controller
  └─ BroadcastInitiaValues()                     // 推快照（Widget 构造时才调）
```

Menu 是按需打开的面板，HUD 只负责创建 Controller + 绑回调。`BroadcastInitiaValues` 推迟到蓝图层 Widget 的 `Construct` 里调用——Menu 打开时才推当前值，避免提前推送没人听的广播。

**总结**：两种方式本质一样，只是**快照推送的时机不同**——常驻 UI 在 HUD 创建时推，按需 UI 在 Widget 构造时推。

---

## 十三、virtual vs BlueprintNativeEvent vs BlueprintImplementableEvent vs BlueprintCallable

| 关键字           | C++ 默认实现 | BP 可调 |  BP 可覆盖  | 适用场景            |
| ------------- | :------: | :---: | :------: | --------------- |
|               |    ✅ 有   |   ✅   |     ❌    | 逻辑固定，所有类型一样     |
|               |   ✅ 有()  |   ✅   |     ✅    | C++ 给默认，BP 可选覆盖 |
|               |    ❌ 无   |   ✅   |   ✅(必须)  | 纯表现层，C++ 不管     |
| 无 UFUNCTION 的 |    ✅ 或   |   ❌   | ✅(C++子类) | 纯 C++ 内部调用      |

**核心区别**： = C++ 子类可重写， = BP 子类也可重写。UE 的 UFUNCTION 会自动生成 virtual，所以接口函数不加 virtual 也是虚函数。

---

## 十四、Live Coding 与 CDO 缓存

### CDO (Class Default Object)

每个 UClass 启动时创建的一个模板对象，BP 编译后的字节码、属性绑定、所有 C++ 属性偏移量全固化在里面。

### 内存布局

C++ 对象在内存中是一段连续字节，父类成员在前，子类成员在后。BP 编译时记的是**硬偏移量**而非属性名。

### 为什么有时 Live Coding 可以，有时不行

| 能 Hot Reload | 不能（必须重启编辑器）           |
| ------------ | --------------------- |
| 函数体  修改      | 增删 UPROPERTY          |
| 新增未被引用的属性    | 增删 UFUNCTION / 虚函数    |
| Tag 增删       | 修改类继承层级               |
|              | **基类改动**（所有子类 CDO 全脏） |

**根因**：Live Coding 只 patch 内存中的 C++ 类，不重建 BP 的 CDO。类布局变化时 CDO 里的旧偏移量指向错误位置，导致"missing property"。

---

## 十五、接口在游戏开发中的使用

### 什么时候用接口

一个信号：**你写代码时发现自己在问"这个东西是什么类型？"**。

三类典型场景：

1. **调用方不关心你是谁，只关心你能做什么**
   - ExeCalc 读等级：
   - 比  强——不依赖具体类
2. **完全不相关的类型共享同一个行为**
   - 角色、木桶、可破坏门都需要 ，但不可能共享一个基类
3. **蓝图避免 Cast 地狱**
   - vs 每个类型写一个分支

### 什么时候不用接口

接口**不能有成员变量、不能有非虚函数体、不能有构造函数逻辑**。数据（ASC, AttributeSet）和通用逻辑（InitAbilityActorInfo）必须放基类。

### 接口两种声明方式的影响

# 0 "<stdin>"

# 0 "<built-in>"

# 0 "<command-line>"

# 1 "<stdin>"

### GAS 项目不一定需要额外伤害接口

UE 内置的  已经提供 。只要所有会受伤的东西都挂 ASC， 通过  统一处理，不需要 。只有无 ASC 的东西（如简单木桶）才考虑新接口。

### 实际开发节奏

前期不急着设计接口 → 类型多了 Cast 写到痛 → 自然知道该抽什么。但以下接口建议早期就写：**伤害/受伤**、**交互系统**、**存档/读档**。UE 引擎本身的 、 就是这个思路。

---

## 十六、GA 实例化策略（Instancing Policy）

### 三种策略

| 策略                      | 实例             | 生命周期       | 变量持久化   |   能用 EndAbility？  |
| ----------------------- | -------------- | ---------- | ------- | :---------------: |
| `NoInstancing`          | 无，跑在 CDO 上     | 永久(CDO)    | N/A     |         ❌         |
| `InstancedPerExecution` | 每次激活新建 UObject | 新实例，旧实例挂起  | ❌ 天然归零  |     ✅ 调不调都能再激活    |
| `InstancedPerActor`     | 每个 Actor 一个    | 跟 Actor 同寿 | ✅ 保留上次值 | **必须调**，否则不允许多次激活 |

### ASC 内部视角

```
InstancedPerExecution:
  ASC
  └── AbilitySpec(SummonTag)
        ├── 实例 A（第一次激活，已 End）
        ├── 实例 B（第二次激活，已 End）
        └── 实例 C（第三次激活，活跃中）

InstancedPerActor:
  ASC
  └── AbilitySpec(SummonTag)
        └── 唯一实例（每次激活复用，变量不重置）
```

### 为什么 EndAbility 不会让 delegate 失效

**核心事实**：蓝图的 `AddDynamic`（Assign Delegate 节点）是 **UObject 强引用**。目标对象只要被引用就不会被 GC。

```
小兵 Actor → OnDestroyed delegate → AddDynamic(GA 实例)
                                        ↑
                                 强引用，GA 实例引用计数+1
```

`EndAbility` 做的事：通知 ASC "这次激活周期结束了"，改了一个状态标记。**不删除 UObject，不释放内存。**

GA 实例的生命周期由 GC 决定，不由 `EndAbility` 决定。只要还有 UObject 持有它的强引用，它就活着。

### Summon GA 实例生命周期（InstancedPerExecution）

以 Summon GA 为例，实战验证：

```
第一次激活:
  ASC 建实例 A → Spawn 5 只小兵 → 每只 OnDestroyed 强引用 A
  → EndAbility（或不调）→ ASC 标记 A 不活跃
  → 5 只小兵活着 → 5 个强引用指向 A → GC 不收 A
  → 某只小兵死 → delegate 触发 → IncreaseMinionCount(-1) → 正常执行
  → 5 只全死 → 所有引用释放 → A 被 GC

第二次激活（MinionCount < 5，BT 再调 TryActivateAbilitiesByTag）:
  ASC 建新实例 B → SpawnLocationIndex 天然为 0 → 和第一次完全一致
```

A 和 B 各自独立，互不干扰。**教程用 `InstancedPerExecution` + False 分支不加 EndAbility 是对的**。

### InstancedPerActor 的额外代价

切到 `InstancedPerActor` 后需要手动处理两件事：

1. **变量持久化**：`SpawnLocationIndex` 第一次激活后 = 5，第二次还是 5。必须在 `K2_ActivateAbility` 开头手动归零
2. **必须 EndAbility**：唯一实例还处于 Active 状态时，`TryActivateAbilitiesByTag` 判定已激活，跳过不执行

**选择建议**：如果 GA 需要绑 delegate 等异步回调，两种策略都可以——`InstancedPerExecution` 更省事（变量自动归零、不需要 EndAbility），`InstancedPerActor` 适合需要跨激活持久保存状态的场景。

---

## 十七、Lyra 武器射击流程与 GAS 预测机制

> 2026-06-24，对比 Lyra Hitscan 方案与项目 My_ 投射物方案

### 17.1 四种 GAS Ability 网络配置

C++ 构造函数中设置的四个属性（Lyra 的  基类）：

# 0 "<stdin>"

# 0 "<built-in>"

# 0 "<command-line>"

# 1 "<stdin>"

| 配置                 | 含义                     | Lyra 选择                       |
| ------------------ | ---------------------- | ----------------------------- |
| ReplicationPolicy  | Ability Spec 要不要复制到客户端 | ReplicateNo（GiveAbility 提前授权） |
| InstancingPolicy   | 每次激活 new 还是复用          | InstancedPerActor（需要存成员变量）    |
| NetExecutionPolicy | Ability 代码在哪端执行        | **LocalPredicted**（两端都跑）      |
| NetSecurityPolicy  | 谁有权发起激活                | ClientOrServer（玩家按鼠标发起）       |

### 17.2 GAS 预测覆盖范围

GAS 预测只覆盖  内通过 ASC API 做的操作：

**本质**：GAS 预测 = 客户端提前改 Attribute 值，等服务器 Attribute 复制回来比对，不一致就自动回滚。  
Actor 生成不在预测范围内，UActorChannel 只做"服务器生成 → 自动复制到客户端"。

### 17.3 Lyra 完整开枪流程（自动步枪）

### 17.4 为什么 Lyra 用 Hitscan 而不是投射物

**Hitscan** = 瞬时射线检测（LineTrace），弹道飞行时间 = 0ms。

GAS 预测模型天然适配瞬时操作：开枪 → 0ms 命中 → Apply GE → GAS 预测接管。  
投射物有"飞行中"状态（300ms），这段时间 GAS 帮不了你——弹道预测、碰撞预测都得自己写。

Lyra 不做投射物不是偷懒，是刻意回避了投射物预测的复杂性。  
如果 Lyra 要做火箭筒，需要上"Client-Fakey, Server Auth"方案。

### 17.5 客户端预测 vs 服务器权威

|             | Lyra Hitscan | My_版（投射物）     | Client-Fakey（工业PvP）     |
| ----------- | ------------ | ------------- | ----------------------- |
| 弹道 Actor    | 无            | 有             | 有（3类：Client/Server/Sim） |
| bReplicates | —            | true          | **false**（都不复制）         |
| 客户端感知延迟     | 0ms          | ≈RTT/2        | 0ms（本地假弹）               |
| 特效播放        | 本地直接播        | Multicast RPC | 各端独立播                   |
| 伤害          | 服务器 Apply GE | 服务器 Apply GE  | 服务器 Apply GE            |
| 适用          | PvP 射击       | PvE ARPG      | PvP 弹道武器                |

### 17.6 My_版 HasAuthority() 是否多余

**不多余，必须保留**。原因：

- Actor 生成必须服务器权威，即使设了 LocalPredicted，客户端 SpawnActor 也不会自动复制到服务器
- 投射物碰撞必须在服务器算伤害，客户端只依赖 Actor 复制看位置
- PvE ARPG 不需要客户端预测弹道——100ms 延迟感知不到

### 17.7 输入排队机制（ProcessAbilityInput）

**不是 GAS 内置，是 Lyra 自己写的**。GAS 内置只有 PressInputID/ReleaseInputID（数字 ID）。

Lyra 新增：GameplayTag 匹配 + 三个数组（Pressed/Held/Released）+ 激活策略枚举 + ProcessAbilityInput。

排队原因：

1. 防止同帧按下+松开导致 WaitInputRelease 丢失
2. 保证 InputPressed 标记在 TryActivateAbility 之前设置
3. 统一"激活新实例 vs 传事件给已激活实例"的判断入口

### 17.8 TargetData 流程与 RPC 数量

一次开枪涉及 2 条 GAS 内置 RPC：

Attribute 复制是 UActorChannel 的一部分，不是独立 RPC。

### 17.9 Lyra 的 UnconfirmedHitMarkers

Lyra 自定义的命中标记预测系统——客户端 Trace 命中后立刻显示"命中标记"UI，  
等服务器 ClientConfirmTargetData 回来后清理或撤回。和 GAS 伤害预测是两套独立系统。

### 17.10 选择建议

- PvE ARPG → My_版方案（服务器生成投射物 + Actor 复制 + Multicast RPC）— 简单够用
- PvP 射击 → 优先考虑 Hitscan（Lyra 方案），实在需要弹道才上 Client-Fakey
- Client-Fakey：三种投射物分开（Client/Server/Sim），bReplicates=false，对象池，服务器只跑碰撞不跑 VFX

---

## 十八、Model→Controller→Widget 委托架构深度解析

### 18.1 两条数据流的本质差异

项目中存在两条 UI 数据流，复杂度不同：

|       | 属性变化（健康/法力）          | 能力信息（图标/输入绑定）               |
| ----- | -------------------- | --------------------------- |
| 委托数量  | 2 个                  | 3 个                         |
| 数据性质  | **持续流**（GE 随时修改属性）   | **一次性事件**（GiveAbility 只调一次） |
| 监听方式  | 系统内置，永久监听            | 自己写，需处理时序竞态                 |
| 复杂度来源 | 翻译层（Tag→Widget 数据格式） | 时序竞态 + 翻译层                  |

### 18.2 属性变化：2 委托 = 工业标准

```
ASC (Model)
  │ OnGameplayEffectAppliedDelegateToSelf（系统委托，永久监听）
  ▼
OverlayWidgetController (中间层)
  │ 翻译：FGameplayEffectSpec → float NewValue
  │ 广播自定义委托
  ▼
UserWidget
  │ OnHealthChanged (蓝图委托) → 更新 UI
```

- 系统委托是**流式的**——绑定一次，后续所有 GE 修改都自动触发
- `BroadcastInitiaValues()` 手动推当前值兜底
- **这套就是 Lyra 的做法，工业标准**

### 18.3 能力信息：为什么多了第 3 个委托

能力授予（`GiveAbility`）只在初始化时调一次，**错过就没有第二次通知**。存在时序竞态：

```
情况 A：GiveAbility 先执行，Controller 后创建
  → OnAbilityGiven 已广播 → Controller 错过了
  → 需要标志位兜底

情况 B：Controller 先创建，GiveAbility 后执行
  → 绑定委托 → 等通知 → 收到后处理
  → 正常路径
```

所以多了 `OnAbilityGiven`——它不是一个"翻译层"，而是一个**时钟同步信号**：

```
AddCharacterAbilitiesFromASC
    │ Broadcast OnAbilityGiven（时钟信号——"能力给好了"）
    ▼
OnInitializeStartupAbilities（Controller 回调）
    │ 绑定 Fmy_ForEachAbility::BindLambda(...)
    │ 调用 ASC->ForEachAbility(OnEachAbility)
    ▼
ForEachAbility 内部（安全遍历 + FScopedAbilityListLock）
    │ Execute(每个 AbilitySpec)
    ▼
Lambda：查 AbilityDA → 组装 FMy_AuraAbilityInfo → Broadcast OnAbilityInfo
    ▼
Widget 接收 OnAbilityInfo → 更新 UI
```

### 18.4 三个委托的职责

| 委托                   | 方向  | 类型 | 职责                                 |
| -------------------- | --- | -- | ---------------------------------- |
| `OnAbilityGiven`     | M→C | 多播 | 时钟信号——解决"谁先谁后"的时序问题                |
| `Fmy_ForEachAbility` | M→C | 单播 | 回调参数——安全遍历（FScopedAbilityListLock） |
| `OnAbilityInfo`      | C→W | 多播 | 翻译层——组装好的 AbilityInfo 传给 Widget    |

单播委托用 `Execute` 不用 `Broadcast` 的原因：单播只有一个接收者，`Bind` + `Execute` 语义更准确。

### 18.5 Fmy_ForEachAbility 为什么是局部变量

```cpp
Fmy_ForEachAbility OnEachAbility;  // 栈上创建
OnEachAbility.BindLambda([...]{...});
AuraASC->ForEachAbility(OnEachAbility);  // 同步执行，用完即弃
// 函数返回，OnEachAbility 销毁——安全
```

`ForEachAbility` 是**同步**的——当场遍历、当场 Execute。局部变量在整个调用期间存活，函数返回后才销毁，不存在悬垂引用。

### 18.6 工业上的替代方案

**方案一：分阶段初始化（最常用）**

从流程上保证 UI 一定在 Ability 之后创建：

```
BeginPlay → Init ASC → GiveAbility → Set bReady = true
                                      → Create UI / WidgetController
                                      → 检查 bReady（永远 true，不需要委托）
```

很多项目就这么干——靠游戏流程消除时序，代码里根本不需要 `OnAbilityGiven`。

**方案二：标志位 + 委托兜底（本项目）**

保证不了创建顺序时（多人、动态加载、网络复制）就用这套。UE 源码里自己也是这么写的，`UAbilitySystemComponent::OnRegister` 里一堆类似模式。

**方案三：MVVM / ViewModel**

UE5.1 有 `UMVVMViewModelBase`，但 GAS 项目几乎没人用——GAS 委托体系太成熟了，硬套 ViewModel 反而多一层胶水。WidgetController 就是 UE 社区约定俗成的 "ViewModel"，只是没叫这名字。

### 18.7 委托速查

|     | 单播                                      | 多播                              |
| --- | --------------------------------------- | ------------------------------- |
| 声明  | `DECLARE_DELEGATE`                      | `DECLARE_MULTICAST_DELEGATE`    |
| 绑定  | `BindStatic / BindUObject / BindLambda` | `Add / AddUObject / AddDynamic` |
| 调用  | `Execute()` / `ExecuteIfBound()`        | `Broadcast()`                   |
| 接收者 | 1 个                                     | N 个                             |

### 18.8 RAII 锁

```cpp
FScopedAbilityListLock ActiveScopeLock(*this);  // 构造 = 锁定
for (...) { ... }
// 析构 = 自动解锁（return / 异常都安全）
```

**必须给变量名**——无名临时对象会在本行结束就析构，等于没锁。

---

## 十九、InputTag → Ability 激活完整链路

### 19.1 链路总览

```
物理按键（RMB）
  → Enhanced Input Action
    → InputConfig DataAsset（FAuraInputAction: InputAction → InputTag）
      → UAuraInputComponent::BindAbilityActions()
        → PlayerController::AbilityInputTagHeld(InputTag)
          → ASC::AbilityInputTagHeld(InputTag)
            → 遍历 GetActivatableAbilities()
            → Spec.DynamicAbilityTags.HasTagExact(InputTag) 匹配
              → TryActivateAbility() → 能力激活
```

### 19.2 三层映射关系

| 层               | 做什么                          | 代码位置                                                                   |
| --------------- | ---------------------------- | ---------------------------------------------------------------------- |
| **InputConfig** | 物理按键 → InputTag              | `AuraInputConfig.h:11-20`，`FAuraInputAction` 结构体                       |
| **ASC 匹配**      | InputTag → AbilitySpec       | `AuraAbilitySystemComponent.cpp:95-110`，`AbilityInputTagHeld()`        |
| **UI 槽位**       | AbilitySpec → InputTag（反过来读） | `My_OverlayWidgetController.cpp:91-107`，`GetInputTagFromAbilitySpec()` |

### 19.3 StartupInputTag 写入时机

能力授予时，从 CDO 读取 `StartupInputTag` 写入 `DynamicAbilityTags`（**不是激活时才写**）：

```cpp
// AuraAbilitySystemComponent.cpp:52-66
void UAuraAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities)
{
    for (const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
    {
        FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
        if (const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability))
        {
            AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);  // ← 这里
            GiveAbility(AbilitySpec);
        }
    }
}
```

改蓝图的 `StartupInputTag` 从 `InputTag.LMB` 到 `InputTag.RMB`，就是改了匹配键。ASC 遍历时不再匹配 LMB，转为匹配 RMB。

### 19.4 运行时切换槽位

`ServerEquipAbility()` 可以通过 `AssignSlotToAbility()` 运行时换 InputTag：

```cpp
// AuraAbilitySystemComponent.cpp:240-244
void UAuraAbilitySystemComponent::AssignSlotToAbility(FGameplayAbilitySpec& Spec, const FGameplayTag& Slot)
{
    ClearSlot(&Spec);                        // 移除旧 InputTag
    Spec.DynamicAbilityTags.AddTag(Slot);    // 写入新 InputTag
}
```

本质都是操作 `DynamicAbilityTags`——ASC 匹配逻辑不关心标签是静态写的还是运行时换的，只认标签本身。


### 19.5 UI 读取能力信息

```cpp
// My_OverlayWidgetController.cpp:91-107
void UMy_OverlayWidgetController::OnInitializeStartupAbilities(UMy_AuraAbilitySystemComponent* AuraASC)
{
    Fmy_ForEachAbility OnEachAbility;
    OnEachAbility.BindLambda([this, AuraASC](const FGameplayAbilitySpec& AbilitySpec)
    {
        FMy_AuraAbilityInfo info = AbilityDA->FindAbilityInfoFromTag(
            AuraASC->GetAbilityTagFromAbilitySpec(AbilitySpec)   // 从 Ability.AbilityTags 找 "My_Abilities" 前缀
        );
        info.InputTag = AuraASC->GetInputTagFromAbilitySpec(AbilitySpec);  // 从 DynamicAbilityTags 找 "My_InputTag" 前缀
        OnAbilityInfo.Broadcast(info);  // UI Widget 收到并显示
    });
    AuraASC->ForEachAbility(OnEachAbility);
}
```

两个方向用同一个 InputTag 做键：

- **正方向**：按键 → InputTag → 激活能力
- **反方向**：AbilitySpec → DynamicAbilityTags → 读 InputTag → UI 槽位显示

### 19.6 GiveAbility 必须在服务器调用

`UAbilitySystemComponent::GiveAbility()` 内部检查 `IsOwnerActorAuthoritative()`，**非权威端调用无效**，不会把 AbilitySpec 加到 `ActivatableAbilities`。外层去掉 `HasAuthority()` 绕不过引擎内部检查。客户端能力列表只能通过：**服务器 GiveAbility → 网络复制 → `OnRep_ActivateAbilities()`** 获得。

### 19.7 OnRep_ActivateAbilities 的作用

```cpp
// AuraAbilitySystemComponent.cpp:448-457
void UAuraAbilitySystemComponent::OnRep_ActivateAbilities()
{
    Super::OnRep_ActivateAbilities();  // 引擎：替换客户端 ActivatableAbilities 为服务器数据
    if (!bStartupAbilitiesGiven)
    {
        bStartupAbilitiesGiven = true;
        AbilitiesGivenDelegate.Broadcast();  // 通知 UI：能力复制到了，可以刷新了
    }
}
```

如果自定义 ASC 没有重写这个函数，客户端在能力复制到达后不会收到任何通知，UI 永远不会刷新。

### 19.8 LMB 的特殊处理

LMB 在 PlayerController 中有双重语义——**寻路 + 攻击**，通过 `TargetingStatus` 区分：

```cpp
// AuraPlayerController.cpp:210-237
void AAuraPlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
    if (!InputTag.MatchesTagExact(InputTag_LMB))
    {
        GetASC()->AbilityInputTagHeld(InputTag);  // RMB/1/2/3/4 直接转发 ASC
        return;
    }
    // LMB：检查是否 TargetingEnemy 或 Shift按下 → 攻击；否则 → 寻路
    if (TargetingStatus == ETargetingStatus::TargetingEnemy || bShiftKeyDown)
        GetASC()->AbilityInputTagHeld(InputTag);
    else
        // 寻路逻辑...
}
```

这就是为什么改 RMB 后右键直接攻击——RMB 跳过 LMB 的寻路分支，直接走 ASC 激活。

---

## 二十、Ability Commit、Cost/Cooldown 与 GE Tag 容器详解

> 2026-06-30，深入 CommitAbility 流程、GE 五大 Tag 容器、能力网络配置实践


### 20.1 CommitAbility 完整流程

`UGameplayAbility::CommitAbility()` 是能力的"最终审核关卡"：

```cpp
bool UGameplayAbility::CommitAbility(...)
{
    // ① 最后一道检查（验资源 + 验冷却 + 验 Tag）
    //    注释: "Last chance to fail" — 激活与 Commit 之间可能有时间差
    if (!CommitCheck(Handle, ActorInfo, ActivationInfo, OptionalRelevantTags))
        return false;  // 不通过 → 能力激活中止

    // ② 执行消耗（扣资源 + 上冷却）
    CommitExecute(Handle, ActorInfo, ActivationInfo);

    // ③ 蓝图 Hook（OnCommitAbility 事件入口）
    K2_CommitExecute();

    // ④ 广播通知（UI 监听冷却/资源变化用）
    ActorInfo->AbilitySystemComponent->NotifyAbilityCommit(this);

    return true;
}
```

**CommitCheck 内部三道关卡**：

| 检查项    | 源码函数                                  | 说明                                                                 |
| ------ | ------------------------------------- | ------------------------------------------------------------------ |
| 冷却检查   | `CheckCooldown()`                     | `ASC->HasAnyMatchingGameplayTags(CooldownTags)` → 有 Tag = 冷却中 = 失败 |
| 资源检查   | `CheckCost()`                         | 当前属性值是否 ≥ Cost 所需（如 Mana ≥ 30）                                     |
| Tag 条件 | `DoesAbilitySatisfyTagRequirements()` | Ability Tag 是否被 Block 禁用                                           |

**CommitExecute 内部**：

```cpp
void CommitExecute(...)
{
    ApplyCost(Handle, ActorInfo);        // 应用 CostGE → 扣除资源
    ApplyCooldown(Handle, ActorInfo);    // 应用 CooldownGE → 授予冷却 Tag
}
```

**关键**：蓝图勾选 "Commit Ability" 或 C++ 手动调 `CommitAbility()`，这套逻辑才生效。不调 → 跳过所有检查 → 无条件激活 — 这就是项目当前状态。

### 20.2 CheckCooldown 为什么只查 Tag 不删 Tag

```cpp
bool CheckCooldown(...)
{
    if (ASC->HasAnyMatchingGameplayTags(*CooldownTags))
    {
        OptionalRelevantTags->AddTag(ActivateFailCooldownTag);  // 记下失败原因
        return false;  // 有冷却 Tag → 不放行
    }
    return true;  // 没有 → 放行
}
```

`CheckCooldown` 是**看门大爷**（只查证），不是**清洁工**（不删 Tag）。

Tag 的移除由 **Duration GE 的生命周期**自动完成：

```
ApplyCooldown() → ASC->ApplyGameplayEffectToSelf(CooldownGE, Duration=5.0)
  → GE 挂到 ActiveGameplayEffects 列表
  → GE 授予 Cooldown Tag（GrantedTagsAdded）

5 秒后 → GE Duration 到期
  → ASC 自动 RemoveActiveGameplayEffect()
  → GE 移除时，其 GrantedTags 自动从 ASC 撤销
  → Cooldown Tag 消失 → CheckCooldown() 通过 → 可以再放
```

### 20.3 为什么冷却用 Duration GE 而不是 Instant

| GE 策略    | 施加      | 移除           | 冷却结果                |
| -------- | ------- | ------------ | ------------------- |
| Instant  | 瞬间加 Tag | 瞬间移除         | ❌ 冷却 0 秒，等于没冷却      |
| Duration | 加 Tag   | N 秒后**自动移除** | ✅ 冷却时间内 Tag 持续存在    |
| Infinite | 加 Tag   | **永久不自动移除**  | ❌ 冷却永不结束，需手动 Remove |

Duration 完美匹配"挂 Tag N 秒 → 自动消失"的需求。GE 的 Duration 值 = 冷却秒数。

### 20.4 冷却时长来源

在蓝图/C++ 里设的 `CooldownDuration` 不是直接写死到 GE 里，而是通过 `GetCooldownTime()` 运行时覆盖：

```cpp
float UGameplayAbility::GetCooldownTime(float InLevel) const
{
    return CooldownDuration.GetValueAtLevel(InLevel);  // 蓝图设的冷却时长
}

// ApplyCooldown 内部：
float Duration = GetCooldownTime(Level);
GEHandle = ApplyGameplayEffectToOwner(CooldownGE, Level);
SetGameplayEffectDuration(GEHandle, Duration);  // 用这个值覆盖 GE 的 Duration
```


### 20.5 GE 五大 Tag 容器各司其职

| 容器                        | 作用对象       | 施加时                             | 移除时                  | 典型用途                                 |
| ------------------------- | ---------- | ------------------------------- | -------------------- | ------------------------------------ |
| **GrantedTagsAdded**      | 目标 ASC     | 授予 Tag 到目标 OwnedTags            | —                    | ✅ **冷却**、Buff 标记、状态标签                |
| **GrantedTagsRemoved**    | 目标 ASC     | —                               | 撤销 OwnedTags 中对应 Tag | 显式声明"该带走什么"                          |
| **AssetTags**             | GE 自身      | 给 GE 贴身份标签                      | —                    | 让其他 GE 的 RemoveEffectsWithTags 能匹配到它 |
| **ApplicationTagReq**     | 目标 ASC Tag | **前置条件**：必须有/必须没有指定 Tag         | —                    | "必须先中毒才能点燃"                          |
| **OngoingTagReq**         | 目标 ASC Tag | **维持条件**：不满足就暂停效果               | 条件恢复后自动恢复            | "必须离地才有飞行加速"                         |
| **RemoveEffectsWithTags** | 目标身上匹配的 GE | **先清场**：移除 AssetTags 匹配的所有活跃 GE | —                    | 解药移除所有毒系 Debuff、同类 Buff 替换           |

**冷却 Tag 必须放 GrantedTagsAdded**——因为 `CheckCooldown()` 查的是 ASC 的 OwnedTags，只有 GrantTags 才能把 Tag 挂到 ASC 身上。

### 20.6 各容器的实际用法示例

**AssetTags — 解药移除毒 Debuff**：

```
毒 Debuff GE: AssetTags = Debuff.Poison
解药 GE: RemoveGameplayEffectsWithTags = Debuff.Poison
  → 施加解药 → 身上所有 AssetTags 匹配 Debuff.Poison 的 GE 全部移除
```

**ApplicationTagRequirements — 条件施法**：

```
点燃 GE: ApplicationTagRequirements.Required = Debuff.Poison
  → 目标没中毒 → 点燃施不上
```

**OngoingTagRequirements — 条件维持**：

```
飞行 Buff GE: OngoingTagRequirements.Required = Status.Airborne
  → 落地 → 效果暂停 → 跳起来 → 恢复（Duration 照走）
```

**RemoveGameplayEffectsWithTags — 同类 Buff 替换**：

```
加速 30% GE: RemoveGameplayEffectsWithTags = Buff.Speed
  → 阻止叠加，30% 替换 20%
```


### 20.7 SpawnActor + EndAbility 时序问题

**问题场景**（火球投射物能力）：

```
服务器：
  ActivateAbility → SpawnActor(火球) → EndAbility（同一帧）
  → 火球 Actor 网络初始化还没完成，EndAbility 就结束了
客户端：
  → 火球初始状态还没复制过来 → 看不到或瞬移
```

**根本原因**：`SpawnActor` 创建的火球需要至少一帧才能完成首次 Actor Channel 复制。同一帧内 `EndAbility`，火球还在网络队列里。

**解决方案**：

| 方案             | 做法                                                                 | 适用                      |
| -------------- | ------------------------------------------------------------------ | ----------------------- |
| Delay          | SpawnActor 后 Delay 0.1s → EndAbility                               | 简单，硬编码时间                |
| WaitNetSync    | SpawnActor 后 → WaitNetSync → EndAbility                            | 更可靠，等网络同步确认             |
| LocalPredicted | ReplicationPolicy=ReplicateYes + NetExecutionPolicy=LocalPredicted | Ability 生命周期接管，不需 Delay |


### 20.8 ReplicationPolicy 与 NetExecutionPolicy 的互斥

| ReplicationPolicy  | NetExecutionPolicy | 实际行为                                                                |
| ------------------ | ------------------ | ------------------------------------------------------------------- |
| **ReplicateYes**   | LocalPredicted     | ✅ 客户端有 AbilitySpec → 本地预测激活                                         |
| **DoNotReplicate** | LocalPredicted     | ⚠️ 客户端没有 AbilitySpec → `LocalPredicted` 前提不成立 → 实际 = **ServerOnly** |
| **ReplicateYes**   | ServerOnly         | 客户端有 Spec 但不激活 → 只有服务器执行                                            |
| **DoNotReplicate** | ServerOnly         | ✅ 一致：客户端无 Spec，纯服务器执行                                               |

**关键**：`ReplicationPolicy` 决定客户端有没有 AbilitySpec；`NetExecutionPolicy` 决定有 Spec 后谁执行。  
`DoNotReplicate` + `LocalPredicted` 同时开 → DoNotReplicate 胜出，LocalPredicted 是摆设。

### 20.9 纯服务器生成 + 复制的投射物

伤害不是客户端火球算的——客户端火球只是"视觉替身"：

```
服务器火球（真）          客户端火球（复制品/视觉替身）
  ├─ 飞行                   ├─ 飞行（同步来的位置）
  ├─ 碰撞 → 触发伤害        ├─ 碰撞（本地检测，仅播放特效）
  ├─ Apply GE → 算伤害       ├─ 不 Apply GE（被服务器拒绝）
  └─ 修改 AttributeSet       └─ AttributeSet 靠网络同步更新
```

伤害流程：服务器算 → AttributeSet 自动复制 → 客户端血条更新。客户端火球只管看，不管算。

### 20.10 完整配置速查

**纯服务器投射物（当前方案）**：

```
ReplicationPolicy: DoNotReplicate
NetExecutionPolicy: ServerOnly
结果：客户端不激活，火球靠 Actor Replication，需要 Delay
```

**LocalPredicted 攻击（后续可选）**：

```
ReplicationPolicy: ReplicateYes
NetExecutionPolicy: LocalPredicted
结果：客户端预测激活，不需要 Delay，但 SpawnActor 要加 HasAuthority 判断
```

---

## 二十一、AbilityTask 体系与 AsyncTask 深入

> 2026-06-30，任务系统架构、WaitCooldownChange 完整实现、委托绑定策略

### 21.1 AbilityTask 静态工厂方法模式

所有 AbilityTask 都遵循固定模板：

```cpp
UCLASS()
class UMyTask : public UAbilityTask
{
public:
    // ① static 工厂函数 — 不依赖实例就能调用
    UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
    static UMyTask* CreateTask(UGameplayAbility* OwningAbility, float ExtraParam);
    
    // ② 委托 = 蓝图输出执行引脚
    UPROPERTY(BlueprintAssignable)
    FDelegate OnSuccess;
    
private:
    float MyExtraParam;  // ③ 参数存成员变量
    virtual void Activate() override;  // ④ ASC 创建 Task 后自动调用
};
```

**为什么必须是 static**：蓝图节点执行时 Task 实例还不存在。`static` 让 UE 蓝图 VM 用类名直接调函数，不依赖实例。函数内部 `NewAbilityTask<T>()` 才创建实例。

```
编译时 → 蓝图图表存 "调哪个 static 函数" 的签名
运行时 → 蓝图 VM 用类名::static函数() → NewObject → 返回实例 → Activate()
```

### 21.2 UFUNCTION meta 四个标记

```cpp
UFUNCTION(BlueprintCallable, meta = (
    DisplayName = "MyTargetDateUnderMouse",    // 蓝图节点显示的名字
    HidePin = "OwningAbility",                 // 隐藏 OwningAbility 引脚
    DefaultToSelf = "OwningAbility",           // 隐藏的引脚自动填 "当前 Ability"
    BlueprintInternalUseOnly = "true"           // 不在蓝图右键菜单出现
))
static UMyTask* CreateTask(UGameplayAbility* OwningAbility);
```

`BlueprintInternalUseOnly` **不是**"运行时使用"的意思——它只是阻止用户在蓝图右键菜单里搜到并手动拖出这个工厂函数。蓝图节点本身是 UE 的 `UK2Node_LatentGameplayTaskCall` 解析 Task 类后用反射找到 factory 函数来间接调用的。

### 21.3 UE 如何识别工厂函数

**不靠函数名，靠返回值类型**：

```
扫描 UAbilityTask 子类 → 找 UFUNCTION 满足：
  ① 是 static
  ② 返回值类型 = 这个类自己的指针
  ③ 标记了 BlueprintCallable + BlueprintInternalUseOnly
→ 找到了 = 工厂函数
→ 其他参数自动暴露为蓝图节点输入引脚
```

函数名叫 `CreateTask`、`MakeInstance`、`Factory` 都行，UE 不读名字。


### 21.4 TargetDataUnderMouse 完整流程

```cpp
// Activate — Task 创建后自动调用，分流客户端/服务器
void UMy_TargetDateUnderMouse::Activate()
{
    if (IsLocallyControlled())  // 本地 PC
    {
        SendMouseCursurData();  // 拿鼠标位置 → 发给服务器 → 本地预览
    }
    else  // 服务器
    {
        // 注册回调 → 等客户端 RPC 发 TargetData 过来
        ASC->AbilityTargetDataSetDelegate(Handle, Key).AddUObject(this, &OnTargetDataReplicatedCallback);
        // 处理竞态：TargetData 可能在注册回调前已经到了
        bool bCalled = ASC->CallReplicatedTargetDataDelegatesIfSet(Handle, Key);
        if (!bCalled) SetWaitingOnRemotePlayerData();
    }
}
```

```
完整数据流：
  客户端：GetHitResultUnderCursor → ServerSetReplicatedTargetData(RPC) → 服务器
           同时本地也 Broadcast ValidData → 蓝图预览特效
  服务器：OnTargetDataReplicatedCallback → ConsumeClientReplicatedTargetData
            → Broadcast ValidData → 蓝图做权威逻辑（Spawn 火球/算伤害）
```

**双向 RPC**：不是只有 S→C。客户端有输入数据（鼠标），服务器有权威数据（属性/Actor），两者各走各的 RPC。

### 21.5 AbilityTask vs BlueprintAsyncActionBase

|             | AbilityTask                         | AsyncTask (BlueprintAsyncActionBase) |
| ----------- | ----------------------------------- | ------------------------------------ |
| 父类          | `UAbilityTask`                      | `UBlueprintAsyncActionBase`          |
| 工厂宏         | `NewAbilityTask<T>(OwningAbility)`  | `NewObject<T>()` 手动创建                |
| 生命周期        | 跟 Ability 实例绑定                      | 独立，手动 `EndTask`                      |
| Ability 结束后 | 自动取消                                | 继续活着                                 |
| 适用          | Ability 内部流程（PlayMontage、WaitEvent） | **跨 Ability 的全局监听**（冷却 UI）           |

冷却 UI 必须用 AsyncTask——Ability 结束后冷却还在走，AbilityTask 会跟着 Ability 一起销毁，没法继续监听 Tag 变化。


### 21.6 WaitCooldownChange 完整实现

```cpp
UMy_WaitCoolDownChange* CreateWaitCoolDownChange(ASC, CooldownTag)
{
    // ① 监听 Tag 增/删（冷却结束用）
    ASC->RegisterGameplayTagEvent(CooldownTag, NewOrRemoved)
        .AddUObject(this, &CooldownTagChanged);
    
    // ② 监听 Duration GE 挂上（冷却开始用，需要拿剩余时间）
    ASC->OnActiveGameplayEffectAddedDelegateToSelf
        .AddUObject(this, &OnActiveEffectAdded);
}

// Tag 消失 → 冷却结束
void CooldownTagChanged(Tag, NewCount)
{
    if (NewCount == 0) CooldownEnd.Broadcast(0.f);
}

// Duration GE 上身后 → 获取剩余时间 → 冷却开始
void OnActiveEffectAdded(TargetASC, Spec, Handle)
{
    if (AssetTags 或 GrantedTags 匹配 CooldownTag)
    {
        float Time = ASC->GetActiveEffectsTimeRemaining(Query);
        CooldownStart.Broadcast(Time);
    }
}
```

**为什么冷却开始用 OnActiveEffectAdded 而不是 CooldownTagChanged**：  
`CooldownTagChanged` 参数只有 `(GameplayTag, NewCount)`，能告诉你"Tag 出现了"，但说不出冷却还剩几秒。冷却秒数存在 GE 的 Duration 里，只有 `OnActiveEffectAdded` 能拿到 GE Handle → 查出剩余时间。

### 21.7 ASC 五个 GE 生命周期委托

| 委托                            | 触发时机           |     哪端    | GE 类型              |
| ----------------------------- | -------------- | :-------: | ------------------ |
| `AppliedDelegateToSelf`       | GE 施加到自身       |    仅 S    | Instant + Duration |
| `AppliedDelegateToTarget`     | GE 施加到他人       |    仅 S    | Instant + Duration |
| **`ActiveEffectAddedToSelf`** | Duration GE 挂上 | **S + C** | 仅 Duration         |
| `PeriodicExecuteOnSelf`       | 周期性 GE 定时执行    |    仅 S    | 仅 Periodic         |
| `PeriodicExecuteOnTarget`     | 周期性 GE 定时执行    |    仅 S    | 仅 Periodic         |

五个里面只有 `ActiveEffectAddedToSelf` **客户端也触发**，所以冷却 UI 系统用它。


### 21.8 AddUObject vs AddLambda

|         | AddUObject                                          | AddLambda                                               |
| ------- | --------------------------------------------------- | ------------------------------------------------------- |
| 安全机制    | 弱引用，对象销毁后**自动解绑**                                   | 无保护，Lambda 裸捕获                                          |
| 对象销毁后广播 | 不回调，安全 ✅                                            | 野指针 → 💥 崩溃                                             |
| 适用      | 被监听者活得比监听者久                                         | 两者同寿或监听者更长命                                             |
| 例子      | `ASC->RegisterTagEvent.AddUObject(this, &Callback)` | `ASC->GetAttrChangeDelegate(HP).AddLambda([this]{...})` |

**结论**：跨对象的监听用 `AddUObject`（安全网），自己的组件内部监听用 `AddLambda`（省事）。

### 21.9 EndTask — 为什么必须手动解绑

委托是 **ASC → Task 的单向指针**。ASC 活到游戏结束，Task 可能早被销毁。不主动斩断连线 → 野指针 → Tag 变化时崩溃。

```cpp
void EndTask()
{
    ASC->RegisterGameplayTagEvent(Tag).RemoveAll(this);           // 解绑 ①
    ASC->OnActiveGameplayEffectAddedDelegateToSelf.RemoveAll(this); // 解绑 ②
    SetReadyToDestroy();
    MarkAsGarbage();
}
```

蓝图 Widget 的 Destruct 事件里调 `EndTask` → 解绑 → 安全销毁。**两个委托都要解绑**，漏一个就是野指针。

---

## 二十二、编辑器与工具技巧

> 2026-06-30

### 22.1 Rider 不索引 UE 引擎文件

**问题**：Rider 能打开引擎 `.cpp` 文件但无语法高亮、无 F12 跳转。

**原因**：Rider 默认只索引项目源文件，引擎文件是"项目外文件"当纯文本打开。

**解决**：删 `.idea` 和 `.vs` 目录 → 用 Rider 重新打开 `.uproject` → 等索引进度条跑完。如果引擎源码物理不存在（Epic Launcher 没勾选"编辑器符号用于调试"），则要先下载。

### 22.2 Live Coding 的边界

| 能 Hot Reload | 不能（必须重启编辑器）                  |
| ------------ | ---------------------------- |
| 改 .cpp 函数体   | 改 .h（增删 UPROPERTY/UFUNCTION） |
| 新增未被引用的属性    | 修改类继承层级                      |
| 加注释/日志       | 改模块初始化相关代码                   |

**典型崩溃**：改 .h 后用 Live Coding → `DEFINE_LOG_CATEGORY` 被注册两次 → Fatal error。解决：关编辑器 → `rm -rf Intermediate Binaries` → Rider Build → 重开。

### 22.3 蓝图窗口拖出主界面

蓝图被拖成独立浮动窗口后：UE 顶部 → **Window** → **Load Layout** → **Default Editor Layout** 一键恢复。

### 22.4 GBK 文件被 Edit 破坏后的恢复

Edit/Write 改含中文的 `.h/.cpp` 会把 GBK → UTF-8 → 中文乱码。恢复方法：

1. 用 Write 工具创建 Python 脚本文件（UTF-8 脚本可含中文）
2. 脚本里 `open(target, 'w', encoding='gbk')` 完整重建
3. 验证：`open(target, 'r', encoding='gbk')` 无异常

## 二十三、Attribute 越界防护与异步任务 UI 集成

> 2026-07-01，冷却显示实现、Mana 越界修复、AsyncTask 元数据

### 23.1 Mana 可能超过 MaxMana 的三个原因

1. **初始化时序**：`InitVitalAttributeEffectClass`（Instant）设 Mana = MaxMana 时，`SecondaryAttributes`（Infinite GE）计算的 MaxMana 可能还未生效，导致 Mana 被设成错误值
2. **MaxMana 变化时 Mana 不联动**：`PreAttributeChange` 只在 Mana 自己变化时 clamp——MaxMana 降低了，Mana 没人管
3. **网络复制乱序**：`OnRep_Mana` 和 `OnRep_MaxMana` 可能不同帧到达—Mana 先到，MaxMana 后到，中间 Mana > MaxMana

### 23.2 三层防护（My_AuraAttributeSet.cpp）

```cpp
// 层① PreAttributeChange — MaxMana/MaxHealth 下降时主动压 Mana/Health
if (Attribute == GetMaxManaAttribute())
    SetMana(FMath::Min(GetMana(), NewValue));       // 只降不升
if (Attribute == GetMaxHealthAttribute())
    SetHealth(FMath::Min(GetHealth(), NewValue));

// 层② PostGameplayEffectExecute — GE 执行后兜底 clamp（本来就有的）
if (Attribute == GetManaAttribute())
    SetMana(FMath::Clamp(GetMana(), 0, GetMaxMana()));

// 层③ OnRep — 网络复制到达时兜底
void OnRep_Mana(...) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(...);
    const_cast<...>(this)->SetMana(FMath::Min(GetMana(), GetMaxMana()));
}
```

`FMath::Min` 只降不升——如果 MaxMana 变大（升级），不会错误地把 Mana 拉高。

注意 `OnRep` 是 const 函数，需要 `const_cast` 去掉 const 才能调 `SetMana`。

### 23.3 蓝条 + 数字显示

蓝条百分比变化在消耗少时不明显（20/430 ≈ 4.6%）。标准做法是蓝条旁加文字 `{Mana} / {MaxMana}`，蓝图里绑 `OnManaChanged` + `OnMaxManaChanged` 更新 TextBlock。

### 23.4 UCLASS meta 回顾

```cpp
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = "AsyncTask"))
class UMy_WaitCoolDownChange : public UBlueprintAsyncActionBase
```

- `BlueprintType` — 这个类能当蓝图变量类型
- `ExposedAsyncProxy` — 告诉蓝图 VM：工厂函数画成**延迟节点**，`BlueprintAssignable` 委托自动变成输出执行引脚
- `= "AsyncTask"` — 输出引脚的名字，返回 AsyncTask 实例引用（可 Promote to Variable 然后调 `EndTask()`）

### 23.5 CooldownTag 加入 AbilityInfo

`FMy_AuraAbilityInfo` 新增 `CoolDownTag`，每个技能配自己的冷却 Tag。蓝图 `SpellGlobal` 根据 AbilityInfo 拿到 CooldownTag，传给 `WaitCoolDownChange` 工厂函数，实现技能冷却图标的动态显示。

---

## 二十四、属性复制完整链路：OnRep → REPNOTIFY → Delegate → UI

> 2026-07-03，属性如何从服务端变化到客户端 UI 刷新的每一步


### 24.1 完整流程（以服务端 GE 扣血 30 为例）

```
服务端：
① GE 执行，Modifier 作用于 Health → CurrentValue 100→70
② PreAttributeChange(Health, NewValue=70) → Clamp(0, MaxHealth)
③ 值写入成员变量 Health.BaseValue=70, Health.CurrentValue=70
④ PostAttributeChange(Health, OldValue=100, NewValue=70)  ← 仅服务端，适合日志
⑤ PostGameplayEffectExecute(Data)  ← 仅服务端，伤害/死亡逻辑
⑥ UE 网络层检测 Health 变化 → 序列化 → 发给所有客户端

客户端收到网络包：
⑦ UE 反序列化，先拷贝旧值：OldHealth = 当前客户端 Health(如 100)
⑧ UE 把新值直接写入成员变量：Health.BaseValue=70, Health.CurrentValue=70
⑨ UE 检测到 ReplicatedUsing=OnRep_Health → 调用 OnRep_Health(OldHealth=100)
⑩ OnRep_Health 内部：
    a. GAMEPLAYATTRIBUTE_REPNOTIFY(Health, OldHealth)
       → SetBaseAttributeValueFromReplication(Health属性, 当前值70, 旧参数100)
       → 聚合器：旧 BaseValue=100，新 BaseValue=70 → 不同 → 广播 Delegate
    b. const_cast + SetHealth + FMath::Min  ← 兜底夹
⑪ WidgetController 回调触发 → OnHealthChanged.Broadcast(70)
⑫ UI Widget 收到 → 血条刷新
```

### 24.2 没有 OnRep 会怎样

UE 网络复制**仍然会把新值写进成员变量**（步骤⑦⑧照常执行），`GetHealth()` 确实返回新值。但：

|                                           | 没有 OnRep | 有 OnRep |
| ----------------------------------------- | -------- | ------- |
| `Health` 成员变量                             | ✓ 更新了    | ✓ 更新了   |
| `GetHealth()` 返回值                         | ✓ 新值     | ✓ 新值    |
| ASC 聚合器重算                                 | ✗ 没参与    | ✓ 重算    |
| `GetGameplayAttributeValueChangeDelegate` | ✗ 不触发    | ✓ 触发    |

**委托的触发不是由"成员变量被写了"驱动的，而是由"聚合器重算后发现值变了"驱动的。** 没有 OnRep，聚合器根本没参与，委托链是断的。

### 24.3 SetBaseAttributeValueFromReplication 内部

`GAMEPLAYATTRIBUTE_REPNOTIFY` 不是委托，它是个宏，展开后调 ASC 的 `SetBaseAttributeValueFromReplication()`：

```cpp
#define GAMEPLAYATTRIBUTE_REPNOTIFY(ClassName, PropertyName, OldValue) \
{ \
    static FProperty* ThisProperty = FindFieldChecked<FProperty>(...); \
    GetOwningAbilitySystemComponentChecked()->SetBaseAttributeValueFromReplication( \
        FGameplayAttribute(ThisProperty), PropertyName, OldValue); \
}
```

`SetBaseAttributeValueFromReplication()` 内部做了三件事：

```
① 找到 Health 属性的聚合器（Aggregator）
② 更新聚合器 BaseValue = 新值
③ 重新计算 CurrentValue = BaseValue + Σ(所有挂着的 GE modifier)
④ 如果 CurrentValue 真的变了 → 广播 GetGameplayAttributeValueChangeDelegate
```

**这才是真正的委托**——`GetGameplayAttributeValueChangeDelegate`。WidgetController 通过 `AddLambda` 注册回调到它上面。

### 24.4 OldHealth 参数哪来的

OnRep 执行时，成员变量已被覆盖为新值。那对比用的是谁的旧值？

**UE 在写新值之前，先拷贝了一份旧值**：

```
客户端收到网络包:
  1. 拷贝当前 Health → 存为 OldHealth 副本
  2. 把网络数据写入 Health 成员变量（覆盖）
  3. 调用 OnRep_Health(OldHealth)  ← 传入步骤1的拷贝
```

所以 `OldHealth` 和当前 `GetHealth()` 是不同的——一个是覆盖前的值，一个是覆盖后的值。聚合器内部对比的是 `OldHealth(旧)` vs `新值`，不是从成员变量再读一次。


### 24.5 REPNOTIFY_Always 为什么安全

```cpp
DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Health, COND_None, REPNOTIFY_Always);
```

`REPNOTIFY_Always` 强制每次复制都调 OnRep（即使值没变），好处是切换角色/加载存档/重新同步 ASC 时强制走一遍通知链。

**但 OnRep 调了不代表委托一定广播**——聚合器内部用 OldHealth 对比新值：

```
服务端再次同步 Health=30，客户端已经是 30:
  → 拷贝旧值: OldHealth = 30
  → 写入新值: Health = 30
  → OnRep(OldHealth=30)
  → SetBaseAttributeValueFromReplication(新=30, 旧=30)
  → 聚合器: 30 vs 30 → 相同 → 不广播 ✓
```

三层防护：

| 层级      | 机制                                        | 作用                          |
| ------- | ----------------------------------------- | --------------------------- |
| UE 网络层  | `REPNOTIFY_Always`                        | 强制每次调 OnRep（防切换角色时 UI 残留旧值） |
| ASC 聚合器 | 新旧值对比                                     | 值没变就不更新、不广播（防无意义 UI 刷新）     |
| 业务层     | `const_cast` + `SetHealth` + `FMath::Min` | 兜底保证血量不越界                   |

### 24.6 OnRep 是 const 函数

`OnRep_Health` 被声明为 `const`，因为 UE 的复制回调不期望你修改对象状态。但如果需要兜底 clamp（如 `SetHealth(FMath::Min(...))`），必须 `const_cast` 去掉 const：

```cpp
void UMy_AuraAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Health, OldHealth);
    const_cast<UMy_AuraAttributeSet*>(this)->SetHealth(FMath::Min(GetHealth(), GetMaxHealth()));
}
```


### 24.7 项目中绑定委托的位置

**玩家 Overlay**（`My_OverlayWidgetController.cpp:27`）：

```cpp
AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetHealthAttribute())
    .AddLambda([this](const FOnAttributeChangeData& Data) {
        OnHealthChanged.Broadcast(Data.NewValue);
    });
```

**敌人**（`Enemy_Characte.cpp:123`）：

```cpp
AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAS->GetHealthAttribute())
    .AddLambda([this](const FOnAttributeChangeData& Data) {
        OnHealthChanged.Broadcast(Data.NewValue);
    });
```

**属性菜单**（`My_AttributeMenuWidgetController.cpp:28`）：

```cpp
AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value())
    .AddLambda([this, Pair](const FOnAttributeChangeData& Data) {
        BroadAttributeInfo(Pair.Key, Pair.Value());
    });
```

三者模式一致：`GetGameplayAttributeValueChangeDelegate` → `AddLambda` → 翻译为自定义蓝图委托 → UI 刷新。

### 24.8 属性变化的四种触发源

| 触发源                     | 走 PreAttributeChange | 走 PostGameplayEffectExecute |     触发 Delegate     |
| ----------------------- | :------------------: | :-------------------------: | :-----------------: |
| GE 修改（服务端）              |           ✅          |              ✅              |          ✅          |
| `SetHealth()` 直接调用（服务端） |           ✅          |          ❌ (不走 GE)          |          ✅          |
| 网络复制到达（客户端）             |        ❌ (不走)        |          ❌ (不走 GE)          | ✅ (OnRep→REPNOTIFY) |
| 纯单机本地修改                 |           ✅          |              ❌              |          ✅          |

---

## 二十五、PlayerState XP/Level 委托 → WidgetController → Widget 完整链路

> 2026-07-27，XP 不走 AttributeSet——走 PlayerState 的 C++ 多播委托 + LevelUpInfo DataAsset 翻译


### 25.1 XP 和 Health/Mana 的数据流差异

Health/Mana 走 AttributeSet + ASC 聚合器 + `GetGameplayAttributeValueChangeDelegate`。XP 走的是**完全不同的路**：

|      | Health/Mana                                    | XP/Level                                                            |
| ---- | ---------------------------------------------- | ------------------------------------------------------------------- |
| 数据存在 | `UMy_AuraAttributeSet`（FGameplayAttributeData） | `AMy_AuraPlayerState`（int32 成员变量）                                   |
| 触发源  | GE 修改 / ASC 聚合器                                | `SetXP()` / `AddXP()` / `OnRep_XP()`                                |
| 委托类型 | `GetGameplayAttributeValueChangeDelegate`（系统）  | `FMy_OnPlayerStateChanged`（自定义 C++ 多播）                              |
| 翻译层  | `AddLambda` 取 `Data.NewValue` 直接转发             | `OnXPChangedFunc` 中 `LevelUpInfo->FindLevelForXP()` 把原始 XP 转为进度条百分比 |

XP 不在 AttributeSet 里——它是 PlayerState 上的 plain `int32`，网络复制靠 `DOREPLIFETIME` + `OnRep`，和 GAS 的 Attribute 复制是两套独立机制。

### 25.2 PlayerState 端：委托触发点

```cpp
// 三个触发点都会广播 OnXPChanged：
void SetXP(int32 number)   { XP = number; OnXPChanged.Broadcast(XP); }     // 服务端直接设
void AddXP(int32 number)   { XP += number; OnXPChanged.Broadcast(XP); }    // 服务端累加
void OnRep_XP(int32)       { OnXPChanged.Broadcast(XP); }                   // 客户端收到复制
```

`OnLevelChanged` 同理，`SetLevel` / `AddToLevel` / `OnRep_Level` 三个入口。

### 25.3 WidgetController 端：BindCallbacksToDependencies 中的绑定

```cpp
AMy_AuraPlayerState* MyPS = Cast<AMy_AuraPlayerState>(PlayerState);
// OnXPChanged — 逻辑较长（算百分比），写成成员函数 + AddUObject
MyPS->OnXPChanged.AddUObject(this, &UMy_OverlayWidgetController::OnXPChangedFunc);
// OnLevelChanged — 只需转发，用 AddLambda
MyPS->OnLevelChanged.AddLambda([this](int32 NewLevel) {
    OnPlayerLevelChanged.Broadcast(NewLevel);
});
```

### 25.4 OnXPChangedFunc — 为什么需要翻译

PlayerState 广播的是**原始累积 XP**（如 500），但 UI 只认 0~1 的百分比。必须通过 `LevelUpInfo` DataAsset 翻译：

```cpp
void UMy_OverlayWidgetController::OnXPChangedFunc(int32 NewXP)
{
    const int32 Level = MyPS->LevelUpInfo->FindLevelForXP(NewXP);  // 当前处于哪个等级段
    if (Level <= MaxLevel && Level > 0)
    {
        const int32 LevelUpReq = LevelUpInformation[Level].LevelUpRequirement;       // 下一级门槛
        const int32 PrevLevelUpReq = LevelUpInformation[Level - 1].LevelUpRequirement; // 当前级门槛
        const float XPBarPercent = static_cast<float>(NewXP - PrevLevelUpReq)
                                 / static_cast<float>(LevelUpReq - PrevLevelUpReq);
        OnXPPercentChanged.Broadcast(XPBarPercent);  // 进度条百分比 (0~1)
    }
}
```

**为什么 Level 不用翻译**：等级本身就是 UI 要显示的值，3 就是 3，不需要转换。

### 25.5 FindLevelForXP 算法

```cpp
int32 UMy_LevelUpInfo::FindLevelForXP(int32 XP) const
{
    for (int i = 1; i < LevelUpInformation.Num(); i++)
    {
        if (XP < LevelUpInformation[i].LevelUpRequirement)  // 没到下一级门槛
            return i;  // 返回当前级别
    }
    return LevelUpInformation.Num();  // 超过最高级，返回 MaxLevel
}
```

```
LevelUpInformation 数组:
  [0] Level 1 起点 (0 XP)
  [1] Level 2 起点 (300 XP)
  [2] Level 3 起点 (700 XP)

FindLevelForXP(500) → i=1: 500<300? 否 → i=2: 500<700? 是 → return 2
  → 意思是"正在朝 Level 2 前进"
  → LevelUpInformation[2] = 700 (下一级), LevelUpInformation[1] = 300 (当前级)
  → 进度 = (500-300) / (700-300) = 0.5
```

### 25.6 完整数据流

```
捡药水
  → GE 写入 IncomingXP（Meta Attribute）
    → ExecCalc 读取 IncomingXP
      → PlayerState->AddXP(NewXP)
        ├─ XP += NewXP
        └─ OnXPChanged.Broadcast(XP)          ← C++ 多播委托
            │
            ▼  (客户端：OnRep_XP → OnXPChanged.Broadcast)
            │
    ┌───────────────────────────────────────┐
    │  WidgetController 翻译层               │
    │  OnXPChangedFunc(NewXP)               │
    │    → LevelUpInfo->FindLevelForXP()    │
    │    → 算出百分比 0.0~1.0               │
    │    → OnXPPercentChanged.Broadcast(%)  │ ← 自定义蓝图委托
    └───────────────────────────────────────┘
            │
            ▼
    UI Widget 绑定 OnXPPercentChanged → 进度条 SetPercent()
    UI Widget 绑定 OnPlayerLevelChanged → 等级文本 SetText()
```

### 25.7 LevelUpInfo 放在 PlayerState 上的原因

```cpp
// AMy_AuraPlayerState.h
UPROPERTY(EditDefaultsOnly)
TObjectPtr<UMy_LevelUpInfo> LevelUpInfo;
```

放在 PlayerState 而不是 WidgetController 上——**多个 WidgetController（Overlay、AttributeMenu、SpellMenu 等）都能通过 `Cast<AMy_AuraPlayerState>(PlayerState)->LevelUpInfo` 共享同一份等级表**，不用各自存一份。

### 25.8 AddUObject vs AddLambda 选择原则

| 委托绑定             | 用哪个          | 原因                                  |
| ---------------- | ------------ | ----------------------------------- |
| `OnXPChanged`    | `AddUObject` | 逻辑 > 3 行，写成独立成员函数 `OnXPChangedFunc` |
| `OnLevelChanged` | `AddLambda`  | 只有一行转发，不值得单独声明函数                    |
|                  |              |                                     |

`AddUObject` 有生命周期保护（UObject 销毁 → 自动解绑），`AddLambda` 没有。但这里 WidgetController 绑在 PlayerState 的委托上，PlayerState 一定比 WidgetController 活得久，所以 `AddLambda` 也安全。

### 25.9 BroadcastInitiaValues 中 XP 初始值

当前 `BroadcastInitiaValues` 不广播 XP——XP 只在 `OnXPChanged` 触发时更新。如果需要开局就显示 XP 进度条，在 `BroadcastInitiaValues` 中加：

```cpp
AMy_AuraPlayerState* MyPS = Cast<AMy_AuraPlayerState>(PlayerState);
OnXPChangedFunc(MyPS->GetXP());
OnPlayerLevelChanged.Broadcast(MyPS->GetPlayerLevel());
```

### 25.10 两个 OnLevelChanged 不要搞混

| 委托                                                  | 所属               | 方向                                     |
| --------------------------------------------------- | ---------------- | -------------------------------------- |
| `AMy_AuraPlayerState::OnLevelChanged`               | PlayerState      | M → C（PlayerState 通知 WidgetController） |
| `UMy_OverlayWidgetController::OnPlayerLevelChanged` | WidgetController | C → W（WidgetController 通知 Widget）      |

WidgetController 不直接暴露 PlayerState 的委托给 Widget——它用自己的委托做翻译中转，保持上层 UI 和底层数据解耦。


### 25.11 OnRep_Level 网络复制完整流程（服务器推送 → 客户端 OnRep）

> 核心认知：`Level` 变量在服务器和每个客户端**各有一份**，是独立内存变量。复制 = 引擎把服务器那份的值**拷贝**到客户端那份。

```
服务器机器:   Level = 3   ← 权威值（真值）
客户端机器:   Level = 3   ← 拷贝值（可能是过期的）
```

#### 服务器端（权威，主动推送）

```cpp
// 升级逻辑最终调用 Aura_Character.cpp:111
AuraPlayerState->AddToLevel(1);   // 服务器当前 Level = 3

void AMy_AuraPlayerState::AddToLevel(int32 number)  // My_AuraPlayerState.cpp:64
{
    Level += number;                 // ① 服务器的 Level：3 → 4，被标记 dirty
    OnLevelChanged.Broadcast(Level); // ② 服务器 UI 立即更新（与网络无关）
}
```

- **①** `UPROPERTY(ReplicatedUsing = OnRep_Level)` 让引擎自动把属性标 dirty
- **②** 服务器自己立刻知道，直接 broadcast 给服务器端 UI

服务器**不会**等客户端问，也**不会**调 `OnRep_Level`。它每帧检查 dirty 属性，把 `Level=4` 打包成 bunch，通过 PlayerState 的 Actor Channel 推给所有客户端（`NetUpdateFrequency = 100` 是每秒最多推 100 次，只有 dirty 才发）。

#### 客户端（被通知）

```
收到 bunch
① 先把本地旧值 3 存临时变量            → 这就是 OldLevel
② 用新值 4 覆盖本地 Level              → 客户端 Level: 3 → 4
③ 有 OnRep → 调用 OnRep_Level(3)
```

```cpp
void AMy_AuraPlayerState::OnRep_Level(int32 OldLevel)  // My_AuraPlayerState.cpp:36
{
    OnLevelChanged.Broadcast(Level);  // 客户端 UI 收到通知，显示 4 级
}
```

#### 双入口模式总结

`AddToLevel` 和 `OnRep_Level` 里是**同一行 broadcast**，但跑在**不同机器**上：

| 入口                                    | 跑在哪台机器 | 触发时机    | 作用       |
| ------------------------------------- | ------ | ------- | -------- |
| `SetLevel` / `AddToLevel` 内 broadcast | 服务器    | 服务器改值时  | 更新服务器 UI |
| `OnRep_Level` 内 broadcast             | 客户端    | 收到网络复制后 | 更新客户端 UI |

**`OnRep_Level` 不是服务器调的**——是引擎替客户端调的：每当新值从网络到达并覆盖本地值后，引擎自动喊 `OnRep_Level(旧值)`，让客户端有机会"对变化做出反应"。`OldLevel` 参数就是给你对比用的（如"从 3 变 4 = 升了一级"）。

#### 注意点

- **单机测试看不到 OnRep**：Standalone 下服务器=客户端，`AddToLevel` 直接广播就完事，复制不发生，`OnRep_Level` 永不调用。验证复制需 ≥2 玩家或监听服务器。
- **`DOREPLIFETIME` 默认 `REPNOTIFY_OnChanged`**：只有客户端当前值 ≠ 新值才调 OnRep，设成相同值不触发。AttributeSet 用的 `REPNOTIFY_Always` 是"值相同也触发"（`My_AuraAttributeSet.cpp:52`），两者语义不同。
- **Listen Server 主机**：既是服务器又是客户端，会收到自己的复制 → `AddToLevel` 和 `OnRep_Level` 都 broadcast，可能重复广播。单机学习项目无影响。
- **别在 OnRep 里写服务器逻辑**：它只在客户端跑，`HasAuthority()` 在此通常为 false。

---

## 二十六、敌人 XP 奖励 & Meta Attribute & Passive Ability 事件监听


### 26.1 敌人 XP 奖励表 — FScalableFloat + CurveTable

每个敌人类型（Elementalist / Warrior / Ranger）击杀后奖励的 XP 不同，且随敌人等级缩放：

```cpp
// My_CharacterClassInfo.h
USTRUCT(BlueprintType)
struct FMy_CharacterClassDefaultInfo
{
    // ...
    UPROPERTY(EditDefaultsOnly, Category = "Class Defaults")
    FScalableFloat XPReward = FScalableFloat();  // 常数 or 曲线
};
```

`FScalableFloat` 可以在编辑器中填入固定值（如 100），或绑定 CurveTable 曲线。运行时通过 `GetValueAtLevel(EnemyLevel)` 取值——等级越高 XP 越多。

```cpp
// My_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel()
int32 UMy_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel(
    const UObject* WorldContextObject, EMy_CharacterClass CharacterType, int32 level)
{
    UMy_CharacterClassInfo* ClassInfo = GetCharacterClassInfo(WorldContextObject);
    FMy_CharacterClassDefaultInfo ClassDefaultInfo = ClassInfo->GetClassDefaultInfo(CharacterType);
    float Xp = ClassDefaultInfo.XPReward.GetValueAtLevel(level);
    return static_cast<int32>(Xp);
}
```

### 26.2 CharacterClass 上移重构

`CharacterClass` 原来只在 `Enemy_Characte` 中定义，但玩家也需要（PassiveAbility 查询 XP 奖励时需要知道击杀的是哪种敌人）。重构到基类 `MyCharacter_Base`：

```
MyCharacter_Base (新位置)
  ├─ Aura_Character   → 构造中设为 Elementalist
  └─ Enemy_Characte   → 蓝图编辑器中配置
```

`CombatInterface` 新增 `GetCharacterClass()`，解耦 AttributeSet 对具体子类的依赖。


### 26.3 IncomingXP — Meta Attribute 桥梁模式

```
敌人死亡 → SendGameplayEvent("Attributes.Meta.IncomingXP", XP值)
  → Aura 的 PassiveAbility 监听到 Event
    → 创建 GE (SetByCaller 方式填入 XP 值)
      → GE 写入 Aura 的 IncomingXP (Meta Attribute)
        → PostGameplayEffectExecute 检测 IncomingXP 变化
          → 消费 IncomingXP → 转发到 PlayerState.AddXP()
```

`IncomingXP` 不是 Health/Mana 那样的真实属性——它是**一次性数据管道**：

- GE 只能修改 Attribute，无法直接传参给函数
- IncomingXP 作为临时跳板：GE 写入 → AS 回调拦截 → 读走清零 → 转发真实目标

```cpp
// My_AuraAttributeSet.h
FGameplayAttributeData IncomingXP;                       // Meta Attribute
ATTRIBUTE_ACCESSORS(UMy_AuraAttributeSet, IncomingXP);

// My_AuraAttributeSet.cpp — PostGameplayEffectExecute
if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
{
    const float LocalIncomingXP = GetIncomingXP();
    SetIncomingXP(0.f);  // 读走清零，防止预测双重触发
    // → 转发给 PlayerState（当前为 TODO / WIP）
}
```

### 26.4 Passive Ability — 事件驱动的被动技能

Passive Ability 不需要玩家按键触发，而是在游戏启动时自动激活，持续监听事件：

```cpp
// MyCharacter_Base.h — 玩家专用
TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbility;

// My_AuraAbilitySystemComponent::AddCharacterPassiveAbilitiesFromASC()
void UMy_AuraAbilitySystemComponent::AddCharacterPassiveAbilitiesFromASC(
    const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbility)
{
    for (auto& Ability : StartupPassiveAbility)
    {
        FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability, 1);
        GiveAbilityAndActivateOnce(AbilitySpec);  // 给予 + 立即激活一次
    }
}
```

`GiveAbilityAndActivateOnce` — 给 ASC 注册该 Ability 并立即激活。因为 Passive 不绑定输入，Activate 后会持续运行（如 `WaitGameplayEvent` 无限等待）。


### 26.5 GA_ListenForEvents 内部机制 — SetByCaller + WaitGameplayEvent

Passive GA 的核心蓝图逻辑：

```
GA_ListenForEvents (Passive, 持续运行)
  │
  ├─ WaitGameplayEvent(EventTag = "Attributes.Meta.IncomingXP")
  │     ↓ 收到 Event
  ├─ 获取 Payload.EventMagnitude (XP 值)
  ├─ 创建 GE_Spec (使用 GE_EventBasedEffect 类)
  ├─ AssignTagSetByCallerMagnitude(Spec, DataTag, Magnitude)
  │     ↓ DataTag = "My_Attribute.Meta.IncomingXP"
  │     ↓ Magnitude = Payload.EventMagnitude
  └─ ApplyGameplayEffectSpecToSelf(Spec)
        ↓
        GE 写入 IncomingXP (Meta Attribute)
```

关键点：

- **WaitGameplayEvent** — GAS 内置节点，Ability 挂起等待指定 Tag 的 GameplayEvent
- **EventTag 本身承担双重角色**：既是监听 Key（WaitGameplayEvent 筛选），又是 SetByCaller 的 DataTag（GE 知道修改哪个属性）
- **SetByCaller Magnitude** — GE 不预先写死数值，运行时通过 `AssignTagSetByCallerMagnitude(Spec, Tag, Value)` 动态注入
- **Payload.EventMagnitude** — `SendGameplayEventToActor` 传入的 XP 值，由击杀逻辑计算后携带

### 26.6 EventTag 的三重身份

同一个 Tag `My_Attribute.Meta.IncomingXP` 在流程中扮演三个角色：

| 阶段         | 角色                        | 说明                            |
| ---------- | ------------------------- | ----------------------------- |
| 敌人死亡       | GameplayEvent 的 EventTag  | `SendGameplayEventToActor` 发送 |
| Passive GA | WaitGameplayEvent 的监听 Key | Ability 筛选要响应的事件              |
| GE Spec    | SetByCaller 的 DataTag     | GE 知道"我该修改哪个 Attribute"       |

这得益于 GAS 的 SetByCaller 机制——GE 的 Modifier 设置 `ModifierMagnitude = SetByCaller`，运行时通过 DataTag 匹配：`AssignTagSetByCallerMagnitude(Spec, Tag, Value)` → GE 执行时用 Tag 查 Value → 写入同名 Attribute。


### 26.7 完整数据流总结

```
击杀敌人
  ├─ Enemy_Characte::CharacterClass → GetCharacterClass()
  ├─ My_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel(Class, Level)
  │     → ClassDefaultInfo.XPReward.GetValueAtLevel(Level)   ← CurveTable 查表
  └─ SendGameplayEventToActor(Aura, "My_Attribute.Meta.IncomingXP", Payload)
        │
        ▼
Aura 的 GA_ListenForEvents (已激活的 Passive Ability)
  ├─ WaitGameplayEvent("My_Attribute.Meta.IncomingXP")   ← 监听到
  ├─ 读取 Payload.EventMagnitude (XP 值)
  ├─ 创建 GE Spec
  ├─ Spec = AssignTagSetByCallerMagnitude("My_Attribute.Meta.IncomingXP", XP值)
  └─ ApplyGameplayEffectSpecToSelf(Spec)
        │
        ▼
My_AuraAttributeSet::PostGameplayEffectExecute
  ├─ 检测到 IncomingXP 被修改
  ├─ LocalXP = GetIncomingXP(); SetIncomingXP(0.f)   ← 消费清零
  └─ → PlayerState->AddXP(LocalXP)                   ← 转发到真实数据
        │
        ▼
PlayerState → WidgetController → UI 更新
```


### 26.8 敌人 vs 玩家初始化方式汇总

|            | 敌人 (Enemy_Characte)                                     | 玩家 (Aura_Character)                                                  |
| ---------- | ------------------------------------------------------- | -------------------------------------------------------------------- |
| 入口         | `BeginPlay()`                                           | `PossessedBy()`                                                      |
| 属性初始化      | `InitializeDefaultAttribute()` 重写版 → DataAsset          | `InitializeDefaultAttribute()` 基类版 → GE                              |
| 能力来源       | `GiveStartupAbilities()` → DataAsset 按 CharacterClass 取 | `AddCharacterAbilities()` → 私有 TArray 成员                             |
| Passive 能力 | 无                                                       | `AddCharacterPassiveAbilitiesFromASC()` → `StartupPassiveAbility` 数组 |
| 为什么不同      | 敌人类型多，DataAsset 集中管理策划可配                                | 只有玩家，直接硬编码数组更简洁                                                      |

### 26.9 ⚠️ Meta Attribute 清空必须用 SetXxx(0.f) 而非 SetXxx(LocalValue)

```cpp
// ❌ 错误 — SetIncomingXP(LocalIncomingXP) 是 no-op
const float Local = GetIncomingXP();
SetIncomingXP(Local);

// ✅ 正确 — 消费后归零
const float Local = GetIncomingXP();
SetIncomingXP(0.f);
```

原因：Meta Attribute 被消费后必须归零，否则 GE 再次触发（如网络预测/重同步）会导致重复处理。


### 26.10 SendXPEvent — 敌人死亡时发送 XP GameplayEvent

```
敌人死亡（PostGameplayEffectExecute 检测到致命伤害）
  ├─ CombatInterface->Die()
  └─ SendXPEvent(Props)                    ← 新增
       ├─ 获取 TargetLevel（敌人等级）
       ├─ 获取 TargetClass（敌人职业）
       ├─ GetXPRewardForClassAndLevel()     ← CurveTable 查表得到原始 XP
       └─ SendGameplayEventToActor(SourceCharacter, "Meta.IncomingXP", XP)
            ↓
        玩家 Passive GA 监听到 → SetByCaller → GE → IncomingXP
```

```cpp
void UMy_AuraAttributeSet::SendXPEvent(const FMy_EffectProperties& Props) const
{
    if (IMy_CombatInterface* CombatInterface = Cast<IMy_CombatInterface>(Props.TargetAvatarActor))
    {
        const int32 TargetLevel = CombatInterface->GetPlayerLevel();
        const EMy_CharacterClass TargetClass = IMy_CombatInterface::Execute_GetCharacterClass(Props.TargetCharacter);
        const int32 XP = UMy_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel(Props.TargetCharacter, TargetClass, TargetLevel);

        const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
        FGameplayEventData EventData;
        EventData.EventTag = GameplayTags.My_Attribute_Meta_IncomingXP;
        EventData.EventMagnitude = XP;
        UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Props.SourceCharacter, GameplayTags.My_Attribute_Meta_IncomingXP, EventData);
    }
}
```

关键点：

- `TargetCharacter` 是**敌人**（被杀者），`SourceCharacter` 是**玩家**（杀人者）
- `SendGameplayEventToActor` 发送给 `SourceCharacter`，这样玩家的 Passive GA 才能监听到
- `EventMagnitude` 携带 XP 值，Passive GA 通过 `Payload.EventMagnitude` 读取


### 26.11 ⚠️ 接口 BlueprintNativeEvent 必须用 Execute_ 调用

接口里的 `BlueprintNativeEvent` / `BlueprintImplementableEvent` 和普通类里的行为不同：

```cpp
// UHT 生成的接口函数体（.gen.cpp）
EMy_CharacterClass IMy_CombatInterface::GetCharacterClass()
{
    check(0 && "Do not directly call Event functions in Interfaces. Call Execute_GetCharacterClass instead.");
    // 直接调用 = 断言崩溃！
}
```

```cpp
// 正确的调用方式
IMy_CombatInterface::Execute_GetCharacterClass(Actor);  // ✅
```

`Execute_` 内部逻辑：先找蓝图重写（`FindFunction` + `ProcessEvent`），找不到才走 C++ `_Implementation`。

| 场景                       |      直接调     |   Execute\_  |
| ------------------------ | :----------: | :----------: |
| 接口 BlueprintNativeEvent  | ❌ check(0) 崩 |       ✅      |
| 普通类 BlueprintNativeEvent |       ✅      |      不需要     |
| 普通 virtual（无 UFUNCTION）  |       ✅      | 没有 Execute\_ |

规则：**接口里的 UFUNCTION 事件，无脑用 Execute\_**。和 Cast 不 Cast 无关——即使 Cast 成接口指针也不会绕过 `check(0)`。

---

## 二十七、PlayerInterface 桥接：AttributeSet → Character → PlayerState

> 2026-08-06，XP 流程收尾——AttributeSet 通过接口间接操作 PlayerState，UI 完整显示

### 27.1 问题：AttributeSet 不能直接依赖 PlayerState

`HandleIncomingXP` 在 AttributeSet 中执行，需要把 XP 加到 PlayerState。但 AttributeSet 是通用属性层（玩家和敌人都用），直接 include PlayerState 会导致：

- **敌人也依赖 PlayerState**——编译能过但设计上低层模块反向依赖了高层
- **紧耦合**——将来换存储方式（如存档系统接管 XP）需要改 AttributeSet


### 27.2 解决方案：接口居中翻译

```
AttributeSet                PlayerInterface              Aura_Character            PlayerState
     │                            │                            │                        │
     │  Implements<IPlayer>()?    │                            │                        │
     ├───────────────────────────►│                            │                        │
     │  Execute_AddToXP(XP)       │                            │                        │
     │ ──────────────────────────►│  AddToXP_Implementation()  │                        │
     │                            │ ──────────────────────────►│  GetPlayerState<PS>()  │
     │                            │                            │ ──────────────────────►│
     │                            │                            │       PS->AddXP(XP)    │
```

### 27.3 接口定义

```cpp
// My_PlayerInterface.h
class AURA_API IMy_PlayerInterface
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent)
    void AddToXP(int32 InXp);
};
```

### 27.4 Character 实现接口

```cpp
// Aura_Character.h — 新增接口继承
class AAura_Character : public AMyCharacter_Base, public IMy_PlayerInterface

// Aura_Character.cpp — 实现
void AAura_Character::AddToXP_Implementation(int32 InXp)
{
    AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
    check(AuraPlayerState);
    AuraPlayerState->AddXP(InXp);
}
```

`AAura_Character` 的职责：拿到 PlayerState 指针，转发 XP。自己不存数据。

### 27.5 AttributeSet 调用接口

```cpp
// My_AuraAttributeSet.cpp — HandleIncomingXP
if (Props.SourceCharacter->Implements<UMy_PlayerInterface>())
{
    IMy_PlayerInterface::Execute_AddToXP(Props.SourceCharacter, LocalIncomingXP);
}
```

`Implements<T>()` 运行时用 UHT 反射数据检测类的继承链中是否声明了该接口。敌人不实现 `IMy_PlayerInterface` → 返回 false → 整段跳过。全类型安全，不存在 nullptr 风险。

### 27.6 Implements vs Cast

|    | `Cast<T>()`     | `Implements<T>()` |
| -- | --------------- | ----------------- |
| 机制 | vtable 查找       | UHT 反射数据          |
| 需要 | T 的类定义（include） | T 的前向声明           |
| 耦合 | 紧（依赖具体类）        | 松（只依赖接口头文件）       |

AttributeSet 只需要 `#include "My_Interraction/My_PlayerInterface.h"`，不需要知道 `AAura_Character` 的存在。

### 27.7 LevelUpInfo 必须蓝图中赋值

```cpp
// My_AuraPlayerState.h
UPROPERTY(EditDefaultsOnly)
TObjectPtr<UMy_LevelUpInfo> LevelUpInfo;
```

`EditDefaultsOnly` 不会自动创建实例——必须在 PlayerState 蓝图的 Class Defaults 中手动选择 LevelUpInfo DataAsset。否则运行时 `LevelUpInfo == nullptr`，WidgetController 的 `OnXPChangedFunc` 中 `checkf(MyPS->LevelUpInfo)` 断言失败崩溃。


### 27.8 完整 XP 流程（最终版）

```
击杀敌人
  │
  └─ SendXPEvent(Props)                      ← AttributeSet 查 CurveTable 算 XP
       └─ SendGameplayEventToActor(玩家, "Meta.IncomingXP", XP值)
            │
            ▼
       玩家 Passive GA (GA_ListenForEvents)
         ├─ WaitGameplayEvent("Meta.IncomingXP")   ← 监听到
         ├─ AssignTagSetByCallerMagnitude           ← 填 XP 到 GE Spec
         └─ ApplyGameplayEffectSpecToSelf           ← GE 写入 IncomingXP
              │
              ▼
         PostGameplayEffectExecute
           ├─ HandleIncomingXP:
           │    ├─ LocalXP = GetIncomingXP()
           │    ├─ SetIncomingXP(0.f)              ← 读走清零
           │    └─ PlayerInterface::Execute_AddToXP(Character, XP)  ← 接口桥接
           │         │
           │         ▼
           │    AAura_Character::AddToXP_Implementation
           │         └─ PlayerState->AddXP(XP)
           │              ├─ XP += InXP
           │              └─ OnXPChanged.Broadcast(XP)    ← 广播委托
           │                   │
           │                   ▼
           │              WidgetController::OnXPChangedFunc
           │                   ├─ LevelUpInfo->FindLevelForXP()  ← 翻译为百分比
           │                   └─ OnXPPercentChanged.Broadcast(%)
           │                        │
           │                        ▼
           │                   UI Widget → XP 进度条更新
```

### 27.9 C++ 继承访问控制总结

| 继承方式           | public 成员变… | protected 成员变… | 外部能调接口？ |
| -------------- | ----------- | -------------- | :-----: |
| `public` 继承    | public      | protected      |    ✅    |
| `protected` 继承 | protected   | protected      |    ❌    |
| `private` 继承   | private     | private        |    ❌    |

UE 中继承接口永远用 `public`。"是一个"的关系必须对外可见。

---

## 二十八、接口 BlueprintNativeEvent、网络策略、冷却机制

> 2026-08-07，接口函数重构 + 客户端火球调试实战


### 28.1 virtual → BlueprintNativeEvent 重构要点

**改前：**

```cpp
// .h
virtual int32 GetPlayerLevel();  // 纯 C++ virtual，BP 看不见

// .cpp
int32 IMy_CombatInterface::GetPlayerLevel() { return 0; }
```

**改后：**

```cpp
// .h
UFUNCTION(BlueprintNativeEvent)
int32 GetPlayerLevel();  // UHT 生成 Execute_ + _Implementation 包装

// .cpp — 默认实现可以删掉！UHT 自动生成 virtual int32 GetPlayerLevel_Implementation() { return 0; }
```

**调用方式变化：**

| 方面            | virtual                   | BlueprintNativeEvent                                                                    |
| ------------- | ------------------------- | --------------------------------------------------------------------------------------- |
| C++ 调用        | `Cast<IXXX>(obj)->Func()` | `IXXX::Execute_Func(obj)`                                                               |
| Implements 检查 | 不需要（直接 Cast）              | `obj->Implements<UXxx>()` 先检查                                                           |
| BP 可见         | ❌                         | ✅                                                                                       |
| UHT 生成默认实现    | 需要手动在 .cpp 写              | 自动生成 return 默认值                                                                         |
| 直接调用包装函数      | —                         | 会 crash："Do not directly call Event functions in Interfaces. Call Execute_XXX instead." |

**⚠️ `Implements<>` 必须传 U 类，不能传 I 类：**

```cpp
✅ obj->Implements<UMy_CombatInterface>()   // UHT 生成的 UINTERFACE 类
❌ obj->Implements<IMy_CombatInterface>()   // I 类没有 UClass，行为未定义
```

UHT 为 I 类生成的包装函数：

```cpp
// .gen.cpp
int32 IMy_CombatInterface::GetPlayerLevel()
{
    check(0 && "Do not directly call Event functions in Interfaces. Call Execute_GetPlayerLevel instead.");
    // 永远不要直接调用！使用 Execute_GetPlayerLevel()
}
```

### 28.2 NetExecutionPolicy 四种模式

| 策略                  | 客户端激活 | 触发逻辑                  | 典型用途      |
| ------------------- | :---: | --------------------- | --------- |
| **LocalPredicted**  |  ✅ 立即 | 客户+服务端都激活；客户端先播，服务端验证 | 投射物、跳跃、冲刺 |
| **LocalOnly**       |  ✅ 立即 | 仅客户端激活；服务端不执行         | 纯UI/视觉效果  |
| **ServerInitiated** |  ⏳ 等待 | 服务端先激活→确认后客户端跟进       | 需服务端计算结果  |
| **ServerOnly**      | ❌ 不激活 | 仅服务端激活；客户端只接收属性复制     | AI技能、GM命令 |

**ServerOnly 陷阱**：属性变化会复制（法力扣了），但动画/Actor 生成不复制——客户端看不到任何反馈。

### 28.3 投射物生成架构

```
LocalPredicted + HasAuthority 守卫：

客户端 ActivateAbility → 播动画 ✅ → SpawnProjectile → HasAuthority? No → return
                                                        ↓
服务端 ActivateAbility → 播动画 → SpawnProjectile → HasAuthority? Yes → 生成火球
                                                                       ↓
                                                                Replicate 到客户端 ✅
```

**关键**：动画是"预测"的（客户端立即播），火球是"复制"的（服务端生成→同步）  
——两件事走不同路径。

### 28.4 冷却机制：GE + Tag 阻塞

```
按下技能 → CooldownGE 应用到身上
             └─ GrantedTags: Cooldown.FireBolt
                    │
                    ▼
              Ability 的 ActivationBlockedTags 包含 Cooldown.FireBolt
                    │
                    ▼
              冷却期间 TryActivateAbility → false（Tag 阻塞）
                    │
              CooldownGE 过期 → Tag 自动移除
                    │
                    ▼
              可以再次激活 ✅
```

本质：**GE 贴 Tag → Tag 阻塞 Ability → GE 过期 Tag 消失 → 解除阻塞**

### 28.5 Git Bisect 定位 Bug

```bash
git log --oneline           # 确认提交历史
git checkout <commit-hash>  # 逐个回退测试（二分法）
# 编译 → 编辑器测试 → 不行继续往回跳
# 找到最后一个"好"的版本，diff 对比下一个"坏"的版本
git checkout master         # 回到最新
```

本次实战经验：bug 不一定是你最近引入的——可能藏了很久。先确认是哪个 commit 引入的，再分析改动。盲目回退自己的最新改动会浪费排查时间。

---

## 二十九、UE5 相机系统：SpringArm + Camera 完全指南

> 2026-08-11，C++ 构造函数配置相机，理解各种旋转参数，主流游戏配置对比

### 29.1 旋转的三个基本轴

```
Pitch = 点头（绕 Y 轴：上下摆头）
Yaw   = 摇头（绕 Z 轴：左右转身）
Roll  = 歪头（绕 X 轴：侧着头靠肩膀）

放角色身上：
  Pitch → 身体前倾/后仰（别开，角色会躺倒）
  Yaw   → 全身左右转
  Roll  → 歪身子（几乎永远不开）
```

三个开关在 Pawn 上的效果：

| 参数                            | 开了的效果                  |
| ----------------------------- | ---------------------- |
| `bUseControllerRotationYaw`   | 鼠标左右移 → 角色原地转向         |
| `bUseControllerRotationPitch` | 鼠标上下移 → 角色前倾后仰（**别开**） |
| `bUseControllerRotationRoll`  | 鼠标侧移 → 角色歪身子（**永远别开**） |

### 29.2 旋转控制链

```
Controller（鼠标/手柄输入）
  → Pawn::ControlRotation（存储累积旋转值）
    → SpringArm（可选：跟不跟这个旋转）
      → Camera（挂在弹簧臂末端）
```

**关键**：`bUsePawnControlRotation` 里的 "Pawn" 有误导性。数据确实存在 Pawn 上，但**值是由 Controller 写入的**：

```
手柄右摇杆 → PlayerController::AddYawInput/AddPitchInput
           → 写入 Pawn::ControlRotation
           → SpringArm 读这个值来旋转
```

Controller 是"方向盘"，Pawn::ControlRotation 是"转向机"，SpringArm 的开关决定"跟不跟转向机走"。

### 29.3 三个关键开关

| 开关                                     | 在哪设       | 含义                                  |
| -------------------------------------- | --------- | ----------------------------------- |
| `bUseControllerRotationYaw/Pitch/Roll` | Pawn（角色）  | 角色的身体跟不跟鼠标转                         |
| `SetUsingAbsoluteRotation(bool)`       | SpringArm | true=世界绝对旋转；false=跟 Pawn/Controller |
| `bUsePawnControlRotation`              | SpringArm | 弹簧臂跟不跟 Pawn::ControlRotation        |

**重要**：`bUsePawnControlRotation = true` 会**覆盖** `SetRelativeRotation` 手动设置的旋转值。因为弹簧臂直接读 ControlRotation（默认 0° 水平），不理 RelativeRotation。


### 29.4 三种主流配置

#### FPS / 越肩第三人称（使命召唤、吃鸡）

```
体验：鼠标完全控制视角旋转，角色身体 Yaw 跟鼠标，相机全跟
```

```cpp
// Pawn（角色）
bUseControllerRotationYaw   = true;   // 鼠标左右 → 角色转
bUseControllerRotationPitch = false;
bUseControllerRotationRoll  = false;

// SpringArm — 跟 Controller 旋转
SpringArm->bUsePawnControlRotation = true;
// 不调 SetUsingAbsoluteRotation（默认 false = 跟 Pawn Rotation）

// Camera — 挂在弹簧臂末端，不用再设
Camera->bUsePawnControlRotation = false;
```

#### 黑魂 / 怪猎（右摇杆转视角，角色不转）

```
体验：右摇杆看风景，角色身体跟移动方向转，和相机解耦
```

```cpp
// Pawn（角色）— 不跟右摇杆
bUseControllerRotationYaw   = false;  // 角色身体不跟相机
bUseControllerRotationPitch = false;
bUseControllerRotationRoll  = false;

// 角色跟移动方向（左摇杆）
GetCharacterMovement()->bOrientRotationToMovement = true;

// SpringArm — 跟右摇杆（Controller）
SpringArm->bUsePawnControlRotation = true;

// Camera
Camera->bUsePawnControlRotation = false;
```

#### Top-Down / MOBA（暗黑、LOL）

```
体验：相机固定俯角，鼠标只移动角色/释放技能，不转视角
```

```cpp
// Pawn（角色）— 全 false
bUseControllerRotationYaw   = false;
bUseControllerRotationPitch = false;
bUseControllerRotationRoll  = false;

// 角色朝移动方向转
GetCharacterMovement()->bOrientRotationToMovement = true;

// SpringArm — 固定俯角，世界绝对旋转
SpringArm->SetUsingAbsoluteRotation(true);          // 不受任何人影响
SpringArm->SetRelativeRotation(FRotator(-45, 0, 0)); // 45° 斜向下
SpringArm->bDoCollisionTest = false;                // 不撞墙拉近
SpringArm->TargetArmLength = 800.f;                 // 弹簧臂长度

// Camera — 不跟任何旋转
Camera->bUsePawnControlRotation = false;
```

### 29.5 bUsePawnControlRotation 和 SetRelativeRotation 的互斥

```
bUsePawnControlRotation = false → 用你手动设的 RelativeRotation（-45° 生效）
bUsePawnControlRotation = true  → 无视 RelativeRotation，用 ControlRotation（默认 0° 水平）
```

如果设了 `bUsePawnControlRotation = true` 但没写输入处理，ControlRotation 默认 `(0,0,0)`，相机就变成水平方向。需要手动设初始 ControlRotation：

```cpp
// PlayerController::BeginPlay
SetControlRotation(FRotator(-45.f, 0.f, 0.f));
```

### 29.6 Camera 的 bUsePawnControlRotation 基本不需要管

Camera 是 SpringArm 的子节点，Transform 完全继承自 SpringArm。SpringArm 已经把旋转管死了，Camera 设 `false` 即可。设 `true` 反而可能产生奇怪的双重旋转。

### 29.7 写 ControlRotation 但不使用 = 没影响

`AddYawInput` / `SetControlRotation` 只是往 Pawn::ControlRotation 写值。如果 SpringArm 的 `bUsePawnControlRotation = false`，没人读这个值，写了也等于白写。对游戏表现零影响。

---

## 三十、Niagara 粒子面向相机 & 构造函数组件创建细节

> 2026-08-11

### 30.1 Niagara 升级特效始终面向相机

```cpp
const FVector CameraLocation = TopDownCameraComponent->GetComponentLocation();
const FVector NiagaraLocation = LevelUpNiagaraComponent->GetComponentLocation();
const FRotator ToCamera = (CameraLocation - NiagaraLocation).Rotation();
LevelUpNiagaraComponent->SetWorldRotation(ToCamera);
```

`ToCamera` 是**绝对世界朝向**（从 Niagara 指向相机的方向），不是"旋转差值"。用 `SetWorldRotation` 直接设到位。

### 30.2 为什么不用 AddLocalRotation

`AddLocalRotation` 是在**当前旋转上叠加增量**，在 Local 空间加。

- `SetWorldRotation(ToCamera)`：**"你的朝向 = 这个方向"** → 正对相机 ✅
- `AddLocalRotation(ToCamera)`：**"在你的朝向上再扭这么一个幅度"** → 语义不对，且如果父组件有旋转，Local 和 World 空间不重合会歪 ❌

### 30.3 bAutoActivate 是成员变量不是函数

```cpp
// ❌ 编译错误 C2064
LevelUpNiagaraComponent->bAutoActivate(false);

// ✅ 正确
LevelUpNiagaraComponent->bAutoActivate = false;
```

`bAutoActivate` 是 `UActorComponent` 的 public 成员变量，赋值不是函数调用。

### 30.4 统计帧率命令

```
stat fps       — 显示帧率（再输一次关闭）
stat unit      — 帧时间详情（Game/Draw/GPU 耗时）
stat none      — 一次性关闭所有 stat
```

---

## 三十一、AttributePoint/SpellPoint 点数系统 + 菜单初始广播

> 2026-08-14。属性点/法术点系统：PlayerState 存储复制 + Character 转发 + 菜单 WidgetController 初始广播。核心是两个模式："双入口广播"和"事件驱动 UI 要补存量"。

### 31.1 完整链路

```
升级 GE → My_AuraAttributeSet::PostGameplayEffectExecute 算奖励
  → Execute_AddToAttributePoint(SourceCharacter, 奖励)
  → AAura_Character::AddToAttributePoint_Implementation   ← 转发（曾漏成 TODO，是断链点）
  → AMy_AuraPlayerState::AddAttributePoint()
  → OnAttributePointChanged.Broadcast
      ├─ 服务器：AddAttributePoint 内直接广播
      └─ 客户端：OnRep_AttributePoint → 广播（复制流程见 25.11）
  → 菜单 OnPlayerAttributeChanged → 点数文本
```

### 31.2 PlayerState 端四件套（与 Level/XP 完全同款）

```cpp
UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_AttributePoint)
int32 AttributePoint;

void SetAttributePoint(int32 n) { AttributePoint = n; OnAttributePointChanged.Broadcast(AttributePoint); }  // 服务器
void AddAttributePoint(int32 n) { AttributePoint += n; OnAttributePointChanged.Broadcast(AttributePoint); } // 服务器
void OnRep_AttributePoint(int32 Old) { OnAttributePointChanged.Broadcast(AttributePoint); }                 // 客户端
// DOREPLIFETIME(AMy_AuraPlayerState, AttributePoint);
```

`SpellPoint` 同理。**每个可复制点数据都要凑齐：属性 + DOREPLIFETIME + OnRep + Set/Add + 委托**，是一套固定模板。

### 31.3 菜单初始广播的坑（BroadcastInitiaValues）

WidgetController 两个阶段分工不同：

| 函数                            | 职责             | 时机    |
| ----------------------------- | -------------- | ----- |
| `BroadcastInitiaValues`       | 推当前值（存量）       | 创建时一次 |
| `BindCallbacksToDependencies` | 绑委托，响应将来变化（增量） | 创建时一次 |

**坑**：只绑委托、不广播初始值 → 菜单首次打开显示 0/陈旧。

**原理**：委托是"时点事件"，只能通知到"那一刻已存在的监听者"。升级发生在菜单创建**之前**，lambda 注册晚于变化 → 错过。且 UI 是**被动接收**（解耦架构），不会主动查数据。

**修复**：`BroadcastInitiaValues` 里主动查一次当前值：

```cpp
AMy_AuraPlayerState* MyPS = Cast<AMy_AuraPlayerState>(PlayerState);
if (MyPS)
{
	OnPlayerAttributeChanged.Broadcast(MyPS->GetAttributePoint());
}
```

**通用原则：创建时补存量，变化时推增量，两条路都得有。**（XP 进度条 25.9 同款坑）

### 31.4 WidgetController 单例 + AddLambda 重复绑定坑

HUD 用 `if (XxxWidgetController == nullptr)` 缓存控制器，保证只创建一次：

```cpp
if (MenuWidgetController == nullptr)
{
	MenuWidgetController = NewObject<...>(this, MenuWidgetControllerClass);
	MenuWidgetController->SetWidgetControllerParams(WCParams);
	MenuWidgetController->BindCallbacksToDependencies();  // 只在这里执行一次
}
return MenuWidgetController;
```

**去掉守卫的坑**：每次创建都调 `BindCallbacksToDependencies` → `AddLambda([this])` 往 PlayerState 委托上**累积**绑定。打开菜单 N 次 → 一次点数变化触发 N 次广播（浪费）；旧控制器被 GC 后 lambda 还挂着（访问已销毁 UObject → 崩溃）；强捕获让旧对象泄漏。

**这个守卫保证了"绑定一次"的不变式**——所有 `AddLambda` 代码都依赖它。

### 31.5 子 widget Assign 与菜单 Broadcast 的时序

菜单是 Overlay 的子 widget：子 widget（行）做 Assign，菜单做 Broadcast。

```
子 widget Construct → 自己调 My_GetMenuWidgetController（创建控制器 + C++ 绑定）
  → Assign OnAttributeInfo / OnPlayerAttributeChanged
菜单 Construct → 调 My_GetMenuWidgetController（返回缓存）→ Broadcast Initial Values
```

**关键**：

- UMG 子 widget 先 Construct、父后 Construct → 时序天然正确
- 子 widget 必须**自己拿控制器**（`My_GetMenuWidgetController`），不能等父传——否则 Assign 绑空
- 所有调用走同一 HUD → 同一控制器，不会创建第二个（见 31.4）

## 三十二、网络架构：客户端/服务器分工、Ability UI 显示链路、InputTag 一物三用

### 32.1 核心心法：一套代码，两种角色

服务器和客户端运行的是**同一份代码**（同一引擎、同一 Actor 类、同一函数）。区别是"角色"：

- **服务器 = 裁判**：持有权威数据、执行规则；没有 UI、没有输入、没有渲染
- **客户端 = 观众**：有 UI、有输入；只有数据的复制副本

比喻：裁判和观众站在同一个球场看同一场球（世界状态同步），但吹哨、记分只有裁判有权。

### 32.2 客户端与服务器各自拥有什么（修正"服务器什么都有"）

"服务器什么都有"只说对一半：**服务器有所有数据的真值，但没有 UI/输入**。

|         | 客户端           | 服务器              |
| ------- | ------------- | ---------------- |
| UI / 按钮 | ✅（Overlay、菜单） | ❌ 不创建 UMG Widget |
| 输入（键鼠）  | ✅             | ❌ 无头运行           |
| 渲染      | ✅             | ❌                |
| 数据      | 复制副本          | 权威真值             |
| 规则执行    | 预测/表现         | 权威执行             |

**"拥有"分两种：数据副本人人有，权威身份只属服务器。**

### 32.3 PlayerController 分配

规则：**服务器为每个连入的玩家 spawn 一个 PC，且每个 PC 只复制给对应的拥有者客户端**（`bOnlyRelevantToOwner`）。

```
服务器: PC[玩家1] PC[玩家2] + 所有权威数据
客户端1: PC[玩家1]（只看到自己）+ 所有玩家的 PlayerState 副本
客户端2: PC[玩家2]（只看到自己）+ 所有玩家的 PlayerState 副本
```

- PC 只对拥有者相关 → 客户端代码里 `PlayerController->GetPlayerState()/GetHUD()` 永远是"自己"的 → UI、WidgetController、按钮都是自己的
- PlayerState 复制给**所有**客户端（要看别人等级/血量），但只有服务器能改真值
- 服务器持有所有 PC 的权威实例，但**不执行 UI**

### 32.4 三种同步机制（同一段代码如何分流）

"都运行同一段代码"的真实含义：**每个函数都存在于两端，但只有匹配角色的一端真正执行函数体**。三种标记决定谁执行：

1. **Replication**：`UPROPERTY(ReplicatedUsing=OnRep)` 服务器改值 → 复制 → 客户端 OnRep 只在客户端跑
2. **Server RPC**：`UFUNCTION(Server, Reliable)` 客户端调用 → `_Implementation` 只在服务器执行
3. **Client RPC**：`UFUNCTION(Client, Reliable)` 服务器调用 → `_Implementation` 只在客户端执行（例：`ClientEffectApplied`）

### 32.5 为什么服务器"没有按钮" + 升级链路职责划分

按钮属于人机交互，**只有客户端创建**。服务器的工作是接收请求、验证、执行规则，它不"操作 UI"。

升级按钮完整链路（本项目 My_ 版已实现）：

```
客户端: 按钮点击 → AttributeMenuWC::UpgradeAttribute → ASC::UpgradeAttribute
         → 查 GetAttributePointFormPlayerState() > 0（客户端缓存值，防呆）
         → ServerUpgradeAttribute()（Server RPC，客户端函数体不执行）
服务器: ServerUpgradeAttribute_Implementation
         → 再查点数（权威真值，防作弊）
         → SendGameplayEventToActor(属性Tag) → 改属性
         → AddToAttributePoint(-1)
结果: 复制回客户端 → 菜单刷新显示
```


### 32.6 Ability UI 显示链路（OnAbilityGiven 双路径）

**问题根源**：`GiveAbility` 只在服务器 + multicast 委托不跨网络 → 客户端 UI 收不到"能力已就绪"的通知。

**双路径补广播**：

```
服务器: AddCharacterAbilitiesFromASC → GiveAbility
         → bStartupAbilityGiven=true（服务器的副本）
         → OnAbilityGiven.Broadcast（只对本机 UI=监听服务器主机有用）
客户端: ActiveAbilities 复制下来 → OnRep_ActivateAbilities
         → bStartupAbilityGiven:false→true（客户端的副本）
         → OnAbilityGiven.Broadcast（本地补广播）
```

**bStartupAbilityGiven 是非复制属性，每台机器一份**：

- 服务器在 AddCharacterAbilitiesFromASC 置 true
- 客户端在 OnRep_ActivateAbilities 置 true
- 作用：OnRep 会多次触发（以后加新能力数组再变），旗标保证只初始化一次

**WidgetController 时序兜底（存量/增量）**：

```cpp
if (AuraASC->bStartupAbilityGiven)
    OnInitializeStartupAbilities(AuraASC);       // 存量：直接拉当前列表
else
    AuraASC->OnAbilityGiven.AddUObject(...);      // 增量：订阅等广播
```

竞态：`GiveAbility` 和 "HUD 创建 WidgetController" 时序不定。if/else 两种顺序都覆盖。

完整链路：服务器 PossessedBy → InitAbilityActorInfo → AddCharacterAbilities（HasAuthority 保险）→ GiveAbility → ActiveAbilities 复制 → 客户端 OnRep → 广播 → WidgetController if/else → OnInitializeStartupAbilities → ForEachAbility 遍历 → 查 AbilityDA → OnAbilityInfo.Broadcast → 图标显示。

### 32.7 没有 OnRep 的后果（远程客户端必坏，不是"运气"）

⚠️ 修正：删掉 OnRep 不是"运气好能显示/运气不好不显示"，而是**远程客户端 100% 必坏**。

原因：客户端 `bStartupAbilityGiven` 永远 false（非复制 + 只有 OnRep 置位）→ WidgetController 永远走 else 订阅 → 广播无人发 → 技能栏永远空白。

"运气"只是描述"没有 if/else 只靠订阅"的旧写法；有了 OnRep + if/else，两种时序都覆盖，不靠运气。

| 机器      | 没有 OnRep 的后果    |
| ------- | --------------- |
| 远程客户端   | ❌ 必坏            |
| 监听服务器主机 | ✅ 靠服务器广播直通本机 UI |
| 单机      | ✅ 同上            |

### 32.8 InputTag 一物三用：设置 → 存储 → 输入路由 + UI 显示

同一个 Tag，三个环节：

```
① 设置：Ability BP 的 StartUpInputTag = My_InputTag.1
② 存储：AddCharacterAbilitiesFromASC
         AbilitySpec.DynamicAbilityTags.AddTag(StartUpInputTag)  // tag 跟 spec 复制到客户端
③ 两条消费路径，读同一 DynamicAbilityTags：
   输入路由：按"1" → InputConfig 查 My_InputTag.1 → ASC 遍历
            spec.DynamicAbilityTags.HasTagExact(Tag) → 激活 ✅
   UI 显示：GetInputTagFromAbilitySpec 从 DynamicAbilityTags 读回 tag
            → info.InputTag → 图标显示"1" ✅
```

**UI 不是自己猜按键，而是把能力身上存的 tag 读出来显示 → 永远和输入绑定一致。**

tag 是"按键身份证"不是物理键：物理键→tag 映射在 InputConfig DataAsset 改；tag→能力 匹配靠 StartUpInputTag 改。

### 32.9 升级按钮 Anti-cheat 细节（本次实现回顾）

本次 `ServerUpgradeAttribute_Implementation` 的服务器校验：

```cpp
if (IMy_PlayerInterface::Execute_GetAttributePointFormPlayerState(GetAvatarActor()) <= 0) return;
```

✅ 已修正为 `<= 0`：等于 0 就 return，保证永不为负。客户端 `> 0` 是防呆、服务器 `<= 0` 才是防作弊边界。


### 32.10 GAS 执行顺序：GE 执行中 SetHealth(GetMaxHealth()) 读到旧 Max

**症状**：升级时 `PostGameplayEffectExecute` 里 `SetHealth(GetMaxHealth())`，MaxHealth 只升了上限、血量没跟着补满。

**原因**：两条时间线错开——

```
GE 执行过程中：
  InternalExecuteMod → PreAttributeChange → 写 BaseValue
  → PostAttributeChange → PostGameplayEffectExecute   ← 此刻在此
  → 整条 GE 完成后 → UpdateAllAggregators 全局刷新     ← MMC 在这里才跑
```

- Instant GE 的 `PostGameplayEffectExecute` 在**聚合器刷新之前**执行
- MaxHealth 是 MMC（MMC 依赖 VIgor + Level）算出来的**聚合值**，此时还没重算 → `GetMaxHealth()` 读到的还是旧上限
- 所以升级补满不能写在 GE 执行中，只能**置标记**，等 MMC 刷新后补

**修法（教程 bool 标记法）**——`My_AuraAttributeSet`：

```cpp
// 升级分支：只置标记，不 SetHealth
bTopOffHealthOnLevelUp = true;
bTopOffManaOnLevelUp   = true;

// PostAttributeChange：MMC 已刷新，MaxHealth/MaxMana 已是新值，再补满
if (bTopOffHealthOnLevelUp && Attribute == GetMaxHealthAttribute())
{
    SetHealth(GetMaxHealth());
    bTopOffHealthOnLevelUp = false;
}
if (bTopOffManaOnLevelUp && Attribute == GetMaxManaAttribute())
{
    SetMana(GetMaxMana());
    bTopOffManaOnLevelUp = false;
}
```

**要点**：`PostAttributeChange` 对所有类型 GE 都触发（含 Infinite），也晚于聚合器刷新——所以补满（读 GetMaxHealth）必须放这里，不能放 `PostGameplayEffectExecute`。


### 32.11 AbilityTag [None] 报错：被动技能没配 My_Abilities tag

**症状**：PIE 2 人 ListenServer 报 `Can not find info form AbilityTag [None]`，单人不报。

**链路**：Overlay 遍历 ASC 所有能力 → `GetAbilityTagFromAbilitySpec` 找 `My_Abilities.*` 前缀 → 被动技能没配 → 返回 None → `FindAbilityInfoFromTag(None)` 查不到 → 报错。

**为什么 1P 不报、2P 报**——给能力的顺序：

```
AddCharacterAbilities：
  ① AddCharacterAbilitiesFromASC(主动)     → 结束即广播 OnAbilityGiven
  ②（此刻被动还没给，遍历不到 → 1P 不报错）
  ③ AddCharacterPassiveAbilitiesFromASC(被动)
```

- 1P：广播发生在 ③ 之前 → 被动不在列表 → 不报
- 2P：客户端能力整体复制，`OnRep_ActivateAbilities` 触发广播时被动已在列表 → 遍历到它 → [None]

**无害**：被动不需要图标，UI 忽略空 info，只是日志难看。

**修法**：`OnInitializeStartupAbilities` lambda 加守卫：

```cpp
const FGameplayTag AbilityTag = AuraASC->GetAbilityTagFromAbilitySpec(AbilitySpec);
if (AbilityTag.IsValid())  // 跳过被动这类没配 My_Abilities tag 的能力
{
    FMy_AuraAbilityInfo info = AbilityDA->FindAbilityInfoFromTag(AbilityTag);
    info.InputTag = AuraASC->GetInputTagFromAbilitySpec(AbilitySpec);
    OnAbilityInfo.Broadcast(info);
}
```

其拓扑根源见下节 32.12。


### 32.12 PIE ListenServer 多人测试拓扑（镜像 pawn 是万恶之源，两个 bug 同一根源）

先理解**标准网络模型**（任何 UE 多人游戏都一样）：



- 所有玩家的**真实 pawn 都住在服务器世界**（Auth=1）——真正算 gameplay 的地方
- 每个客户端有**自己的客户端视图世界**：服务器把状态复制过来，客户端看到的是**副本**（Auth=0）
  - 自己控制的那份副本 = **自主代理**：本地预测，操作经 RPC 发到服务器、作用在服务器世界的真实 pawn 上
  - 别人的角色 = **模拟代理**：纯展示，跟着服务器数据走
- **pawn 总数公式**：服务器世界永远只有 **N 个真实 pawn**；每个客户端视图里有 **N 个副本**。总数 = N + N×客户端数 = **N²**：2P=4、3P=9（不是 6——每个客户端看到的是**所有** N 个角色的副本，不只"自己+别人"各 1 个）

PIE 2 人 + ListenServer 时，编辑器给**每个连接**各建一个"客户端视图世界"——连**主机连接也有**（这是 PIE 特有）：

```
服务器世界（权威，唯一）             主机的客户端视图（PIE 特有）    客户端的客户端视图
├─ pawn A  Auth=1 主机真实           └─ pawn A' Auth=0 主机看自己    └─ pawn B' Auth=0 客户端看自己
└─ pawn B  Auth=1 客户端真实
→ 一共 4 个 pawn（2×Auth=1 + 2×Auth=0）
```

| pawn | 在哪        | Role   | 是什么                                             |
| ---- | --------- | ------ | ----------------------------------------------- |
| A    | 服务器世界     | Auth=1 | 主机玩家的真实 pawn（权威）                                |
| B    | 服务器世界     | Auth=1 | **客户端玩家的真实 pawn（权威）**——客户端所有操作最终作用在这            |
| A'   | 主机的客户端视图  | Auth=0 | 主机"看自己"的副本。**PIE 特有**：打包后主机直接看服务器世界，没有这个镜像      |
| B'   | 客户端的客户端视图 | Auth=0 | 客户端自己控制的副本（自主代理）。**所有多人模式都有**，真实数据在服务器 pawn B 上 |

**关键区别：两个镜像 pawn 的 ASC 归属不同**

| 谁的镜像   | 用的 ASC                                                           | 二次 InitAbilityActorInfo 的后果                                   |
| ------ | ---------------------------------------------------------------- | ------------------------------------------------------------- |
| 主机 A'  | **共享主机权威 PlayerState/ASC**（主机 PC 驻留服务器世界，同一份 ASC 被两个 pawn 先后初始化） | 权威 ASC 上**二次施放属性 GE** → 覆盖 MMC 捕获链 → 升级 MaxHealth 不重算（430 钉死） |
| 客户端 B' | **独立的非权威 ASC**                                                   | 二次施放 GE 是 no-op（只改显示、不改数据）→ 一直正常                              |

**主机进程里实际执行的初始化**（PIE 所有世界都在同一进程跑）：

```
服务器世界：  A → PossessedBy → Init ①（主机权威 ASC）
             B → PossessedBy → Init ②（客户端B的权威 ASC）
复制视图世界：A' → OnRep_PlayerState → Init ①'（同一份权威 ASC ← 二次！）
             B' → OnRep_PlayerState → Init（客户端B的非权威副本，无害）
```

主机端有 A、B 两个角色，但初始化执行时 **A 和 A' 把同一个权威 ASC 碰了两遍**（①+①'）——A' 那次的 `InitializeDefaultAttribute` 二次施放属性 GE，就是断 MMC 链的那一下。

**为什么 2P 才会出问题、单人/客户端不出**：镜像 pawn 只在编辑器多窗口 PIE 里存在；它二次跑 `My_InitAbilityActorInfo()` 会重复两件事——

1. 二次施放属性 GE（`InitializeDefaultAttribute`）→ 断 MMC 捕获链 → **MaxHealth bug**
2. 重新 `InitOverlay` → 重新遍历全部能力 → 此时被动技能已在列表（无 `My_Abilities` tag）→ **AbilityTag [None] 报错**

**打包后为什么没有**：

| 环境              | 主机结构                                  | 会不会二次施放 |
| --------------- | ------------------------------------- | ------- |
| 打包 ListenServer | 主机视图 = 服务器世界本身，一个 pawn、一次 PossessedBy | 不会      |
| 打包 Dedicated    | 主机是普通客户端，独立进程，非权威 ASC，GE 施放 no-op     | 不会      |
| PIE 2 人         | 主机多一个镜像 pawn，共享权威 ASC                 | 会 ← 唯一  |

> 补充：打包的**客户端**视图里也仍有 A'（它看到的"主机"副本），也会跑 `OnRep_PlayerState` → `My_InitAbilityActorInfo` → 施放 GE——但用的是客户端**非权威 ASC 副本**，改的是本地临时值、随即被服务器复制覆盖，**碰不到主机权威 ASC** → 无害。关键区别始终是：**A' 拿到的是不是权威 ASC**。

**调试要点**：

- 数 pawn / 看镜像：`My_InitAbilityActorInfo` 里打 `GetLocalRole()`，`Role_Authority`=真 pawn、`Role_SimulatedProxy`=镜像
- 结论：这两个 bug 是 **PIE 测试工具的产物**，不是游戏逻辑错误，打包多人不受影响（建议打包实测一次确认）

## 三十三、WidgetController 架构深入 + UMG ViewModel（MVVM）对比

> 本节回答三个问题：为什么 AuraWidgetController 里放两套 4 个成员、Broadcast/BindCallbacks 到底在哪被调用、以及社区这套"Controller"模式在工业界/官方视角的定位（MVVM）。


### 33.1 为什么 AuraWidgetController 有两套 4 个成员（懒加载 getter = memoization）

`UAuraWidgetController` 里实际是 8 个成员 + 4 个 getter：

| 泛型 4 个（基类类型）             | 派生 4 个（Aura 类型）              | getter         |
| ------------------------ | ---------------------------- | -------------- |
| `PlayerController`       | `AuraPlayerController`       | `GetAuraPC()`  |
| `PlayerState`            | `AuraPlayerState`            | `GetAuraPS()`  |
| `AbilitySystemComponent` | `AuraAbilitySystemComponent` | `GetAuraASC()` |
| `AttributeSet`           | `AuraAttributeSet`           | `GetAuraAS()`  |

**分工**：

- 泛型 4 个由 `SetWidgetControllerParams()` 原样存入（来自 `FWidgetControllerParams`），负责**解耦**——设置阶段不关心具体类型。
- 派生 4 个是 getter 里 `Cast` 的**缓存结果**，负责**类型安全访问**——真正干活要用派生类型（`GetAbilityTagFromSpec`、`ForEachAbility` 等只有 `UAuraAbilitySystemComponent` 有）。

**懒加载模式**（memoization）：

```cpp
AAuraPlayerController* UAuraWidgetController::GetAuraPC()
{
    if (AuraPlayerController == nullptr)      // 只有第一次才 cast
    {
        AuraPlayerController = Cast<AAuraPlayerController>(PlayerController);
    }
    return AuraPlayerController;               // 之后直接读缓存
}
```

与"每处直接 cast"完全等效，只是：

1. 调用点更短（`GetAuraPC()->X()` vs `Cast<AAuraPlayerController>(PlayerController)->X()`）
2. **整个生命周期只 cast 一次**（`ForEachAbility` 对每个能力回调 lambda 里反复访问时才有意义）
3. 泛型→派生是**单点翻译**：具体类型将来变了只改 getter 一处

> 注意：这是**工程整洁度偏好**，不是功能必需。每处直接 cast、或在 `SetWidgetControllerParams` 里 eager cast 都行，效果一样。


### 33.2 BroadcastInitiaValues / BindCallbacksToDependencies 到底在哪被调用

完整调用链（My_ 版）：

```
AAura_Character::My_InitAbilityActorInfo()          ← PossessedBy(服务器) 和 OnRep_PlayerState(客户端) 都会进
└─ AuraHUD->InitOverlay(PC, PS, ASC, AS)             (Aura_Character.cpp:185)
   ├─ CreateWidget 创建 OverlayWidget
   ├─ GetOverlayWidgetController()                   ← 首次懒创建
   │    ├─ NewObject
   │    ├─ SetWidgetControllerParams(WCParams)
   │    └─ BindCallbacksToDependencies()             ← ① 绑委托在这（HUD getter 内）
   ├─ OverlayWidget->SetWidgetController(Controller) ← 触发蓝图 WidgetControllerSet()
   ├─ OverlayWidgetController->BroadcastInitiaValues() ← ② 广播在这（必须在 ① 之后）
   └─ OverlayWidget->AddToViewport()
```

**两个关键时序**：

1. `BindCallbacksToDependencies()` 在 HUD 的 `GetXXXWidgetController()` 里、controller 首次 NewObject 后调用——**订阅数据源的变化委托**（属性一变 controller 收到再转播给 widget）。
2. `BroadcastInitiaValues()` 必须在 `SetWidgetController` **之后**调用——广播是触发委托，widget 还没把自己的委托绑到 controller 上时，广播就"发给了空气"。顺序不能反。

**Menu 不同**：Menu 的 `BroadcastInitiaValues()` **不在 C++ 里调用**。蓝图 WBP_AttributeMenu 打开时调 `My_GetMenuWidgetController()`（静态库函数）→ 内部走 HUD `GetMenuWidgetController()`（**此时 BindCallbacks 已在 C++ 里跑完**）→ 蓝图拿到"绑定完毕的成品"后再调 `BroadcastInitiaValues()`。所以蓝图里只有广播、没有 BindCallbacks——后者是纯 C++ 函数（无 UFUNCTION），蓝图根本调不到，也不需要调。


### 33.3 Overlay 与 Menu 的创建路径为什么不同（谁决定"什么时候创建"）

|                                  | Overlay                      | Menu        |
| -------------------------------- | ---------------------------- | ----------- |
| 何时创建                             | 游戏开始（InitOverlay 固定入口）       | 玩家按键打开时     |
| 谁触发                              | C++（角色初始化链自动）                | 蓝图（输入事件/按钮） |
| controller 来源                    | C++ 直接 `SetWidgetController` | 蓝图调静态函数     |
| `My_GetXXXWidgetController` 是否用到 | ❌（grep 只有定义无调用）              | ✅           |

**根因**：创建时机由"谁"决定。Overlay 是常驻 HUD，角色初始化时 PC/PS/ASC/AS 必然就绪，C++ 有明确时机（`InitOverlay`）。Menu 是"玩家想开才要"，触发点是输入事件、代码在蓝图——C++ 初始化链不可能预知玩家何时按键，所以需要一个蓝图随时能调的入口。静态函数就是封装了"取 PC→HUD→PS/ASC/AS→组参数"的样板代码，蓝图一个节点搞定。

**为什么不启动时就创建好藏着**：省资源（菜单 WBP 常驻不用浪费）+ 刷新时机对（打开才广播一次）+ 绑定只跑一次（controller 被 HUD 缓存，第二次打开复用同一个、只重新广播不重复绑定）。

### 33.4 控制器数量 = 面板数量，子 Widget 共享

整个 UI 只有**少数几个 controller**，每个对应一个"面板"，面板内所有子 Widget 共享它：

| 面板                  | 共享 controller                 |
| ------------------- | ----------------------------- |
| Overlay（血条/蓝条/技能球…） | OverlayWidgetController       |
| AttributeMenu（属性行…） | AttributeMenuWidgetController |
| SpellMenu           | SpellMenuWidgetController     |

子 Widget 不自己持有 controller，通过父级面板的 `WidgetController`（`SetWidgetController` 触发蓝图 `WidgetControllerSet()` 事件）传下来。为什么一个面板只用一个：**数据源相同**（都读同一 ASC/AttributeSet）+ **委托是一对多广播**（血条绑 Health、蓝条绑 Mana，同一 controller 转播）+ **HUD 是唯一创建者与缓存点**。

### 33.5 这套模式是行业标准吗

**结论：原理是，类不是。**

- `AuraWidgetController` 这个具体类是 **GAS 社区教程约定**（Stephen Ulibarri 的 Aura 课程），不是 Epic 官方、也不是全行业通用。
- 背后的**设计原则**（UI 与数据源解耦、一屏一适配器、懒创建缓存、委托驱动更新）是行业共识，对应 **MVVM / MVC / Presenter** 模式。
- **UE5 官方现代化路线**：UMG ViewModel（MVVM），5.1+ 内置，用 FieldNotify + 编辑器拖线绑定。
- **Epic 官方示例 Lyra 根本不用 WidgetController**：UI 直接组件取数 + `UGameplayMessageSubsystem` 事件总线。


### 33.6 UMG ViewModel（MVVM）是什么、怎么用（血条例子）

UMG ViewModel = **UE5 内置 MVVM 框架**。WidgetController 是"手写 MVVM"，ViewModel 是"引擎帮你做 MVVM"——不用手动委托/Broadcast，属性一变引擎自动通知绑定的控件。

**核心三件套**：

```cpp
UCLASS()
class UMy_HealthViewModel : public UMVVMViewModelBase
{
    GENERATED_BODY()
public:
    void SetHealthPercent(float NewValue)
    {
        UE_MVVM_SET_PROPERTY_VALUE(HealthPercent, NewValue); // 设值 + 通知（值没变自动跳过）
    }
private:
    UPROPERTY(FieldNotify, Setter, Getter)   // 声明"可被监听"
    float HealthPercent = 0.f;
};
```

- `UMVVMViewModelBase`：VM 基类
- `FieldNotify`：声明该属性可被监听
- `UE_MVVM_SET_PROPERTY_VALUE`：设值并触发通知，内置"值没变就跳过"守卫

**使用 4 步**：

1. 建 VM 类（继承 `UMVVMViewModelBase`）
2. Widget BP 的 MVVM 面板加 ViewModel Source（`Create Instance` 模式：widget 构建时自动 new、销毁时自动释放）
3. 设计器选中控件属性（如 ProgressBar.Percent）→ 绑定图标 → Create Binding → 选 VM + 属性路径（如 `MyHealthVM.HealthPercent`）
4. 事件里 `Init(ASC)` 喂数据：VM 订阅 ASC 属性变化委托，收到变化就 `Set` 自己的属性

**数据流对比**：

```
WidgetController：ASC变 → 订阅lambda → controller手动Broadcast → widget手动Set控件
MVVM：            ASC变 → VM订阅委托 → VM里 Set → FieldNotify自动通知 → ProgressBar自动刷新
```

**唯一省掉的环节就是"手动通知 UI"**——取数、订阅这些活 VM 照样要写。绑定首次评估时自动读当前值，所以连"广播初始值"都不用了。

### 33.7 MVVM 关键坑：必须走通知通道，不能裸赋值

```cpp
HealthPercent = 0.5f;                              // ❌ 血条不动，没走通知
UE_MVVM_SET_PROPERTY_VALUE(HealthPercent, 0.5f);   // ✅ 血条动
```

蓝图里对 FieldNotify 属性用 Set 节点时也要接它的 notify 输出。另外两点：

- **VM 不是空降有数据**：得有人 Init 喂 ASC（对应 WidgetController 的 SetWidgetControllerParams）。
- **Create Instance 是每 widget 一个 VM**：多 Widget 要共享同一 VM 需用 Provider/Extension 模式（共享问题正是 Controller 的 HUD 缓存占优的地方）。

### 33.8 VM 能否完全替代 Controller

| Controller 职责              | VM 替代？                              |
| -------------------------- | ----------------------------------- |
| 广播初始值 / 广播变化给 UI           | ✅ 替代（FieldNotify 自动通知）              |
| 从 ASC 取数、订阅变化              | ⚠️ 搬家到 VM，代码量没少                     |
| 创建 / 注入参数（HUD 缓存）          | ⚠️ 换成 widget 持有 VM + 自己 Init，还是得有人喂 |
| 业务操作（如 `UpgradeAttribute`） | ⚠️ 变成 VM 方法（按钮点击 → VM 方法 → 调 ASC）   |

**结论**：纯 MVVM 可行，Controller 这个"中间人角色"退场，但活全搬进 VM——省的是"手动 Broadcast"那段，代码总量没少。也可混用（Controller 管业务/取数，VM 只管 UI 属性）。选择依据：**多 Widget 共享数据** → Controller（HUD 缓存）占优；**UI 自动刷新、少样板** → MVVM 占优。

## 三十四、SpellMenu 技能解锁：为什么判断放 C++，而不是把 Level 传蓝图

### 34.1 一句话结论

技能解锁 = **ASC 真正 `GiveAbility`（创建能力 spec）+ 状态标签挂到 spec**，不是"改一下显示"。  
判断和授权都在 C++ 做，状态随 `AbilityInfo` 委托广播成"成品"给 UI；蓝图只读状态渲染，从不参与"能不能解锁"的判断。


### 34.2 教程完整链路

```cpp
// 升级入口（AuraCharacter::AddToLevel）
AuraPlayerState->AddToLevel(Level);                  // ① 广播 level → Overlay 显示
AuraASC->UpdateAbilityStatuses(Level);               // ② 解锁判断（关键）
```

```cpp
void UAuraAbilitySystemComponent::UpdateAbilityStatuses(int32 Level)
{
    for (const FAuraAbilityInfo& Info : AbilityInfo->AbilityInformation)   // 遍历 DataAsset
    {
        if (!Info.AbilityTag.IsValid()) continue;
        if (Level < Info.LevelRequirement) continue;   // 等级门槛
        if (GetSpecFromAbilityTag(Info.AbilityTag) == nullptr)  // 前置/已拥有检查
        {
            FGameplayAbilitySpec Spec(Info.Ability, 1);
            Spec.DynamicAbilityTags.AddTag(Abilities_Status_Eligible);  // 状态挂 spec
            GiveAbility(Spec);                    // 真给能力
            ClientUpdateAbilityStatus(...);       // RPC 广播状态变化
        }
    }
}
```

```cpp
// SpellMenuWidgetController 绑 AbilityStatusChanged → 组装 → 广播成品
FAuraAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
Info.StatusTag = StatusTag;
AbilityInfoDelegate.Broadcast(Info);   // 蓝图只收这个，拿到就能渲染
```


### 34.3 为什么不把 Level 直接传蓝图（"两个委托方案"为什么不行）

**先给结论**：蓝图上"比较 level vs LevelUpRequirement"完全写得出来，但"解锁"绕不开 C++：

| 关卡                                            | 为什么必须 C++                                   |
| --------------------------------------------- | ------------------------------------------- |
| `GiveAbility` 不是 BlueprintCallable            | 蓝图上没有"给技能"节点                                |
| `DynamicAbilityTags` / `MarkAbilitySpecDirty` | 纯 C++，且只有 C++ 能保证状态复制到客户端                   |
| 服务器权威                                         | 多人下给能力必须走 Server RPC 校验，蓝图无此通道              |
| 前置技能检查                                        | 要查 ASC 当前已拥有的 spec（`GetSpecFromAbilityTag`） |

既然授权必须写 C++ 包装函数，那"判断"顺手也放 C++，连包装函数都不用写——这就是教程省掉一切蓝图层样板的原因。

**"两个委托先后"问题的本质与解法**：

- 蓝图上两个委托（Level、AbilityInfo）各自独立触发，没有"两个都到了再合并"的原生机制。
- 解法是**存变量 + 幂等刷新**：两个事件各自写入自己的变量，然后都调用同一个 `Refresh` 函数；`Refresh` 永远读两个变量的最新值。缺数据的刷新只是"空转"，最后一次刷新必然数据齐全，结果正确。
- 但蓝图手搓这个要自己处理：Map 按 tag 去重（`OnAbilityInfo` 会重播）、Level 未到时的中间态（加 `bHasLevel` 守卫）——全是 C++ 里免费的东西。

**更根本的三条原因**：

1. **状态是共享单一事实源**：`StatusTag` 存在 spec 的 DynamicAbilityTags，被输入绑定、装备/花点逻辑、Overlay 图标、SpellMenu 多处读。蓝图本地算的是"副本"，装备一次就脱节。
2. **联机一致性**：DynamicAbilityTags 随 ability spec 复制到所有客户端，服务器授权 → 状态复制 → 每端渲染同一真值。蓝图本地算则每端各算一遍，本机可能显示"已解锁"但服务器还没授权。
3. **UI 是视图不是逻辑层**：WidgetController 模式 = "数据下推、事件上抛"，UI 只渲染 Controller 广播的结果。


### 34.4 我的 My_ 版对应实现（已完成）

`My_` 版照教程补完两块：

1. `UMy_AuraAbilitySystemComponent` 新增 `UpdateAbilityStatuses(int32 Level)`（遍历 `AbilityInfo` DataAsset，等级达门槛且未拥有的能力 `GiveAbility` 并挂 `Status.Eligible`，再 `ClientUpdateAbilityStatus` RPC 广播）；配套 `GetSpecFromAbilityTag`（查前置/已拥有）、`GetStatusTagFromAbilitySpec`
2. 升级入口 `AAura_Character::AddToPlayerLevel_Implementation` 在 `AddToLevel` 后调用 `UpdateAbilityStatuses(IMy_CombatInterface::Execute_GetPlayerLevel(this))` 触发解锁

配套改动（一次到位）：

- `FMy_AuraAbilityInfo` 新增 `StatusTag` / `LevelUpRequirement` / `AbilityClass` 字段
- `My_AuraWidgetController::BroadcastAbilityInfo` 广播时补上 `StatusTag`，Overlay/SpellMenu 共用同一广播
- `SpellMenuWidgetController::BindCallbacksToDependencies` 绑 `OnAbilityStatusChanged` → 组装 info → 广播 `OnAbilityInfo`，菜单行自动刷新
- 新增 `My_Abilities.Status.*`（Locked/Eligible/Unlocked/Equipped）与 `My_Abilities.Type.*`（Offensive/Passive/None）标签组，含 Lighting.Electrocute / HitReact
- 蓝图：`My_DA_AbilityInfo` 配 `LevelUpRequirement`，GameMode 挂 `AbilityInfo`，新增 Electrocute GA、SpellMenu/SpellGlobe UI 资产，Fire 相关蓝图移入 `Ability/Fire/` 子目录
- 启动能力（`AddCharacterAbilitiesFromASC`）现直接挂 `Status.Equipped`，Overlay 图标正常显示


### 34.5 升级 → SpellMenu 技能图标：完整数据流（My_ 实现）

一条从"打怪得经验"到"技能树图标解锁"的完整链路，分 6 步，服务器/客户端分工清晰。

**① 触发升级（服务器，AttributeSet）**  
`My_AuraAttributeSet::PostGameplayEffectExecute` 结算 IncomingXP → 算得 `NumLevelUp > 0` → `IMy_PlayerInterface::Execute_AddToPlayerLevel(Props.SourceCharacter, NumLevelUp)`

**② 角色入口（服务器，Character）**  
`AAura_Character::AddToPlayerLevel_Implementation`：

- `AuraPlayerState->AddToLevel(N)` → `Level += N`，`OnLevelChanged` 广播 → Overlay 等级数字刷新（`Level` 是 `ReplicatedUsing = OnRep_Level`，客户端 OnRep 也刷）
- `AuraASC->UpdateAbilityStatuses(IMy_CombatInterface::Execute_GetPlayerLevel(this))` — 传**升级后的总等级**（不是差值）

**③ 解锁判断（服务器，ASC）**  
`UMy_AuraAbilitySystemComponent::UpdateAbilityStatuses(Level)`：

- `UMy_AuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor())` 从 GameMode 拿 `AbilityInfo` DataAsset
- 遍历 `AbilityInformation`：`AbilityTag` 无效 / `AbilityClass` 空 / `Level < LevelUpRequirement` → `continue`
- `GetSpecFromAbilityTag(AbilityTag)` 为 `nullptr`（还没拥有）→ 进入解锁
- `GiveAbility(Spec)` 挂 `Status.Eligible` — **这是"解锁"的本体**，不是改显示
- `ClientUpdateAbilityStatus(AbilityTag, Eligible)` — Client Reliable RPC 跨端

**④ RPC 跨端（客户端）**  
`ClientUpdateAbilityStatus_Implementation` → `OnAbilityStatusChanged.Broadcast(AbilityTag, StatusTag)`

**⑤ WidgetController 组装（客户端）**  
`SpellMenuWidgetController` 在 HUD `GetSpellMenuWidgetController()` 懒加载时 `BindCallbacksToDependencies()` 已绑 lambda：

- `FindAbilityInfoFromTag(AbilityTags)` → 取完整 info 结构
- `info.StatusTag = StatusTag` — 用广播来的状态覆盖
- `OnAbilityInfo.Broadcast(info)` — 广播"成品"，蓝图直接收

**⑥ UI 蓝图渲染（客户端）**  
WBP 技能行绑 `OnAbilityInfo` → 按 `StatusTag` 决定图标显示（锁定 / 可学 / 已装备）

**两条广播路径（为什么蓝图零改动）**：

- 初始：菜单打开 → `BroadcastInitiaValues` → `BroadcastAbilityInfo` → `ForEachAbility` 逐条组装（含 StatusTag）→ 广播 → 初始状态正确
- 动态：升级解锁 → ③④⑤ → 只广播变化的那条技能
- 两条都走 `OnAbilityInfo` 同一个委托，蓝图只需绑一次

**职责划分**：

| 端   | 角色      | 做的事                             |
| --- | ------- | ------------------------------- |
| 服务器 | 判断 + 授权 | 算等级、判门槛、`GiveAbility`、挂状态、发 RPC |
| 客户端 | 接收 + 渲染 | 收 RPC、绑委托、组 info、刷图标            |

### 34.6 一句话总结

**判断在 C++、授权在 C++、状态作为 spec 的一部分广播出去、UI 只负责显示**——逻辑层决定"是什么"，表现层只显示"显示什么"。所有"两个委托先后 / 蓝图 giveAbility / 多端一致"的困惑都源于想把这个职责上移到 UI，教程把它留在 C++ 后一切自然消失。

---

## 三十五、SpellMenu 点击技能球 → 按钮 Enable：ASC/PS 复制时序与缓存策略

> 2026-08-30，SpellMenu 功能第二阶段：点击技能球后，根据"技能状态 + 法术点数"决定 **花点 / 装备** 两个按钮是否可用。

### 35.1 功能流程

点击技能球 → `SpellGlobeSelected(AbilityTag)`（BlueprintCallable）：

1. 取当前法术点数 `GetAuraPS()->GetSpellPoint()`
2. 判断技能状态：
   - `bTagValid = AbilityTag.IsValid()`
   - `bTagNone = AbilityTag.MatchesTag(My_Abilities_None)` — 占位"空"tag
   - `Spec = GetSpecFromAbilityTag(AbilityTag)`，`bSpecValid = Spec != nullptr`
   - 三者任一不成立 → **Locked**（技能没授予 / tag 无效）
   - 否则 → `GetStatusTagFromAbilitySpec(*Spec)` 从 Spec 动态标签读真实状态
3. 缓存 `SelectedAbility = { AbilityTag, StatusTag }`
4. `ShouldEnableButton(状态, 点数)` → 广播 `OnSpellGlobeSelect(bSpend, bEquip)`

### 35.2 按钮规则表

| 状态       | 花点按钮      | 装备按钮 |
| -------- | --------- | ---- |
| Locked   | ✗         | ✗    |
| Eligible | ✓（点数 > 0） | ✗    |
| Equipped | ✓（点数 > 0） | ✓    |
| Unlocked | ✓（点数 > 0） | ✓    |


### 35.3 ★ 核心：ASC/PS 复制时序问题（为什么缓存状态、现读点数）

**问题**：按钮是否可用 = f(技能状态, 法术点数)，需要**同时**知道两个输入。而这两个值来自**两条独立的网络复制通道**：

- **StatusTag** → ASC（`AbilityStatusChanged` 回调）
- **SpellPoint** → PlayerState（`OnSpellPointChanged` 回调）

服务器 → 客户端复制时，**两者到达的时间 / 顺序不确定**（可能 Status 先到、点数后到，或反过来）。

**为什么状态必须缓存、点数可以现读**：

|    | 能否随时现读 | 原因                                             |
| -- | ------ | ---------------------------------------------- |
| 点数 | ✅ 可以   | `GetAuraPS()->GetSpellPoint()` 是复制属性，客户端随时是最新值 |
| 状态 | ❌ 不行   | Locked（未授予）时**根本没有 Spec 可读**；已授予的 Spec 复制也有延迟  |

所以策略：

- **状态**：回调（`AbilityStatusChanged`）送来的就是权威值 → 存到 `SelectedAbility.StatusTag`
- **点数**：直接用 `GetAuraPS()->GetSpellPoint()` 现读，**不缓存**

**双回调重算**（`BindCallbacksToDependencies`）：

```
状态回调触发 → 更新缓存状态 → 用【新状态 + 现读点数】重算 → 广播
点数回调触发 → 广播新点数   → 用【缓存状态 + 新点数】重算 → 广播
```

任一回调触发，手里都有"另一边的最近已知值"→ 无论先后顺序，**最终都正确**（后到的回调会用两边最新值重算覆盖）。

### 35.4 一句话总结

**两个输入不同步到达 → 分别保存"最近一次已知值"，任一变化就用"新值 + 另一边缓存值"重算**。缓存的不是"旧错误值"，而是"当前最完整的信息"。

---

## 三十六、代码规范踩坑：委托 Signature / GameplayTag 空格 / 文件编码

### 36.1 委托类型命名规范（Signature 后缀）

- `DECLARE_DYNAMIC_MULTICAST_DELEGATE_*` 创建的**类型**统一加 `Signature` 后缀：`FMy_OnPlayerStateChangedSignature`
- 作用：区分**类型**（函数签名形状：参数 + 返回）与**实例**（`OnPlayerSpellPointChanged` 成员变量，真正 `Broadcast` 的事件）
- `DECLARE_*` 宏必须写全：类型名 + 参数（如 `TwoParams(FMy_XSignature, bool, a, bool, b)`），缺参数会编译报错
- 纯 C++ 委托（`DECLARE_MULTICAST_DELEGATE`）不暴露蓝图，加不加 Signature 都行，但统一加更整齐

### 36.2 GameplayTag 末尾空格坑

- 原生 tag 名**不能有末尾空格**：`FName("My_Abilities.Lighting.Electrocute ")` 会报  
  `LogGameplayTags: Invalid tag ... Tag ends with space!`
- UE 会自动去掉空格替换，但会一直打错误日志 → 声明时就要检查结尾

### 36.3 文件编码规则（GBK vs UTF-8）

- 项目 C++ 文件编码**不统一**：`My_Character/` 是 UTF-8，多数其他文件是 GBK，少数是纯 ASCII
- **改文件前先检测编码**（用 Python 分别按 GBK / UTF-8 解码，看哪种出正常中文）
- **GBK 文件不能用 Edit / Write 工具**（会强制转 UTF-8 导致中文乱码）→ 必须 Python + `encoding='gbk'` + `newline=''`（保留 CRLF）
- UTF-8 / 纯 ASCII 文件可以直接用 Edit 工具，无乱码风险

### 36.4 Rider 断点不响排查

- 启动用 **bug 图标（Debug）**，不是绿色三角（Run 不挂调试器，断点永远不响）
- 断点圆点**实心红** = 已绑定；**空心灰** = 没绑上（Live Coding 热重载后常失效 → 完整 Rebuild + 重新打断点）
- 断点可能打在**未执行的分支**（如 if/else 里的 else），先放无条件执行的行验证
- 编译配置必须 **DebugGame Editor**（Development 会开优化 + 去调试符号）

---

## 三十七、Spec复制 vs ClientRPC时序：描述不能依赖spec + GameMode只在服务器

> 2026-08-30，SpellMenu 点击 Locked 技能 → 升级变 Eligible 后，host 描述不更新 / 远程客户端崩溃。属于 **GAS / UE 多人开发非常经典的坑**。

### 37.1 现象

| 端                | 现象                                                                                                         |
| ---------------- | ---------------------------------------------------------------------------------------------------------- |
| 服务器              | 一切正常                                                                                                       |
| 远程客户端            | 点击 Locked 技能 → **崩溃**（`GetAbilityInfo` 返回 null 后解引用）                                                       |
| host（服务器+客户端同进程） | 升级后技能 Locked→Eligible，选中技能的描述**仍显示 Locked**（`OnAbilityStatusChanged` 触发了，但 `GetSpecFromAbilityTag` 为 null） |

### 37.2 两个根因

**根因 A：spec（复制属性）与 ClientRPC 到达次序不定**

升级流程：服务器 `GiveAbility(spec带Eligible)` → `ClientUpdateAbilityStatus(Eligible,1)`（Client RPC）

- **spec**：走复制属性（`FGameplayAbilitySpecContainer`），要等**下一个复制周期** → 晚到
- **ClientRPC**：服务器改了**立即发** → 先到

客户端收到 RPC 回调时，**spec 往往还没复制到** → `GetSpecFromAbilityTag` 返回 null。  
旧代码用"spec 在不在"判断"是不是 Locked" → spec 没到就被误判为 Locked → 显示错误描述。  
（host 上同进程也中招：本地 Client RPC 的处理点与 GiveAbility 的 spec"可见"点不同步。）

**根因 B：`GetAbilityInfo` 依赖 GameMode（服务器专属）**

```cpp
GetAbilityInfo() → UGameplayStatics::GetGameMode()   // GameMode 只在服务器创建
```

远程客户端没有 GameMode → 返回 null → 描述函数里 `info->...` **空指针崩溃**。  
（单人 PIE standalone 时 server==client，GameMode 一直在，所以从没暴露——**联机才炸**。）

### 37.3 修复原则（改动点）

1. **判断状态用 StatusTag，不用"spec 是否存在"**：StatusTag 是服务器随 RPC 送来的**权威值**，spec 是"数据库"，慢半拍。
2. **数据源用 WidgetController 自己的 `AbilityDA`**（EditDefaultsOnly，两端都有），不再走 GameMode。
3. **取描述不要求 spec 就位**：spec 在 → 用它（等级准）；spec 没到 → `AbilityDA` 的 `AbilityClass` 的 **CDO** + RPC 带来的 `AbilityLevel` 取描述（`AbilitySpec->Ability` 本来就是该类的 CDO，结果一致）。

```cpp
// 改后 GetDescriptionByAbilityTag(AbilityTag, StatusTag, AbilityLevel, AbilityDA, ...)：
if (StatusTag != Locked)          // 已授予
{
    if (spec 存在) → spec->Level + GetDescription()
    else           → AbilityDA->AbilityClass CDO + AbilityLevel   // ★ host 空窗期走这里
}
else → Locked 描述（AbilityDA 取 LevelUpRequirement）              // 不再用 GameMode
```

### 37.4 这是 GAS/游戏设计里的常见问题吗？—— 是，经典中的经典

- **"RPC 先到、复制属性后到"**：UE 网络里可靠 RPC 与属性复制是**两条通道**，次序无保证。任何"服务器改状态 → RPC 通知客户端 → 客户端立刻读复制属性"的模式都可能踩。**通用规则：变化通知（RPC 参数）是那一刻的最新真值，持久状态（复制属性）要等同步——回调里用通知带的参数，别读还没同步的属性。**
- **"GameMode 只在服务器"**：`GetGameMode()` / `GetGameInstance()` 是**服务器/standalone 才有**的经典陷阱，凡是"客户端也要读配置数据"的功能都应把数据放在**两端都有的对象**（WidgetController/PlayerState 的 DataAsset 引用、或复制）。
- GAS 专属：**Ability 的授予（spec）是复制，不是预测**；预测只针对激活/执行。客户端不能假设"刚 GiveAbility 的 spec 立刻可读"。

### 37.5 一句话总结

**别拿"不稳定的 spec 到没到"去猜"稳定的状态"**——状态判断用 RPC 自带的权威参数，数据用两端都有的 AbilityDA，取描述不依赖 spec（CDO 兜底），问题自然消失。

## 三十八、C++ 中文字面量的多引号拼接坑（RichText 描述乱码终极定位）

> 2026-09-14。折腾最久的一个 bug，最终在**二进制层面**定位并验证。结论与「文件编码/BOM」无关。

### 38.1 现象

SpellMenu 里火球（焰矢）的技能描述，**第一行中文正常，从第二行起全是乱码**：

```
焰矢                     ← 正常
褰撳墠绛夌骇               ← 应该是「当前等级」
娑堣€楄摑閲               ← 应该是「消耗蓝量」
鍐峰嵈鏃堕棿               ← 应该是「冷却时间」
```

「正常一行 + 后面乱码」这个特征，是整条排查路的钥匙——它说明**不是编码整体错**，  
而是某个边界之后的内容才错。

### 38.2 乱码指纹（先学会认它）

乱码 = **正确的 UTF-8 字节被按 GBK 解码**：

```python
"当前等级".encode('utf-8').decode('gbk')   # -> '褰撳墠绛夌骇'
"焰矢".encode('utf-8').decode('gbk')       # -> '鐒扮煝'
"发射".encode('utf-8').decode('gbk')       # -> '鍙戝皠'
"冷却时间".encode('utf-8').decode('gbk')   # -> '鍐峰嵈鏃堕棿'
```

反过来，如果看到的是 `???` 或 `�`（U+FFFD），那是**另一个**原因（按 ASCII/UTF-8 读 GBK 字节，  
编译期就被替换成替换字符）。**两种乱码外观不同，根因也不同，别混为一谈。**


### 38.3 根因：相邻字符串字面量的多引号拼接

C++ 允许把相邻的字符串字面量自动拼接，很多人为了"排版整齐"这么写：

```cpp
// ❌ 出错写法：只有第一段是对的，第二段起全乱码
return FString::Printf(TEXT(
    "<Title>焰矢</>\n\n"
    "<Small>当前等级 </><Level>1</>\n\n"
    "<Small>消耗蓝量 </><ManaCost>%.1f</>\n\n"
    "<Small>冷却时间 </><CoolDown>%.1f</>\n\n"
    "<Default>发射 </><Level>1</><Default> 枚焰矢，撞击目标时爆炸，造成 </>"
    "<Damage>%d</>"
    "<Default> 点火焰伤害，并有几率使目标灼烧。</>\n\n"
    "<Small>升级后可同时发射更多焰矢。</>"),
    ManaCost, Cooldown, Damage);
```

```cpp
// ✅ 正确写法：一对引号，一行到底（内容完全一样）
return FString::Printf(TEXT("<Title>焰矢</>\n\n<Small>当前等级 </><Level>1</>\n\n<Small>消耗蓝量 </><ManaCost>%.1f</>\n\n<Small>冷却时间 </><CoolDown>%.1f</>\n\n<Default>发射 </><Level>1</><Default> 枚焰矢，撞击目标时爆炸，造成 </><Damage>%d</><Default> 点火焰伤害，并有几率使目标灼烧。</>\n\n<Small>升级后可同时发射更多焰矢。</>"), ManaCost, Cooldown, Damage);
```

**注意**：按 C++ 标准，相邻字面量拼接是编译器的正常行为，理论上**不该**影响编码。  
实测在这个工具链上（MSVC 14.34 + UE `/source-charset:utf-8`）就是会坏，且可稳定复现。  
**机制暂无定论，但现象与规避方法都已用二进制证据钉死。**

### 38.4 决定性证据（对照实验）

同一文件、同样内容、同样编译参数，**唯一变量是引号对数**：

| 写法     | 引号对数 | DLL 里 `当前等级` | DLL 里 `褰撳墠绛夌骇` |
| ------ | ---- | ------------ | -------------- |
| 多行多对拼接 | 8 对  | 0            | **3** ❌        |
| 单行一对   | 1 对  | **3**        | 0 ✅            |

顺带验证过的兜底方案：把中文全写成 `\uXXXX` 转义（源码纯 ASCII）也能正常编译，  
但可读性差，不如"一对引号"。


### 38.5 排查过程中被排除的嫌疑（都是清白的）

| 嫌疑                          | 检查结果                                                |
| --------------------------- | --------------------------------------------------- |
| 文件编码                        | UTF-8 + BOM，正确                                      |
| 编译器字符集开关                    | `/source-charset:utf-8 /execution-charset:utf-8`，正确 |
| Rider 全局/项目编码               | 都是 UTF-8                                            |
| `.idea/encodings.xml` 单文件覆盖 | 无                                                   |
| `.gitattributes`            | 不存在                                                 |
| UE `BuildConfiguration.xml` | 空                                                   |
| 时间戳 / 陈旧产物                  | `.obj`、DLL 都比源码新；删掉强制重编后乱码依旧                        |

**教训**：一开始把力气全花在"编码设置"上，方向就错了。**"第一行正常"这个线索早就指向了字面量边界。**

### 38.6 二进制验证法（比肉眼看 UI 靠谱）

改完**编译后**直接查产物，不要靠眼睛看界面：

```python
data = open(r'Binaries/Win64/UnrealEditor-Aura-Win64-DebugGame.dll', 'rb').read()
print('正确:', data.count('当前等级'.encode('utf-16-le')))     # 期望 > 0
print('乱码:', data.count('褰撳墠绛夌骇'.encode('utf-16-le')))   # 期望 == 0
```

FString/TEXT 在 Windows 上是 **UTF-16LE**，所以要按 `utf-16-le` 编码后搜字节。

### 38.7 规矩（已写入 CLAUDE.md）

1. 一个 `TEXT("...")` 里放**全部**内容，`\n\n` 也写在引号内
2. 绝不为了"看着整齐"把字符串拆成多行多对引号
3. 文件仍是 UTF-8 with BOM + CRLF

### 38.8 顺带：两件容易和它混淆的事

**① 缺字形（豆腐块 `□`）≠ 编码错。**  
同一个字符串里 `焰矢` 显示正常、别的字变 `□`，那是 **RichText 样式用的字体没有该字形**。  
本例中 `My_DT_RichTextStyle` 里：

| 样式                                                                | 字体                      | 用途   |
| ----------------------------------------------------------------- | ----------------------- | ---- |
| `Title` / `Default` / `Small`                                     | 中文字体（站酷仓耳渔阳体）           | 装中文  |
| `Damage` / `ManaCost` / `Level` / `CoolDown` / `Percent` / `Time` | `Amarante-Regular`（仅拉丁） | 只装数字 |

**数字样式不装中文是故意的**——所以如果中文被误放进 `<Damage>` 这类标签里，就会变豆腐块。

**② 编辑器工具提示的中文乱码**是 UE 自带的本地化资源问题（引擎 zh-Hans 翻译被按 GBK 解码），  
与项目源码无关，不影响编译产物与运行。要消除可在  
`编辑器偏好设置 → 通用 → 区域和语言 → 编辑器语言` 改回 English。

### 38.9 更彻底的方案（以后可选）

这次是**绕开**了编译器，但中文终究还在 C++ 源码里。正统做法是把描述文本搬进  
**DataAsset / DataTable**（如 `My_AbilityInfo`）：

- 中文只存在于 `.uasset`，**完全不经过 C++ 编译器**，这类坑从根上消失
- 改文案不用重编译，编辑器里直接改
- 天然支持本地化（`FText` + 多语言表）

### 38.10 一句话总结

**中文 RichText 字符串必须写成一对外引号、一行到底；"第一行正常、后面乱码"就是多引号拼接的指纹，  
用 DLL 里的 UTF-16LE 字节比对即可一秒定案。**

## 三十九、RPC 判断框架 + 复制机制 + 装备功能完整拆解

> 2026-09-16。起因：学 Equip 功能时被教程一堆函数绕晕，且不知道"什么时候该用 RPC"。  
> 本章给出**可自己推导的判断框架**，而不是背模式。

### 39.1 最底层心智模型：权威副本 vs 本地副本

```
┌──────────────────────────────┐
│  服务器（Server）             │  ← 唯一可以改数据的地方（Authority）
│  【权威副本】                 │
└───────────┬──────────────────┘
            │ 复制（单向：服务器 → 客户端）
            ▼
┌──────────────────────────────┐
│  客户端（Client）             │  ← 数据只是【只读副本】
│  【本地副本】                 │
└──────────────────────────────┘
```

**唯一规则**：

> 客户端改自己的副本 = **白改**。下一次复制到达时会被服务器覆盖。  
> 所以**任何要"留下来"的改动，都必须让服务器去做**。

**银行类比**：手机 App 显示余额 = 只读副本；要改余额必须发**请求**给银行（Server RPC），  
银行改完再推送结果（复制 / 通知 RPC）。

**⚠️ 准确表述**：不是"客户端改不了"，而是"**客户端改了不算数**"。  
技术上你可以在客户端本地改 `DynamicAbilityTags`（能编译、能跑、当时看起来生效），但：  
不上传服务器、下次复制被覆盖、别的玩家看不到。


### 39.2 判断框架：四个问题，按顺序问

#### Q1：这个数据有"权威副本"吗？谁是 Authority？

| 数据在哪                                    | Authority           |
| --------------------------------------- | ------------------- |
| `AttributeSet`（血、蓝）                     | 服务器                 |
| `ASC` 的 `AbilitySpec`（技能列表、DynamicTags） | 服务器                 |
| `PlayerState` / `GameState` 上的东西        | 服务器                 |
| 纯本地 UI 状态（菜单开没开）                        | **客户端自己** → 不需要 RPC |
| 音效音量、画质设置                               | **客户端自己** → 不需要 RPC |

> 本项目事实：`My_AuraPlayerState.cpp:13-14` —— ASC 建在 **PlayerState** 上，且 `SetIsReplicated(true)`。

#### Q2：我是"改"还是"看"？

```
只读（显示、计算、判断）→ 直接读本地副本，不需要 RPC
要改                    → 必须走 Server RPC
```

**客户端可以放心"读"本地副本**（例：`EquipButtonPressed` 里读 `GetSlotFromAbilityTag`）。  
**只有"写"需要 RPC。**

#### Q3：改完之后，谁需要【立刻】知道？

| 谁需要知道             | 用什么                          |
| ----------------- | ---------------------------- |
| **没人急**（下次复制自然同步） | **什么都不用** ← 最常见              |
| **只有自己**          | `Client` RPC                 |
| **所有人（含服务器）**     | `NetMulticast` RPC           |
| **需要"旧值/变化过程"**   | 在通知里把旧值也带上（如 `PreviousSlot`） |

#### Q4：后进玩家 / 掉线重连也要正确吗？

```
要 → 数据必须走【复制】，不能只靠 RPC
```

**RPC 是"一次性事件"，复制是"持续状态"。**

经典坑：玩家 A 装备完（RPC 只发给 A）→ 玩家 B 中途加入 → B 收不到那个 RPC，  
**只能靠属性复制同步到正确状态**。

### 39.3 Server RPC 的两种用途（很多人只知道第一种）

| 用途          | 含义                   | 例子                                            |
| ----------- | -------------------- | --------------------------------------------- |
| **① 请求改数据** | "帮我改"                | `ServerEquipAbility`、`ServerUpgradeAttribute` |
| **② 上报信息**  | "我这边发生了这个，你（服务器）不知道" | 开火请求、`ServerSetReplicatedTargetData`          |

**服务器"看不到"客户端独有的东西**：

```
客户端独有：鼠标点击、按键输入、相机朝向、屏幕中心射线命中点、UI 点了哪个球
服务器知道：Pawn 位置/旋转（复制来的）、血量、已释放的技能
```

### 39.4 最实用的判断口诀

> ## 问：**服务器能自己算出来吗？**
>
> ```
> 能  → 不需要 RPC
> 不能 → 需要上报（Server RPC）
> ```

| 情况                    | 服务器能自己算吗    | 需要 RPC 吗            |
| --------------------- | ----------- | ------------------- |
| 陷阱踩到扣血                | ✅ 能         | ❌ 不要                |
| 敌人 AI 攻击玩家            | ✅ 能         | ❌ 不要                |
| 持续伤害（DOT）             | ✅ 能         | ❌ 不要                |
| **Hitscan 打中谁 / 打在哪** | ❌ 不能        | ✅ 要上报               |
| **点击了哪个技能球**          | ❌ 不能        | ✅ 要上报               |
| **按了什么键放技能**          | ❌ 不能        | ✅ 要上报（**GAS 框架代劳**） |
| **敌人掉血结算**            | ✅ 能（服务器端发生） | ❌ **完全不需要**         |
|                       |             |                     |

### 39.5 ⚠️ 不是所有联机功能都要 RPC

| 功能                 | 需要 Server RPC？ | 为什么                         |
| ------------------ | -------------- | --------------------------- |
| 陷阱 / DOT / AI 攻击掉血 | ❌              | 服务器自己算 + 复制属性               |
| 敌人血条更新             | ❌              | `OnRep_Health` 自动触发         |
| 经验值增加              | ❌              | 复制属性                        |
| 打开菜单               | ❌              | 纯本地 UI                      |
| 改技能槽               | ✅              | 信息在客户端（点了哪个球）               |
| 加属性点               | ✅              | 要改复制数据（但**不需要 Client RPC**） |

### 39.6 通知机制的四种组合（Server RPC 的搭档）

| 模式                         | 形式                 | 适用                       |
| -------------------------- | ------------------ | ------------------------ |
| **1. 只有 Server RPC**       | 改复制属性，无人急          | `ServerUpgradeAttribute` |
| **2. Server + Client RPC** | 只自己要知道 + 要旧值 + 要立刻 | **装备技能**、切武器、拖背包         |
| **3. Server + Multicast**  | 所有人要看              | 开门、开箱、范围特效、被动特效          |
| **4. 纯复制（无 RPC 通知）**       | 血条、蓝条、经验           | —                        |

> 本项目里 `MulticastActivatePassiveEffect` 就是模式 3（`NetMulticast, Unreliable`），  
> 因为**被动的粒子特效别人也该看到**。

### 39.7 自检清单："会不会被冲掉？"

写代码时问自己：

> **「如果我在这行后面直接改，服务器会不会把它冲掉？」**  
> `会冲掉` → 必须 Server RPC；`不会` → 本地改就行

| 要改的东西                            | 会被冲掉吗  | 怎么办                        |
| -------------------------------- | ------ | -------------------------- |
| `Health` / `Mana`（Replicated 属性） | ✅ 会    | Server RPC                 |
| `AbilitySpec.DynamicAbilityTags` | ✅ 会    | Server RPC + **MarkDirty** |
| `PlayerState` 上的复制变量             | ✅ 会    | Server RPC                 |
| 本地 UI 变量 / WidgetController 缓存   | ❌ 不会   | 直接改                        |
| GA 内部状态（技能执行中）                   | ❌ 通常不会 | 直接改（GAS 预测管）               |

### 39.8 为什么不能让客户端直接扣血（服务器权威的意义）

```
❌ 客户端算命中 → 客户端调扣血   → 改内存就能秒杀全场（作弊）
✅ 客户端上报 → 服务器【验证】→ 服务器结算
     服务器可检查：距离合理吗？在视野里吗？冷却好了吗？蓝够吗？目标能被伤害吗？
```

**CommitAbility 就是验证入口**：不够蓝 / 冷却没好 → 服务器取消执行，客户端预测被回滚。


### 39.9 一次开火的完整链路（标出每个 RPC 谁发的）

```
【客户端】                        【服务器】
    │ ① 左键按下 AbilityInputTagHeld   │
    │ ② TryActivateAbility ──────────▶ │ ★ RPC-1 激活请求（GAS 自动发）
    │    (本地也跑一遍 = 预测)          │ ③ CommitAbility 检查冷却/蓝量
    │ ④ 算屏幕中心射线 → 命中敌人       │
    │ ⑤ ServerSetReplicatedTargetData ▶│ ★ RPC-2 上报命中（GAS 提供接口）
    │                                  │ ⑥ 验证命中合法性
    │                                  │ ⑦ 施放 GE_Damage → Health -= 50
    │                                  │    ★ 这步【不需要 RPC】，直接改
    │◀──────── 属性复制 ───────────────┤ ⑧ Health 复制给所有客户端
    │ ⑨ OnRep_Health → 血条更新         │
```

**结论**：扣血不需要 RPC（服务器自己算的）；需要 RPC 的是"**我要开火**"和"**打中了谁**"。

> 本项目火球是**投射物**（服务器 SpawnActor + 复制），所以连"上报命中"都不需要 ——  
> 投射物在两台机器上各自飞，服务器上碰撞到敌人就地结算。  
> 项目里唯一的 TargetData RPC 是给"鼠标点击选目标"用的（`My_TargetDateFromMouse`），  
> 因为"鼠标点在哪"只有客户端知道。


### 39.10 FastArray 复制 vs 普通复制属性（关键区别）

#### 真实源码事实（**曾一度搞错，特此更正**）

```cpp
// GameplayAbilitySpec.h:223-225
/** Optional ability tags that are replicated. */
UPROPERTY()                                    // ← 没有 NotReplicated！
FGameplayTagContainer DynamicAbilityTags;
```

**`DynamicAbilityTags` 是【复制】的。** 但 `FGameplayAbilitySpec` 继承自：

```cpp
// GameplayAbilitySpec.h:162
struct GAMEPLAYABILITIES_API FGameplayAbilitySpec : public FFastArraySerializerItem
```

#### FastArray 靠"脏标记"做增量复制

```cpp
struct FGameplayAbilitySpecContainer : public FFastArraySerializer
{
    UPROPERTY()
    TArray<FGameplayAbilitySpec> Items;      // 整个数组，FastArrayDeltaSerialize 复制
};
```

```
FastArray 增量复制：只发送【被标记为脏】的 Item，没标的跳过（省带宽）
你改了字段的【值】→ 脏标记【不会自动置位】
   因为引擎不比对内容，只认那个标记
```

#### 引擎实现

```cpp
void UAbilitySystemComponent::MarkAbilitySpecDirty(FGameplayAbilitySpec& Spec, bool WasAddOrRemove)
{
    if (IsOwnerActorAuthoritative())
    {
        // ServerOnly 的技能改动不需要同步（除非是添加/移除）
        if (!(Spec.Ability && Spec.Ability->NetExecutionPolicy == EGameplayAbilityNetExecutionPolicy::ServerOnly && !WasAddOrRemove))
        {
            bIsNetDirty = true;                        // ① 整个 ASC 需要网络更新
            ActivatableAbilities.MarkItemDirty(Spec);  // ② ★ 标记这个 Item 脏
        }
        AbilitySpecDirtiedCallbacks.Broadcast(Spec);
    }
}
```

**引擎文档注释直接写明**（`AbilitySystemComponent.h` 多处）：

```cpp
/** Returns an ability spec from a handle. If modifying call MarkAbilitySpecDirty */
FGameplayAbilitySpec* FindAbilitySpecFromHandle(FGameplayAbilitySpecHandle Handle);
```

#### 两者对比

|             | 改 `DynamicAbilityTags`           | 改 `Health`         |
| ----------- | -------------------------------- | ------------------ |
| 数据在哪        | `AbilitySpec`（ASC / PlayerState） | `AttributeSet`     |
| 是复制数据吗      | ✅ 是                              | ✅ 是                |
| 服务器改要 RPC 吗 | ❌ 不要（Authority 直接写）              | ❌ 不要               |
| **要手动标脏吗**  | ✅ **要**（`MarkAbilitySpecDirty`）  | ❌ **不要**（自动比对）     |
| 客户端要通知吗     | ✅ 要（"只有自己关心"的事件）                 | ❌ 不要（绑 `OnRep` 就够） |

**一句话**：

```
普通复制属性    → 引擎【自动】比对前后值，变了就发      → 不用管
FastArray Item  → 引擎【不比对】，要你【手动标脏】才发  → 必须管
```

#### 验证方法（以后自己查）

```
1. 找结构体定义（如 GameplayAbilitySpec.h）
2. 看字段 UPROPERTY 有没有 NotReplicated
3. 看结构体是否继承 FFastArraySerializerItem
   → 是 → 改完要 MarkItemDirty

路径：D:\UE Engine\UE_5.2\Engine\Plugins\Runtime\GameplayAbilities\Source\
        GameplayAbilities\Public\GameplayAbilitySpec.h
```


### 39.11 装备（Equip）功能完整拆解

#### 为什么要两个 RPC

| 通道                               | 职责                           |
| -------------------------------- | ---------------------------- |
| `ServerEquipAbility`（Server RPC） | **请求改数据** —— 客户端没有 Authority |
| `MarkAbilitySpecDirty`           | **保证数据最终一致** —— 后进玩家也正确      |
| `ClientEquipAbility`（Client RPC） | **让 UI 立刻知道 + 携带旧槽位信息**      |

**为什么必须有 Client RPC**（三件事属性复制给不了）：

1. **`PreviousSlot` 拿不到** ← 最硬的理由。复制只给"最终状态"，不给"变化过程"。  
   UI 要清掉旧槽的球，必须知道旧槽是哪个；否则得自己缓存旧状态 + 算 diff。
2. **时序**：RPC 当帧/下一帧到；属性复制要等 `NetUpdateFrequency` 周期（几十~上百 ms），UI 会"顿"一下。
3. **广播精确度**：RPC 只广播 2 条（旧槽清空 + 新槽装备）；靠复制只能全量重播。

**⚠️ 但 `ServerEquipAbility` 是绝对省不掉的**（客户端没 Authority，本地改会被覆盖）。  
**能省的只有 `ClientEquipAbility`**，且仅在"纯单机 / 你是 Listen Server Host"时。

> 工业替代方案（Lyra）：不写 Client RPC，改为在 `OnRep_ActivateAbilities` 里 diff 新旧数组。  
> 更健壮（丢包/重连/后进全对），但要写 diff 逻辑，对学习项目太重。

#### 函数按层分组

**第 1 组：ASC 查询辅助（纯读取）**

| 函数                             | 作用                | 关键点                                     |
| ------------------------------ | ----------------- | --------------------------------------- |
| `GetInputTagFromSpec(Spec)`    | 读 Spec 的 InputTag | 遍历 `DynamicAbilityTags` 找 `InputTag` 前缀 |
| `GetSlotFromAbilityTag(Tag)`   | 按技能查槽位            | **= `GetInputTagFromSpec`**             |
| `GetStatusFromSpec(Spec)`      | 读状态 Tag           | 找 `Abilities.Status` 前缀                 |
| `GetStatusFromAbilityTag(Tag)` | 按技能查状态            | = `GetStatusFromSpec`                   |
| `SlotIsEmpty(Slot)`            | 这个槽有人占吗           | 遍历所有 Spec                               |
| `AbilityHasSlot(Spec, Slot)`   | 这个技能占着**这个**槽吗    | `HasTagExact(Slot)`                     |
| `AbilityHasAnySlot(Spec)`      | 这个技能**装备了**吗      | `HasTag("InputTag")`                    |
| `GetSpecWithSlot(Slot)`        | 谁占着这个槽            | 返回 Spec 指针                              |
| `IsPassiveAbility(Spec)`       | 是被动技能吗            | 查 `AbilityInfo.AbilityType`             |

**第 2 组：ASC 修改辅助**

| 函数                                | 作用              | 实现要点                              |
| --------------------------------- | --------------- | --------------------------------- |
| `ClearSlot(Spec)`                 | 清掉**这个技能**的槽    | 读 InputTag → `RemoveTag`          |
| `AssignSlotToAbility(Spec, Slot)` | 换键核心            | **`ClearSlot` 然后 `AddTag(Slot)`** |
| `ClearAbilitiesOfSlot(Slot)`      | 清掉**这个槽**上的所有技能 | 遍历 → 调 `ClearSlot`（教程中未调用，预留）     |

**第 3 组：ASC 装备主流程（RPC）**

| 函数                                                | 位置                | 作用                        |
| ------------------------------------------------- | ----------------- | ------------------------- |
| `ServerEquipAbility(AbilityTag, Slot)`            | `AuraASC.cpp:336` | 服务器权威：冲突处理 + 改 Tag + 标脏   |
| `ClientEquipAbility(Tag, Status, Slot, PrevSlot)` | `AuraASC.cpp:389` | 回客户端：广播 `AbilityEquipped` |

**第 4 组：SpellMenu UI**

| 函数                                           | 位置             | 触发      | 作用                            |
| -------------------------------------------- | -------------- | ------- | ----------------------------- |
| `EquipButtonPressed()`                       | `:117`         | 点「装备」   | 进选槽模式 + 记录当前槽到 `SelectedSlot` |
| `SpellRowGlobePressed(SlotTag, AbilityType)` | `:131`         | 点装备行槽位  | 类型校验 → `ServerEquipAbility`   |
| `OnAbilityEquipped(...)`                     | `:142`         | 收到装备完成  | **广播 AbilityInfo 给 UI**       |
| `GlobeDeselect()` / `SpellGlobeSelected()`   | `:102` / `:57` | 取消 / 点球 | 退出选槽模式                        |

#### Slot 和 InputTag 是同一个东西

```cpp
// 教程：名字叫 Slot，实际就是拿 InputTag
FGameplayTag GetSlotFromAbilityTag(const FGameplayTag& AbilityTag)
{
    if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))
        return GetInputTagFromSpec(*Spec);   // ★ 直接转调
    return FGameplayTag();
}
```

**只是两个语境的命名约定**：

| 领域    | 用词         | 场景                                 |
| ----- | ---------- | ---------------------------------- |
| 输入绑定  | `InputTag` | "按哪个键" → `AbilityInputTagHeld`     |
| UI 槽位 | `Slot`     | "显示在哪个格子 / 能不能塞进去" → `SlotIsEmpty` |

**为什么分开命名**：读 `AbilityHasSlot` / `AbilityHasAnySlot` 比  
`AbilityHasInputTag` / `AbilityHasAnyInputTag` 更能表达"装备了没"这个语义。

#### 装备完整时序

```
① 点「装备」按钮
   EquipButtonPressed()
     ├─ AbilityType = AbilityInfo[火球].AbilityType
     ├─ WaitForEquipDelegate.Broadcast(AbilityType)   → UI 高亮那一排
     ├─ bWaitingForEquipSelection = true
     └─ 若已装备 → SelectedSlot = GetSlotFromAbilityTag(火球)

② 点装备行的「按键3」格
   SpellRowGlobePressed(SlotTag=InputTag.3, AbilityType=Offensive)
     ├─ if (!bWaitingForEquipSelection) return;        ← 不在选槽模式就忽略
     ├─ if (技能类型 != 槽的类型) return;               ← 主动不能装被动槽
     └─ ServerEquipAbility(火球, InputTag.3)           ← Server RPC

③ 服务器 ServerEquipAbility_Implementation(火球, InputTag.3)
     ├─ PrevSlot = InputTag.1                          ← 记下旧槽
     ├─ 校验 Status 是 Equipped / Unlocked
     ├─ SlotIsEmpty(InputTag.3)?
     │     └─ 若被占：同一技能？→ 直接返回；否则 ClearSlot(占位者)
     ├─ if (!AbilityHasAnySlot(火球)) → Unlocked 改成 Equipped
     ├─ AssignSlotToAbility(火球, InputTag.3)           ← ★ 真正换键
     │     └─ ClearSlot(火球) → AddTag(InputTag.3)
     ├─ MarkAbilitySpecDirty(火球)                      ← 触发属性复制
     └─ ClientEquipAbility(火球, Equipped, InputTag.3, InputTag.1)

④ 客户端 ClientEquipAbility_Implementation
     └─ AbilityEquipped.Broadcast(火球, Equipped, InputTag.3, InputTag.1)

⑤ SpellMenu 的 OnAbilityEquipped 收到          ← ★★ 广播给 UI 在这里
     ├─ Broadcast(旧槽 = 空: AbilityTag=None, InputTag=InputTag.1)
     │      → UI 把「按键1」的球拿走
     ├─ Broadcast(新槽: AbilityTag=火球, InputTag=InputTag.3, Status=Equipped)
     │      → UI 在「按键3」放上火球的球
     ├─ StopWaitingForEquipDelegate.Broadcast(Offensive)  → 播放取消选择动画
     ├─ SpellGlobeReassignedDelegate.Broadcast(火球)      → 通知球重排
     └─ GlobeDeselect()                                   → 清空选中
```

#### "为什么改了 InputTag，球的显示位置就变了"

> **不是 UI 主动挪球，而是：服务器改了数据 → 通知客户端 → 客户端广播新的 AbilityInfo → UI 用新数据重画。**

**两个可能的触发路径**：

| 路径                | 谁触发                                                         | 特点        |
| ----------------- | ----------------------------------------------------------- | --------- |
| **A. 精确广播**（教程采用） | `OnAbilityEquipped` 手动广播 2 条                                | 立刻、带旧槽信息  |
| **B. 全量重播**       | 属性复制 → `OnRep_ActivateAbilities` → `BroadcastAbilityInfo()` | 有延迟、拿不到旧槽 |

教程选 A：**`ClientEquipAbility` 的四个参数里直接带着 `Slot` 和 `PreviousSlot`**，  
所以客户端立刻就能广播，不用等属性复制。

### 39.12 一句话总结

**判断要不要 RPC，只问一句："服务器能自己算出来吗？"**  
能算 → 直接改复制属性（不用 RPC）；不能算 → Server RPC 上报/请求。  
改完要不要额外通知，看"谁需要立刻知道"：没人/自己/所有人 ⇒ 无 / Client / Multicast。  
**而改 FastArray 里的东西（如 `DynamicAbilityTags`），无论走哪条路，都必须 `MarkAbilitySpecDirty`。**

## 四十、装备功能 My_ 版实现 + 缓存策略 + 代码复查

> 2026-09-16。第三十九章讲的是"教程为什么这么设计"，本章记**自己动手实现时踩到的具体问题**。


### 40.1 我的实现与教程的对应关系

| 教程                                                      | 我的实现                                | 位置                                      |
| ------------------------------------------------------- | ----------------------------------- | --------------------------------------- |
| `EquipButtonPressed`                                    | `EquippedButtonPressed`             | `My_SpellMenuWidgetController.cpp:187`  |
| `SpellRowGlobePressed`                                  | `EquipSpellRowGlobePressed`         | `:201`                                  |
| `OnAbilityEquipped`                                     | `OnAbilityEquipped`                 | `:210`                                  |
| `ServerEquipAbility`                                    | `ServerEquipAbility_Implementation` | `My_AuraAbilitySystemComponent.cpp:291` |
| `ClientEquipAbility`                                    | `ClientEquipAbility_Implementation` | `:315`                                  |
| `ClearSlot` / `ClearAbilitiesOfSlot` / `AbilityHasSlot` | 同名                                  | `:320` / `:327` / `:339`                |

**术语对照**：我用 `AbilityDA->FindAbilityInfoFromTag(Tag)`，教程用 `AbilityInfo->FindAbilityInfoForTag(Tag)`  
（只是 DataAsset 成员名不同）。


### 40.2 缓存 vs 现读：判断标准

#### 结论

```
缓存什么？ → 【稳定标识】：AbilityTag、InputTag（选中的是谁、绑在哪个键）
现读什么？ → 【易变状态】：StatusTag（Locked/Eligible/Unlocked/Equipped）
```

#### 怎么判断"会不会变"

```cpp
SelectedAbility.Ability                                   // 缓存（选中后不会变）
SelectedAbility.Status                                    // 缓存 + 关键处现读（会变）
GetAuraASC()->GetStatusTagFromAbilityTag(SelectedAbility.AbilityTag)   // 现读
GetAuraASC()->GetInputTagFromAbilityTag(SelectedAbility.AbilityTag)    // 现读
```

#### ⚠️ 一个容易讲错的点

`SelectedAbility.Status` **不是"随时可能过期"的危险缓存** —— 它有维护机制：

```cpp
// SpellMenuWidgetController.cpp:20-22
if (SelectedAbility.Ability.MatchesTagExact(AbilityTag))
{
    SelectedAbility.Status = StatusTag;      // 状态一变就同步
}
```

**正常流程下（点球→花点→点装备），缓存是跟得上的。**

**所以现读的真正理由是**：

1. **不依赖任何约定** —— 不用追"缓存在哪被改、有没有漏改"
2. **收益大于成本** —— 缓存易变值只省一次 O(n) 遍历（技能就十几个），但增加维护心智负担
3. **一致性** —— "它装备了吗"和"它占哪个槽"这两句应该从**同一份来源**读

> **准确表述**：不是"缓存会坏"，而是"易变数据现读更省心、更自洽"。


### 40.3 发现：`SelectedSlot` 是死变量

#### 证据

```
SpellMenuWidgetController.h:70      声明
SpellMenuWidgetController.cpp:127   唯一的赋值
                                     → 全项目再无任何读取
```

**教程和我自己的实现都是"只赋值、从不读"。** 全项目 grep（`Source` + `Content`）确认无第二处引用。

#### 为什么教程会写它

排查了 `ServerEquipAbility` 每条分支，**确认它完全不依赖 `SelectedSlot`**：

```cpp
const FGameplayTag& PrevSlot = GetInputTagFromSpec(*AbilitySpec);   // 服务器自己查旧槽
```

**服务器自己就能查出旧槽，不需要 UI 告诉它。**

而"点同一槽取消装备"这个功能，**服务器端逻辑已经覆盖**（`SlotIsEmpty` + 同技能判断），  
也不需要 UI 传 `SelectedSlot`。

> **推测**：教程作者早期版本想做 UI 层的同槽处理，后来服务器逻辑覆盖了，变量忘删。

#### 什么情况下它才有用

| 用途                | 说明                                                                                       |
| ----------------- | ---------------------------------------------------------------------------------------- |
| **点当前槽 = 真正卸下技能** | 需要新增 `ServerUnequipAbility`，并在 `EquipSpellRowGlobePressed` 里判断 `SlotTag == SelectedSlot` |
| **UI 高亮"当前装备的槽"** | 其实也不需要 —— `OnAbilityInfo` 广播的 `InputTag` 里已经有这个信息                                        |

**决定**：先保留（加注释说明是预留），不删。


### 40.4 代码复查发现的 5 个问题

#### 🔴 问题 1：少了「同槽同技能 → 提前返回」

教程有这段（`AuraAbilitySystemComponent.cpp:355-360`），我的实现没有：

```cpp
if (SpecWithSlot)
{
    if (AbilityTag.MatchesTagExact(GetAbilityTagFromSpec(*SpecWithSlot)))
    {
        ClientEquipAbility(AbilityTag, Equipped, Slot, PrevSlot);
        return;                        // 占着这个槽的就是同一个技能 → 什么都不做
    }
    ...
}
```

**后果**：火球已在槽1，再点一次槽1 → 会 `ClearSlot` + 重新 `AddTag`，  
**白折腾一遍并重播动画**。

#### 🟠 问题 2：清槽顺序导致"自己清自己"

```cpp
ClearAbilitiesOfSlot(Slot);   // ← 槽里如果是火球自己，这里已经把它清了
ClearSlot(AbilitySpec);       // ← 再清一次（空操作，冗余）
AbilitySpec->DynamicAbilityTags.AddTag(Slot);
```

**且这个顺序让"同技能判断"没法插入**（要判断时 `AbilitySpec` 已经没槽了）。

**教程的写法**：先判断同技能 → 再处理占位者 → 最后 `AssignSlotToAbility`（内部 `ClearSlot` + `AddTag`）。

#### 🟡 问题 3：`bStatusValid` 为 false 时仍然广播

```cpp
if (bStatusValid) { ...改数据... }
ClientEquipAbility(..., Equipped, ...);   // ← 没改成功也通知"已装备"
```

教程也有这个毛病。更稳的写法是把 `ClientEquipAbility` 放进 `if (bStatusValid)`。

#### 🟡 问题 4：`AbilityHasSlot` 的注释写错了

```cpp
// 装备了没（任意槽）        ← 错
bool AbilityHasSlot(const FGameplayAbilitySpec* AbilitySpec, const FGameplayTag& Slot);
```

实现是 `Tag.MatchesTagExact(Slot)` —— **"占着【指定的这个】槽吗"**。

**"装备了没"是另一个函数**（教程 `AbilityHasAnySlot`，判断有没有任意 `InputTag` 前缀的 Tag）。

#### 🟡 问题 5：`OnAbilityEquipped` 少了 `GlobeDeselect()`

教程末尾有 `GlobeDeselect()`（`SpellMenuWidgetController.cpp:162`），作用是  
**清空 `SelectedAbility` + 广播"取消选中"（右侧描述面板清空）**。

缺了这一步 → 装备完成后菜单可能仍显示上一个技能的选中态。

### 40.5 踩坑：`edit` 工具会吞掉 UTF-8 BOM

**现象**：用 `edit` 工具改完 3 个 UTF-8+BOM 的 C++ 文件后，BOM 消失了：

```
HEAD 版本  前3字节 = 239,187,191  (有 BOM)
改后       前3字节 =  47, 47, 32  (//)  ← BOM 没了
```

**影响**：内容本身没坏（中文注释是合法 UTF-8，能编译），  
但**无 BOM 的 UTF-8 文件在中文 Windows 上被编辑器保存时可能回退成 GBK** → 又掉进编码坑。

**教训**：

> **用 `edit` 类工具改 UTF-8+BOM 文件后，必须验证前 3 字节。**

**验证命令**（只读）：

```powershell
$b = [IO.File]::ReadAllBytes('文件路径')
if ($b[0] -eq 239 -and $b[1] -eq 187 -and $b[2] -eq 191) { '有 BOM' } else { '无 BOM' }
```

**修复**（只加 3 字节，内容不动）：

```powershell
$b = [IO.File]::ReadAllBytes($f)
[IO.File]::WriteAllBytes($f, [byte[]](239,187,191) + $b)
```

**为什么是"有时候会"**：同样用 `edit` 改过的 `My_AuraAbilitySystemLibrary.cpp` BOM 没丢 ——  
所以**不能靠运气，每次改完都要查**。


### 40.6 输入链路：DataAsset → 委托 → ASC 匹配

> 起因：改完 InputTag 后，发现这个 GA 的**触发按键真的换了**。这里把机制讲透。

#### 核心认知：`InputTag` 是"按键"和"技能"之间的唯一纽带

```
物理按键  ──[输入配置表，固定]──▶  InputTag  ──[DynamicAbilityTags 匹配]──▶  技能
   ↑                                 ↑                                  ↑
固定不变                    装备系统在这里做文章                  谁带着这个标签谁响应
```

**改 `InputTag` = 把纽带的另一端从旧槽解开、接到新槽上。**

#### 三段式链路（绑定阶段 / 触发阶段 / 匹配阶段）

**① 绑定阶段**（`SetupInputComponent` 时执行一次）

```cpp
// My_AuraEnhancedInputComponent.h:26-48
for (auto& Temp : InputConfig->InputActionToTags)
{
    if (Temp.InputAction && Temp.InputTag.IsValid())
    {
        BindAction(Temp.InputAction, ETriggerEvent::Started,   Object, PressedFunc, Temp.InputTag);
        BindAction(Temp.InputAction, ETriggerEvent::Completed, Object, ReleaseFunc, Temp.InputTag);
        BindAction(Temp.InputAction, ETriggerEvent::Triggered, Object, HeldFunc,    Temp.InputTag);
    }
}
```

**关键点**：`BindAction` 的**最后一个参数 `Temp.InputTag` 是"预绑定"到回调上的值（Payload）**。

```
键盘 IA_3 ──绑定──▶ 委托（把 "InputTag.3" 固化在里面）──▶ 你的函数
```

**⚠️ 精确表述**：Tag 不是"装在键盘上"，也不是"装在函数上"，而是**装在委托上、随调用一起传进去**。

**为什么这个区别重要**：`AbilityInputTagHeld` **只有一个实例**，所有按键绑的都是它：

```
IA_1 ─┐
IA_2 ─┤
IA_3 ─┼─▶ 全部指向同一个 AbilityInputTagHeld，只是各自携带不同的 Tag
IA_4 ─┤
IA_5 ─┘
```

**② 触发阶段**

```
按下数字键 3 → IA_3 触发 ETriggerEvent::Started
            → 委托执行 → AbilityInputTagPressed( "InputTag.3" )
```

三种 `ETriggerEvent` 的区别：

| ETriggerEvent | 何时触发         | 绑给谁                       |
| ------------- | ------------ | ------------------------- |
| `Started`     | 刚按下（**一次**）  | `AbilityInputTagPressed`  |
| `Triggered`   | 按住期间（**每帧**） | `AbilityInputTagHeld`     |
| `Completed`   | 松开（**一次**）   | `AbilityInputTagReleased` |

```
按下 ──── Started（一次）
  │
  │  ← 按住期间 Triggered 每帧都调（按住 1 秒 ≈ 60 次）
  │
松开 ──── Completed（一次）
```

> **不是"一次按键触发 3 个函数"**，而是**三个不同时机各自触发各自那个函数**。  
> 且三个都是**可选**的（`if (PressedFunc)` 才绑），纯瞬发技能不需要 `Held`。

**③ 匹配阶段**（GAS 找技能）

```cpp
// My_AuraAbilitySystemComponent.cpp:88-103
void UMy_AuraAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag InputTag)
{
    if (!InputTag.IsValid()) return;

    for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
    {
        if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))   // ★ 精确等号匹配
        {
            AbilitySpecInputPressed(AbilitySpec);
            if (!AbilitySpec.IsActive())
            {
                TryActivateAbility(AbilitySpec.Handle);
            }
        }
    }
}
```

**语义**：**"谁的 `DynamicAbilityTags` 里正好有这个 Tag，就激活谁。"**

`HasTagExact` 是**完全相等**，不是前缀匹配。  
理论上两个技能带同一个 Tag 会一起激活，但装备系统保证"一个槽只有一个技能"，所以实际一对一。

#### 匹配之前还有一道"路由门禁"（在 Controller 里）

```cpp
// My_Aura_Controller.cpp:153-159
void AMy_Aura_Controller::AbilityInputTagHeld(FGameplayTag InputTag)
{
    if (!InputTag.MatchesTagExact(...My_InputTag_LMB))   // 不是左键
    {
        GetAuraASC()->AbilityInputTagHeld(InputTag);     // 直接转发给 ASC
        return;
    }
    // 是左键 → 还要判断"在瞄准 / 按着 Shift"，否则走点击移动
    if (bTargeting || bShiftKeyDown) { ...激活... }
    else { ...点击移动... }
}
```

**所以完整顺序是**：

```
按键 → Tag
   ↓
① Controller 路由：是不是 LMB？要不要走移动逻辑？        ← 业务分流
   ↓
② ASC 匹配：谁的 DynamicAbilityTags 精确等于这个 Tag？   ← GAS 技能查找
   ↓
③ 激活
```

#### 实战推演：装备前后按键行为的变化

```
【装备前】火球带 My_InputTag.1
    按【数字键1】→ IA_1 → 参数 = InputTag.1
        → ASC 遍历：谁有 InputTag.1？→ 火球有 → 激活 ✅
    按【数字键3】→ 参数 = InputTag.3 → 没人有 → 什么也不发生 ❌

【装备后】火球带 My_InputTag.3（旧的 InputTag.1 被 ClearSlot 清掉了）
    按【数字键1】→ 参数 = InputTag.1 → 没人有 → 什么也不发生 ❌
    按【数字键3】→ 参数 = InputTag.3 → 火球有 → 激活 ✅
```

**这就是"改 InputTag 后触发按键跟着变"的完整解释。**

#### 为什么同一个 `InputTag` 是"一物三用"

| 用途                | 体现在哪                                        |
| ----------------- | ------------------------------------------- |
| **执行**：按哪个键触发     | `AbilityInputTagHeld` 的 `HasTagExact` 匹配    |
| **存储**：技能绑在哪个键    | `AbilitySpec.DynamicAbilityTags`            |
| **显示**：UI 上球放哪个格子 | `AbilityInfo.InputTag` → `OnAbilityInfo` 广播 |

**三者共用同一个 Tag，所以改一处 → 三处同步变化。**  
这就是"改了 InputTag，UI 位置和按键**同时**变了"的原因。

#### 为什么客户端也必须 `MarkAbilitySpecDirty`

`AbilityInputTagHeld` **在客户端本地执行**（客户端要能立刻响应按键）

```
服务器上：火球在槽3
客户端本地（复制没到）：火球还在槽1
→ 按数字键1，客户端本地匹配上了 → 错误地激活火球（预测）
→ 服务器："你槽1没技能" → 拒绝 → 回滚 → 手感抽搐
```

**所以 `MarkAbilitySpecDirty` 保证的"数据同步"，直接决定按键匹配是否与服务器一致。**

#### 两张表配合，决定"哪个键触发哪个技能"

| 表                   | 在哪                                                         | 决定什么             |
| ------------------- | ---------------------------------------------------------- | ---------------- |
| **输入配置表**           | `My_AuraInputConfig` DataAsset（{InputAction, InputTag} 数组） | 物理键 ↔ InputTag   |
| **StartUpInputTag** | 每个技能的 GA 蓝图里                                               | 技能初始绑哪个 InputTag |
|                     |                                                            |                  |

```
技能蓝图 StartUpInputTag = My_InputTag.1     ← 决定初始装在哪（装备系统可改）
输入配置表  键盘3 ←→ My_InputTag.3           ← 决定哪个键触发哪个 Tag
```

**自己验证的三步**：

1. 打开 `My_AuraInputConfig` DataAsset → 看清键 ↔ Tag 的表
2. 打开火球的 GA 蓝图 → 看 `StartUpInputTag`
3. 进游戏：装备火球到槽3 → 按 1（无效）→ 按 3（触发）

### 40.7 本章一句话总结

**装备功能实现本身不难（服务器改 Tag + 两个 RPC + 广播两条 Info），  
难的是"为什么这么设计"和"缓存/现读怎么选"。  
而 `SelectedSlot` 这种"只写不读"的教程遗留物，提醒我们：  
读教程代码时要主动验证每个变量的真实用途，不要假设它有用。**

---

## 四十一、异步节点与委托：C++ 怎么通知蓝图（深度版）

> 第二十一章讲了「怎么用」，本章讲「**为什么长这样**」。  
> 看完本章，任何 `UBlueprintAsyncActionBase` 节点（包括引擎自带的 `UAbilityAsync_*` 系列）都能一眼看懂。

### 41.1 一个类比：异步节点 = 雇了一个临时工

把整个 `UMy_WaitCoolDownChange` 想象成**一个临时工**：

| 代码                                      | 类比                             |
| --------------------------------------- | ------------------------------ |
| `UMy_WaitCoolDownChange` 这个类            | 一个**临时工**                      |
| 工厂函数 `WaitCoolDownChange`               | **雇佣手续**（造出这个临时工）              |
| 成员 `ASC` / `CoolDownTag`                | 交代他「盯谁的、盯哪个冷却」                 |
| 白箭头 `Cool Down Start` / `Cool Down End` | 你留下的**电话号码**                   |
| `CoolDownStart.Broadcast(...)`          | 临时工**打电话通知你**                  |
| 蓝色 `Async Task` 脚 + `EndTask()`         | **解雇**他（`Async Task` 脚就是"他本人"） |
|                                         |                                |

**整个类只干一件事：替你去听一个"蓝图绑不到"的事件，有情况再通知蓝图。**


### 41.2 为什么要雇这个临时工 —— 蓝图有两道墙翻不过去

待监听的两件事（冷却 GE 被加上 / 冷却 Tag 数归零）都发生在 **ASC** 里，而 ASC 的委托是**原生委托**：

```cpp
// GameplayEffectTypes.h:940
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnGameplayEffectTagCountChanged, const FGameplayTag, int32);
//      ^^^^^^^^^^^^^^^^^^^^^^ 没有 DYNAMIC

// AbilitySystemComponent.h:104
DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnGameplayEffectAppliedDelegate, UAbilitySystemComponent*, const FGameplayEffectSpec&, FActiveGameplayEffectHandle);
//      ^^^^^^^^^^^^^^^^^^^^^^ 同样没有 DYNAMIC
```

| 墙       | 内容                                                                                                                                    |
| ------- | ------------------------------------------------------------------------------------------------------------------------------------- |
| **墙 1** | **原生委托对蓝图完全不可见** —— 它不是 `UPROPERTY`、没有对应 UFunction、不是 `BlueprintAssignable`                                                           |
| **墙 2** | **就算是 dynamic 也没用** —— 蓝图只能绑「对象身上的委托**属性**」，绑不了「某个函数的**返回值**」。而 `RegisterGameplayTagEvent` 返回的恰恰是 `FOnGameplayEffectTagCountChanged&` |
|         |                                                                                                                                       |

> ⚠️ **措辞要准确**：不是「不写异步节点不行」，而是「**蓝图没法直接绑 ASC 的委托**」。  
> 你也可以在自己能改的类上写一个「转发委托」绕过去 —— 见 41.10 路线 B。

**另一个容易搞错的点**：不要以为「技能触发」就等于「冷却开始」。这两件事根本不是一回事 ——

- 技能可能**释放失败**（蓝不够、被打断）
- 技能放成功，但冷却 GE 被**抵抗/免疫**
- 冷却会**叠加**（多个来源加同一个 Tag）
- 冷却会被**驱散**提前结束
- **剩余时间**只有 ASC 算得出来，技能不知道

所以 UI 要盯的是 **ASC**，不是技能。


### 41.3 工厂函数是什么 —— 它是门票，不是可选项

**一句话：造这个对象、并把它交出去的那个 `static` 函数。**

```cpp
//        返回值就是本类 → 所以叫"工厂"（生产者）
UMy_WaitCoolDownChange* UMy_WaitCoolDownChange::WaitCoolDownChange(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTag& InCoolDownTag)
{
    UMy_WaitCoolDownChange* Obj = NewObject<UMy_WaitCoolDownChange>();   // ① 造
    Obj->ASC = AbilitySystemComponent;                                   // ② 记下盯谁
    Obj->CoolDownTag = InCoolDownTag;                                    // ③ 记下盯哪个 Tag

    if (!IsValid(AbilitySystemComponent) || !InCoolDownTag.IsValid())    // ④ 参数不对就别雇了
    {
        Obj->EndTask();
        return nullptr;        // 返回空 → 节点展开后有一层 IsValid 判断，会直接走 Then，不崩
    }

    // ⑤ 临时工自己去 ASC 那里登记监听（★ 翻译发生在这一刻）
    AbilitySystemComponent->RegisterGameplayTagEvent(InCoolDownTag, EGameplayTagEventType::NewOrRemoved)
        .AddUObject(Obj, &UMy_WaitCoolDownChange::CoolDownTagChanged);
    AbilitySystemComponent->OnActiveGameplayEffectAddedDelegateToSelf
        .AddUObject(Obj, &UMy_WaitCoolDownChange::OnActiveEffectAdded);

    return Obj;                // ⑥ 交货：引擎把他存进蓝图节点的局部变量
}
```

**为什么必须有它？因为它是这个节点类型的门票。**

引擎规定：想让一个 `UBlueprintAsyncActionBase` 子类变成蓝图节点，必须有一个  
**「`static` + 返回值是本类指针 + `UFUNCTION(BlueprintCallable)`」** 的函数。  
原因是节点运行时得**凭空造出一个对象**，而蓝图中唯一能「带参数调 C++ 造对象」的方式，就是调 `static` 函数。

> 类比：工厂函数 = **雇佣手续**。没有它，蓝图节点不知道该找谁去要人。


### 41.4 引脚从哪来：**引擎定结构，你定名字**

节点不是普通函数节点，它的每一个脚都由 UE 的 `UK2Node_AsyncAction`（继承 `UK2Node_BaseAsyncTask`）按固定规则生成，规则在 `K2Node_BaseAsyncTask.cpp` 的 `AllocateDefaultPins()`。

| 引脚                        | 谁定        | 依据                                                               |
| ------------------------- | --------- | ---------------------------------------------------------------- |
| 左 `Execute` / 右 `Then`    | **引擎**写死  | `K2Node_BaseAsyncTask.cpp:99 / 116`                              |
| 蓝色 `Async Task` 脚**存不存在** | **引擎**    | 有 `ExposedAsyncProxy` 元数据才生成（line 119）                           |
| 蓝色脚**叫什么名字**              | **你**     | `UCLASS(meta=(ExposedAsyncProxy = "AsyncTask"))`                 |
| 左侧有哪些输入脚                  | **你**     | 工厂函数的参数表（line 179 起遍历）                                           |
| 输入脚的名字                    | **你**     | 参数变量名（`AbilitySystemComponent` → 显示成 `Ability System Component`） |
| 右侧有几颗白箭头                  | **你**     | 有几个多播委托属性（line 147 遍历）                                           |
| 白箭头的名字                    | **你**     | 委托属性名（`CoolDownStart` → `Cool Down Start`）                       |
| 绿色参数脚                     | **你（间接）** | 委托宏里写的参数名（line 162，只取**第一个**委托的签名）                               |
| 引脚的排列顺序                   | **引擎**    | 代码里 `CreatePin` 的调用顺序 = 从上到下                                     |

**三条补充规则**：

1. **返回值不生成脚** —— 工厂函数的 `ReturnParm` 被 line 187-191 跳过，改头换面成了蓝色的 `Async Task` 脚
2. **`const FGameplayTag&` 生成"引用脚"** —— line 194 `PinParams.bIsReference = true`，不能手填字面量，必须喂变量
3. **所有委托必须有相同签名** —— line 155-158 只取第一个委托的签名函数；line 334 注释原话：*"each delegate must have the same signature"*

**硬限制**：这种节点**只能放在 Event Graph / 宏里**，不能放进函数里（line 81-91）。标题右边的小闹钟图标就是标记。


### 41.5 节点展开图（编译期）

这个节点在编译时会被展开成一张小图（`K2Node_BaseAsyncTask.cpp:415-514`）：

```
Execute ─► [ WaitCoolDownChange ] ─► IsValid(Proxy)? ─┬─ True ─► AddDelegate(Proxy->CoolDownStart, 事件A)
            工厂函数                                   │         │
            │ 返回值 ──────────────► 蓝色 Async Task    ├─► AddDelegate(Proxy->CoolDownEnd, 事件B)
            │                                          │         │
            │                                          │         └─► Activate() ─► Then
            │                                          │
            │                                          └─ False ─► Then   （Proxy 为 null 时直接跳过去）
            └─ 参数 → 输入脚
```

| 从图里能看出的结论                     | 说明                                                             |
| ----------------------------- | -------------------------------------------------------------- |
| **绑监听在工厂函数之后**，外面包了 `IsValid` | 这就是返回 `nullptr` 安全的原因                                          |
| **`Activate()` 排在最后**         | line 485-504；它是引擎留给你的「绑定齐了、可以开始干活了」的钩子（你这里没重写，是空的）             |
| **一个委托都没有 → 编译报错**            | line 478-482：`"BaseAsyncTask: Proxy has no delegates defined"` |
| 你连在 `Then` 后面的东西              | 实际接在 `Activate` 之后                                             |
| `HideThen` 元数据                | 可以干掉 `Then` 脚（line 107）                                        |


### 41.6 `BlueprintInternalUseOnly` = 菜单护栏

```cpp
UFUNCTION(BlueprintCallable, meta=(BlueprintInternalUseOnly = "true"))
static UMy_WaitCoolDownChange* WaitCoolDownChange(...);
```

**一句话：让这个函数「编译期合法、用户菜单里搜不到」。**

```cpp
// EdGraphSchema_K2.cpp:950-954
bool UEdGraphSchema_K2::CanUserKismetCallFunction(const UFunction* Function)
{
	return Function && 
		(Function->HasAllFunctionFlags(FUNC_BlueprintCallable) 
		 && !Function->GetBoolMetaData(FBlueprintMetadata::MD_BlueprintInternalUseOnly)   // ← 就是这里
		 && ...);
}
```

|                                   | 加了 meta | 不加 meta |
| --------------------------------- | ------- | ------- |
| 蓝图右键菜单能搜到 `Wait Cool Down Change` | ❌ 搜不到   | ✅ 搜得到   |
| 能画出**普通函数节点**                     | ❌ 不能    | ✅ **能** |
| 异步节点（白箭头那个）能用                     | ✅ 照常能用  | ✅ 也能用   |

> **不加 meta 的后果不是「少个功能」，而是同一个函数在蓝图里出现了两个入口。**

**错图长这样**（不加 meta 时能画出来，能编译、能保存、运行不报错，但全错）：

```
Event BeginPlay ──► [ Wait Cool Down Change ]        ← 普通函数节点（没有白箭头！）
                        ├─ Ability System Component ● ← OverlayWidgetController.ASC
                        ├─ In Cool Down Tag        ● ← Cooldown.Fire.FireBolt
                        └─ Return Value            ○ ← 空着
```

这时代码里的 ⑤ 已经把**两条监听登记到 ASC 上**了，但：

| 时刻        | 引擎干了什么                                 | 结果            |
| --------- | -------------------------------------- | ------------- |
| BeginPlay | 工厂函数跑了，监听挂上了                           | 对象活了          |
| 放火球       | `CoolDownStart.Broadcast(HighestTime)` | **广播给 0 个听众** |
| 冷却结束      | `CoolDownEnd.Broadcast(0.f)`           | 同样没人听         |
| 之后        | 没人调 `EndTask()`                        | ⚠️ 对象**永不回收** |

**表面现象**：UI 冷却倒计时永远不动。你去查原因时会以为是 `WaitCoolDownChange` 写错了，**其实 C++ 一行都没错，是连线错了。**

加了 meta 之后，你**根本没有机会**画出那张错图 —— 白箭头天生就在节点上，没接就是没接，一眼看得出来。

**旁证**：引擎自己也这么用。`UBlueprintAsyncActionBase::Activate` 的声明就是：

```cpp
/** Called to trigger the action once the delegates have been bound */
UFUNCTION(BlueprintCallable, meta=(BlueprintInternalUseOnly="true"))
virtual void Activate();
```

注释和 meta 是配套的：**「这个函数只给专用节点用，不给你手动用。」**


### 41.7 `BlueprintAssignable` 是「权限」，不是「外观」

常见误解：「`BlueprintAssignable` 就是让委托能在蓝图用，那为什么它变成了输出引脚？」

> **`BlueprintAssignable` 回答的是「蓝图有没有权限对这个委托 Add/Remove/Assign」，它不规定 UI 画成什么样。**

引擎其实是**两步把关**：

| 步骤              | 代码                             | 检查条件                                                                             |
| --------------- | ------------------------------ | -------------------------------------------------------------------------------- |
| ① 生成白箭头         | `K2Node_BaseAsyncTask.cpp:149` | 只看是不是 `FMulticastDelegateProperty` —— **连 `BlueprintAssignable` 都没查**            |
| ② 点白箭头去绑 / 编译展开 | `K2Node_MCDelegate.cpp:64-66`  | 检查 `CPF_BlueprintAssignable`，否则报 `Event Dispatcher is not 'BlueprintAssignable'` |
|                 |                                |                                                                                  |

**真正决定「形态」的是：委托的宿主对象什么时候存在。**

|              | 普通变量上的委托（Actor / Widget 上的）             | 异步节点上的委托                       |
| ------------ | --------------------------------------- | ------------------------------ |
| 对象**编辑期**存在吗 | ✅ 存在                                    | ❌ **不存在**，运行期才 `NewObject`     |
| 蓝图怎么绑        | 拖变量 → 右键 → `Assign / Bind Event to XXX` | 节点**自己画一颗脚**给你拖                |
| 引擎的绑定入口      | `UK2Node_DelegateSet` 的菜单项              | `K2Node_BaseAsyncTask` 里写死的输出脚 |
| 展开后的结果       | `AddDelegate(对象->委托, 自定义事件)`            | **一模一样**                       |

**同一个 `BlueprintAssignable` 属性，两种宿主 → 两种呈现。** 变量有「实例」可以指，所以给你一颗 Bind 节点；异步节点的对象还不存在，唯一能指的「靶子」就是节点自己，于是 UE 干脆把绑定入口画在节点上。

**再强调：白箭头「长得像 exec」是假象**（源码 line 151 写死的就是 `PC_Exec`）：

|          | `Then`（真 exec） | `Cool Down Start`（假 exec） |
| -------- | -------------- | ------------------------- |
| 语义       | 这行做完了，继续往下     | **在这里注册一个回调**             |
| 接上后立刻执行吗 | 立刻             | **不立刻**，等 `Broadcast`     |
| 能接几个     | 多个             | 多个（多播）                    |


### 41.8 两种委托：原生 vs dynamic（本项目里同时用了这两种）

|                    | `CoolDownStart` / `CoolDownEnd`     | ASC 的那两个                |
| ------------------ | ----------------------------------- | ----------------------- |
| 宏                  | `DECLARE_**DYNAMIC**_MULTICAST_...` | `DECLARE_MULTICAST_...` |
| 类型                 | **dynamic 委托**                      | **原生委托**                |
| 内部存什么              | **函数名字符串**（靠反射找）                    | **C++ 函数指针**（直接调）       |
| 绑什么                | 必须是 UFunction                       | 普通成员函数即可                |
| 蓝图能绑吗              | ✅ 能                                 | ❌ 不能                    |
| 需要 `UFUNCTION()` 吗 | 绑它的蓝图事件天生是 UFunction                | **不需要**                 |

这正好解释了你代码里的一个「不对称」：

```cpp
// 你绑 ASC 的两个：AddUObject + 普通成员函数（没有 UFUNCTION）
AbilitySystemComponent->RegisterGameplayTagEvent(...).AddUObject(this, &UMy_WaitCoolDownChange::CoolDownTagChanged);
AbilitySystemComponent->OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(this, &UMy_WaitCoolDownChange::OnActiveEffectAdded);

// 蓝图绑你的两个：必须是 UFunction（蓝图自定义事件天生满足）
CoolDownStart.Broadcast(HighestTime);
```

> **一句话**：原生委托走「函数指针」，dynamic 委托走「函数名 + 反射」。  
> 前者蓝图看不见，后者蓝图能绑。**异步节点的全部工作，就是把左边翻译成右边。**


### 41.9 `Broadcast` 的完整链路（含 UHT 生成的证据）

**证据就在自己项目里**：

```
Intermediate/Build/Win64/UnrealEditor/Inc/Aura/UHT/
├── My_WaitCoolDownChange.generated.h    ← 声明
└── My_WaitCoolDownChange.gen.cpp        ← 实现（关键都在这）
```

**① 宏做的事**（`DelegateCombinations.h:53`）—— 你写的 `OneParam` 展开后：

```cpp
FUNC_DECLARE_DYNAMIC_MULTICAST_DELEGATE( FWeakObjectPtr, DelegateName,
    DelegateName##_DelegateWrapper,          // ← wrapper 函数名
    FUNC_CONCAT( Param1Type InParam1 ),      // ← wrapper 的参数表
    FUNC_CONCAT( *this, InParam1 ),          // ← 广播时怎么调 wrapper
    void, Param1Type )
```

两件事同时发生：**生成一个类型**（内部 = 回调列表 + `Broadcast`），**并把 wrapper 的名字交给引擎**。

**② UHT 生成的 wrapper 函数**（`My_WaitCoolDownChange.gen.cpp:55-62`，本项目真实代码）：

```cpp
void FMy_CoolDownChangeSignature_DelegateWrapper(const FMulticastScriptDelegate& My_CoolDownChangeSignature, float TimeRemaining)
{
	struct _Script_Aura_eventMy_CoolDownChangeSignature_Parms
	{
		float TimeRemaining;
	};
	_Script_Aura_eventMy_CoolDownChangeSignature_Parms Parms;
	Parms.TimeRemaining = TimeRemaining;                                  // ① 装进"参数包"
	My_CoolDownChangeSignature.ProcessMulticastDelegate<UObject>(&Parms); // ② 遍历所有回调，逐个调用
}
```

**这就是「为什么不是立刻执行、要等 Broadcast」的全部秘密。**

**③ UHT 还生成了一个 UFunction**（`gen.cpp:34 / 43`）：

```cpp
NewProp_TimeRemaining = { "TimeRemaining", ..., EPropertyGenFlags::Float, ... };   // 参数属性
FuncParams = { ..., "My_CoolDownChangeSignature__DelegateSignature", ... };        // 签名函数
```

**④ `CoolDownStart` 登记时指向它**（`gen.cpp:213`）：

```cpp
FMulticastDelegatePropertyParams NewProp_CoolDownStart =
{ "CoolDownStart", ..., EPropertyGenFlags::InlineMulticastDelegate, ...,
  STRUCT_OFFSET(UMy_WaitCoolDownChange, CoolDownStart),                              // 变量偏移
  Z_Construct_UDelegateFunction_..._My_CoolDownChangeSignature__DelegateSignature,   // ★ SignatureFunction
  ... };
```

**闭环了** —— 蓝图那颗绿色 `Time Remaining` 脚的来源：

```
gen.cpp:34/43   生成属性 TimeRemaining(float) + UFunction 签名
gen.cpp:213     CoolDownStart 属性指向该 UFunction
        ↓
K2Node_BaseAsyncTask.cpp:157   DelegateSignatureFunction = Property->SignatureFunction;
        ↓
K2Node_BaseAsyncTask.cpp:170   CreatePin(EGPD_Output, ..., Param->GetFName());
        ↓
   蓝图上的 "Time Remaining"
```

**⑤ 完整的三次调用链**（★ 中间那次是**你自己**发起的，别漏）：

```
【第1次】ASC 的原生委托 ──► 你的 C++ 函数 OnActiveEffectAdded(...)
                                  │
                                  │  ← 这里是你自己的代码！可以判断、计算、过滤
                                  ▼
【第2次】你 ──► CoolDownStart.Broadcast(HighestTime)
                    │
                    │  → DelegateWrapper(*this, HighestTime)
                    │  → Parms.TimeRemaining = HighestTime
                    │  → ProcessMulticastDelegate(&Parms)
                    │     → 遍历 { 对象, 函数名 }
                    ▼
【第3次】引擎 ──► 蓝图里你绑的自定义事件，收到 TimeRemaining = 8.0
```

**⑥ 参数是你定的，不是 UE 给的**：

| 你写                                                  | 蓝图上出现                       |
| --------------------------------------------------- | --------------------------- |
| `_OneParam(..., float, TimeRemaining)`              | 绿色脚 `Time Remaining`（float） |
| `_TwoParams(..., float, Remaining, bool, bStarted)` | 绿色脚**两颗**                   |
| `DECLARE_DYNAMIC_MULTICAST_DELEGATE()`（无参）          | **一颗都没有**，只有白箭头             |

**注意参数个数不一样**：

```
ASC 原生委托给 OnActiveEffectAdded 的参数（3 个）：
    UAbilitySystemComponent* TargetASC / const FGameplayEffectSpec& Spec / FActiveGameplayEffectHandle Handle
                    │
                    │  ← 你的代码从这 3 个里"挑重点"，算出 1 个数
                    ▼
你给 UI 的参数（1 个）：
    float TimeRemaining
```

**这就是「翻译官」的价值** —— 原始信息又杂又多（`Spec`、`Handle` 蓝图根本用不了），翻译成 UI 真正想要的那一个数。

> 绿色脚是**节点上的输出脚**，它把值送出来；**不是**自动塞进事件体，你得自己拖线过去用。


### 41.10 什么时候需要异步节点 —— 两条路线对比

**判据一句话**：

> ## **你能不能改到「发信号的那一行」？**
>
> - **能** → 用普通 dynamic 委托 + 蓝图 `Bind Event`（路线 B，最省事）
> - **不能**（引擎内部、原生委托）→ 要么写转发委托，要么写异步节点
> - 再看**是不是「一次性任务」**：是 → 异步节点更合适（自带结束）

**路线 A：异步节点**（教程选的）—— 包一个临时工替你去听。

**路线 B：转发委托** —— 在自己能改的类上开一个 dynamic 委托，把 ASC 的原生事件转发出去：

```cpp
// 在 UMy_AuraAbilitySystemComponent 里（自己的类，能改）
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCooldownChanged, float, TimeRemaining);

UPROPERTY(BlueprintAssignable)
FOnCooldownChanged OnCooldownStarted;      // ← 蓝图能 Bind Event

void UMy_AuraAbilitySystemComponent::OnGEEffectAdded(...)
{
    OnCooldownStarted.Broadcast(剩余时间);   // 转发
}
```

蓝图：`Get Aura ASC → Bind Event to On Cooldown Started`。

|       | 路线 B：转发委托                    | 路线 A：异步节点                          |
| ----- | ---------------------------- | ---------------------------------- |
| 额外类   | 不加新类                         | 加一个 `UBlueprintAsyncActionBase` 子类 |
| 委托放哪  | **必须找宿主对象**（ASC / Character） | **不用宿主**，节点自己造                     |
| 蓝图怎么用 | 先拿到对象，再 Bind Event           | 在 Event Graph 里直接拖白箭头              |
| 生命周期  | 委托**常驻**，永远挂着                | `EndTask()` 明确结束，用完就扔              |
| 换监听对象 | 得换宿主或重写                      | 参数传不同 ASC 即可，同一节点通用                |
| 适合    | **长期存在、多人多地都要听的广播**          | **一次性的、有始有终的任务**                   |

> **不是「必须用异步节点」，而是「蓝图没法直接绑 ASC 的委托」。** 两条路都通，教程选 A 是风格偏好。  
> 另外：GAS 引擎自带一批异步节点（`UAbilityAsync_WaitGameplayTagAdded` / `WaitAttributeChanged` / `WaitGameplayEffectApplied`…），**先翻引擎有没有现成的，再决定自己写。**


### 41.11 生命周期：为什么 `EndTask` 必须调

`UBlueprintAsyncActionBase` 的构造函数（`BlueprintAsyncActionBase.cpp:13-20`）：

```cpp
if (!HasAnyFlags(RF_ClassDefaultObject))
{
    SetFlags(RF_StrongRefOnFrame);   // ← 盖章："GC 别收我"
}
```

`RF_StrongRefOnFrame` 的定义（`ObjectMacros.h:543`）：

```
///< References to this object from persistent function frame are handled as strong ones.
```

蓝图 ubergraph 的**持久帧**（存局部变量的地方）在 GC 时的处理（`BlueprintGeneratedClass.cpp:1909-1926`）：

```cpp
if (!Object->HasAnyFlags(RF_StrongRefOnFrame))
{
    // 没有这个标记 → 按弱引用处理，GC 时会被清成 nullptr
    if (InnerCollector.MarkWeakObjectReferenceForClearing(&Object)) return;
}
InnerCollector.AddReferencedObject(Object, ...);   // 有这个标记 → 强引用，GC 不收
```

翻译成人话：

> 蓝图节点之间的连线（局部变量）默认是**弱引用** —— 这是故意的，否则一个 Latent 节点会把对象钉死一辈子。  
> 但异步节点需要「活到任务结束」，所以基类在构造时给自己盖了个章：**「我这个持久帧里的引用，当强引用算。」**

```
EndTask() → SetReadyToDestroy() → ClearFlags(RF_StrongRefOnFrame) → 下次 GC 回收
                ↑
         没人调 → 章一直在 → 对象一直在 → 泄漏
```

**为什么平时察觉不到**：PIE 结束整个 World 被销毁，什么都回收了。打包后反复进出关卡才会看到内存曲线不对，而且**不报错、不崩、日志干净**。

### 41.12 本章一句话总结

**异步节点不是「C++ 主动通知蓝图」的唯一方式，而是「当发信号的那一行你改不到时」的翻译官。  
工厂函数是它的门票（引擎规定必须有），白箭头是它替你造的绑定入口，  
`Broadcast` 是你自己主动发起的那一次调用 —— 中间隔着你的 C++ 代码，参数也是你重新挑过的。**

**记忆口诀**：

> **能改到发信号那一行 → 普通委托就够了。**  
> **改不到（引擎内部的事）→ 要么自己转发，要么雇个临时工（异步节点）。**

---

## 四十二、SpellMenu 功能收尾（完成）

### 42.1 本次改动：新增 `OnSpellGlobeReassign` 委托

```cpp
// My_SpellMenuWidgetController.h —— 新增
// 转配技能后取消 SelectImage 的显示委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMy_SpellGlobeReassignSignature, const FGameplayTag&, Abilitytag);

UPROPERTY(BlueprintAssignable)
FMy_SpellGlobeReassignSignature OnSpellGlobeReassign;
```

```cpp
// My_SpellMenuWidgetController.cpp —— OnAbilityEquipped() 末尾
OnStopWaitForEquipSelection.Broadcast(AbilityDA->FindAbilityInfoFromTag(AbilityTag).AbilityType);
OnSpellGlobeReassign.Broadcast(AbilityTag);      // ← 新增：通知球体刷新，取消"选中态"显示
```

### 42.2 为什么不用教程的 `GlobeDeselect()`

这正是第 40.4 节复查问题 #5（`OnAbilityEquipped` 缺少收尾）的**另一种解法**：

| 做法                                                   | 机制                             | 特点                        |
| ---------------------------------------------------- | ------------------------------ | ------------------------- |
| **教程**：`GlobeDeselect()`                             | 清空 `SelectedAbility` 并广播「取消选中」 | 描述面板**整个清空**，用户刚看到的技能信息没了 |
| **本实现**：`OnSpellGlobeReassign.Broadcast(AbilityTag)` | 只广播「这个技能变了」，怎么做交给蓝图            | 描述面板可以**保留**，只刷新球体上的槽位显示  |

> **设计取舍**：教程是「一刀切清空」，本实现是「广播事实，让 UI 自己决定」——后者更灵活，也更符合"Controller 只负责通知，不负责决定 UI 长什么样"的分层原则。


### 42.3 SpellMenu 功能清单（收尾核对）

| 功能              | 入口                         | 数据流                                                                                     |
| --------------- | -------------------------- | --------------------------------------------------------------------------------------- |
| 开关菜单            | 按 Tab                      | `My_AuraPlayerController` → HUD 切 UI 模式                                                 |
| 点击技能球 → 显示描述    | `My_WBP_SpellGlobe_Button` | `SpellGlobeSelected` → `OnAbilityInfo`                                                  |
| 升级按钮（Enable 判定） | `EquippedButtonPressed`    | StatusTag + SpellPoint 决定（见第 35 章）                                                      |
| 装备按钮 → 进入选槽模式   | `EquippedButtonPressed`    | `OnWaitForEquipSelection` 广播                                                            |
| 点槽位 → 装备        | `My_WBP_Equipted_Button`   | `EquipSpellRowGlobePressed` → ASC `ServerEquipAbility`（见第 39 章）                         |
| 装备后刷新 HUD 图标    | —                          | ASC `OnAbilityEquipped` → `My_OverlayWidgetController`（两次 `OnAbilityInfo` 广播：清旧槽 + 填新槽） |
| 装备后刷新球体         | —                          | `OnStopWaitForEquipSelection` + **`OnSpellGlobeReassign`**（本次新增）                        |

### 42.4 一句话总结

**装备功能的最后一块拼图不是"多调一个函数"，而是"用广播替代清空"——  
Controller 只广播事实（哪个技能变了），把"UI 该长什么样"留给蓝图决定。  
这也是整个 SpellMenu 从头到尾一直遵循的分层原则。**

---

## 四十三、构建速度排查：磁盘、UBT 并行、.uproject vs .sln


### 43.1 真正的瓶颈：项目在机械硬盘上

| 盘符     | 物理盘（注册表 `disk\Enum`）    | 介质               | 容量     | 可用       |
| ------ | ----------------------- | ---------------- | ------ | -------- |
| **C:** | `NVMe KINGSTON SNVS500` | ✅ **NVMe SSD**   | 465 GB | 只剩 53 GB |
| **D:** | `WDC WD10EZEX-00BBHA0`  | ❌ **7200 转机械硬盘** | 932 GB | 512 GB   |

而**所有关键路径都在 D 盘**：

```
D:\UE Engine\UE_5.2                  ← 引擎源码 + 链接时要读的 .lib
D:\UE5 Project\...\Source            ← 你的源码
D:\UE5 Project\...\Intermediate      ← 2.35 GB，obj / 响应文件 / PCH
      └─ Build\Win64\x64\AuraEditor\DebugGame\Engine\
             SharedPCH.Engine.NonOptimized.ShadowErrors.InclOrderUnreal5_0.h.pch   ← 1.7 GB
D:\UE5 Project\...\Binaries          ← 0.17 GB，DLL / PDB
```

|                 | 7200 转机械   | 入门 NVMe           | 倍数         |
| --------------- | ---------- | ----------------- | ---------- |
| 顺序读             | ~150 MB/s  | ~~1500~~2000 MB/s | 10~13×     |
| **4K 随机读 IOPS** | ~~100~~150 | ~40,000+          | **约 300×** |
| 访问延迟            | ~~8~~12 ms | ~0.1 ms           | ~100×      |

**编译/链接恰好是「大量小文件 + 随机读写」** —— 机械盘最怕的场景。  
再加上内存被 Rider 占了 10.5 GB（可用只剩 7~11 GB），那个 1.7 GB 的 PCH **缓存不住，每个 `cl.exe` 都要从机械盘重读**。

> ⚠️ **注意**：慢的原因**不是「盘符叫 D」**，而是「D 那块盘是机械硬盘」。  
> 页面文件（`c:\pagefile.sys`）和 Rider 缓存（`%LOCALAPPDATA%\JetBrains`）都已经在 SSD 上，**这两处是对的**。

**可行的改善**（按性价比）：

| 方案                                                           | 成本  | 收益                        |
| ------------------------------------------------------------ | --- | ------------------------- |
| 把 `Intermediate` + `Binaries`（共 2.5 GB）用 **junction** 挪到 C 盘 | 0   | PCH 读取 + obj/PDB 写入全上 SSD |
| 加一块 SSD（1TB SATA 即可），引擎+项目整体搬过去                              | 一块盘 | 根本解（连引擎头文件、`.lib` 都上 SSD） |
| 日常用 Live Coding（跳过链接 = 跳过最大一笔磁盘写入）                           | 0   | 在机械盘上尤其明显                 |

> ⚠️ 删 junction 必须用 `cmd /c rmdir`；**不要用 `Remove-Item -Recurse`**（某些 PowerShell 版本会穿透联接删掉真实内容）。


### 43.2 UBT 的并行数是怎么算的

```
最大并行数 = Min( 物理核数 , 可用物理内存 ÷ 每动作内存 )
```

源码 `UnrealBuildTool\System\Utils.cs:1310-1322`：

```csharp
if (MemoryPerActionBytes > 0)
{
    long FreeMemoryBytes = GetFreeMemoryBytes();          // = GC 看到的「总内存 − 已用」
    int TotalMemoryActions = Convert.ToInt32(FreeMemoryBytes / MemoryPerActionBytes);
    if (TotalMemoryActions < MaxActionsToExecuteInParallel)
        MaxActionsToExecuteInParallel = Math.Max(1, Math.Min(MaxActionsToExecuteInParallel, TotalMemoryActions));
}
```

**关键坑：`Target.cs` 里的 `MemoryPerActionGB` 只能调大，不能调小。**  
`ParallelExecutor.cs:44 / 98`：

```csharp
private static double MemoryPerActionBytes = 1.5 * 1024 * 1024 * 1024;   // 硬编码默认 1.5 GB

double MemoryPerActionBytesComputed = Math.Max(MemoryPerActionBytes, MemoryPerActionBytesOverride);
//                                            ↑ 1.5 GB 是地板，填 0.9 被直接吃掉
```

所以：

| 写什么                       | 结果                                                                                                                                              |
| ------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| `MemoryPerActionGB = 0.9` | ❌ **无效** —— `Max(1.5, 0.9) = 1.5`                                                                                                               |
| `MemoryPerActionGB = 3.0` | ✅ 生效，但**更保守**（并行数变少）                                                                                                                            |
| 想真正放开                     | 只能改 `%APPDATA%\Unreal Engine\UnrealBuildTool\BuildConfiguration.xml` 里的 `MemoryPerActionBytes`（源码注释：*Set to 0 to disable free memory checking*） |

> **而且就算放开了收益也很小**：`Building 8 actions with 7 processes` —— 8 个动作只差 1 个并行位；  
> 而**链接必须等所有编译完成**，关键路径几乎不变。


### 43.3 `.uproject` vs `.sln`

|       | `Aura.uproject`（0.7 KB） | `Aura.sln`（3.3 KB） |
| ----- | ----------------------- | ------------------ |
| 是什么   | **项目的源头**（JSON）         | **给 IDE 看的工程索引**   |
| 谁生成   | 你 / UE 编辑器              | **UBT 自动生成**       |
| 谁认它   | UE 编辑器、UBT、打包           | 只有 IDE（VS / Rider） |
| 删了会怎样 | ❌ 项目没了                  | ✅ 重新生成即可           |

```
Aura.uproject  +  Aura.Build.cs  +  AuraEditor.Target.cs   ← 源头（你维护）
        │  UBT -Mode=GenerateProjectFiles
        ▼
Aura.sln  +  Intermediate\ProjectFiles\{UE5,Aura}.vcxproj  ← 生成物
        │
        ▼
Rider / Visual Studio
```

**一个很有说明力的细节**：`Aura.sln` 被 git 跟踪，但它引用的两个 `.vcxproj` 在 `Intermediate\` 下、被 `.gitignore` 排除。  
→ 别人克隆仓库后，`Aura.sln` 是个**空壳**，必须先 `GenerateProjectFiles`。  
→ **这就证明了 `.sln` 是派生物。**

**为什么 Rider 两个都能打开**：它装了两套集成。

| 打开              | 机制                             | 能力                                                  |
| --------------- | ------------------------------ | --------------------------------------------------- |
| **`.uproject`** | **Rider for Unreal Engine** 插件 | 全功能（蓝图索引、`.uasset` 跳转、Target/Config 下拉、Live Coding） |
| `.sln`          | 通用 C++ / MSBuild               | 能编译能跳转，缺 UE 专属功能                                    |

JetBrains [官方文档](https://www.jetbrains.com/help/rider/2022.3/Unreal_Engine__Before_You_Start.html)原话：

> *"You can work with the `.uproject` directly in JetBrains Rider, **without generating a Visual Studio solution**… On Windows, you can alternatively open your `.sln` files."*

**结论：日常用 `.uproject` 打开**（JetBrains 主推路径）。注意这跟"引擎索引"无关 —— 换打开方式**不影响** F12 跳引擎代码。

### 43.4 一句话总结

**慢的不是"哪个盘符"，是"哪块盘"。D 盘是机械硬盘，而引擎 + 项目 + 所有编译产物都在上面 —— 这才是"改 2 行也慢"的头号原因；  
`MemoryPerActionGB` 调小无效（被 1.5 GB 地板吃掉），因为瓶颈根本不是并行度；  
`.uproject` 是源、`.sln` 是 UBT 生成的派生物，日常开 `.uproject`。**

---

## 四十四、伤害全链路 + 两套属性回调

> 本章把「一次火球从按键到落血」完整串一遍，并回答三个最容易混的问题：  
> ① `SetByCaller` 和 `EffectContext` 谁管什么；② `ExecCalc` 什么时候被调用；  
> ③ `PostGameplayEffectExecute` 和 `PostAttributeChange` 有什么区别。

### 44.1 核心认知：伤害是「两段式」的

**「写配方」和「算伤害」是两个时间点，中间隔着火球的飞行时间。**

| 阶段      | 时刻        | 谁在跑                         | 干了什么                   |
| ------- | --------- | --------------------------- | ---------------------- |
| **写配方** | 技能激活时     | `SpawnProjectile`           | 造 Spec + 填伤害数字（**不算**） |
| 飞行      | 中间几秒      | `AMy_ProjectileActor`       | GAS 完全不参与              |
| **算伤害** | **火球撞到人** | `My_ExeCalc_Damage`         | 这才是计算                  |
| 落血      | 紧接着       | `PostGameplayEffectExecute` | 扣血 / 飘字 / 死亡           |

**类比**：`MakeOutgoingSpec` = 拿空白处方笺；`SetSetByCallerMagnitude` = 在处方上写「火焰 20」；  
火球 = 快递员；`ApplyGameplayEffectSpecToSelf` = 把处方交给药房；`ExecCalc` = **药房按处方配药**。


### 44.2 完整链路（16 步，含行号）

| #  | 时刻        | 位置                            | 关键代码                                         |
| -- | --------- | ----------------------------- | -------------------------------------------- |
| 1  | 按 1       | PlayerController → ASC        | `AbilityInputTagHeld` → `TryActivateAbility` |
| 2  | GA 激活     | `GA_FireBolt`（**蓝图**）         | `ActivateAbility`                            |
| 3  | 等鼠标       | WaitTargetData Task           | 异步                                           |
| 4  | 生成火球      | `My_AuraProjectileSpell.cpp`  | `SpawnProjectile`                            |
| 5  | **写配方**   | 同上 `:60`                      | `MakeOutgoingSpec` ← **不计算**                 |
| 6  | **填数字**   | 同上 `:65`                      | `SetSetByCallerMagnitude`                    |
| 7  | 交出 Spec   | 同上 `:67`                      | `Projectile->DamageEffectSpecHandle = ...`   |
| 8  | **火球飞行**  | `AMy_ProjectileActor`         | GAS 不参与                                      |
| 9  | 命中        | `My_ProjectileActor.cpp:44`   | `OnSphereOverlap`                            |
| 10 | **执行 GE** | 同上 `:73`                      | `ApplyGameplayEffectSpecToSelf`              |
| 11 | **算伤害**   | `My_ExeCalc_Damage.cpp:64`    | `Execute_Implementation`                     |
| 12 | 抓属性       | 同上 `:110-119`                 | `AttemptCalculateCapturedAttributeMagnitude` |
| 13 | **读回伤害**  | 同上 `:150`                     | `GetSetByCallerMagnitude`                    |
| 14 | 输出        | 同上 `:219`                     | `AddOutputModifier(IncomingDamage)`          |
| 15 | **扣血**    | `My_AuraAttributeSet.cpp:126` | `PostGameplayEffectExecute`                  |
| 16 | 飘字/死亡     | 同上 `:161 / :174`              | `Die()` / `ShowDamageText`                   |

> ⚠️ **`My_AuraFireBolt.cpp` 里只有两个描述函数**，`SpawnProjectile` 在 C++ 里**没有任何调用点**  
> —— 说明"生成火球"的逻辑在**蓝图 `GA_FireBolt`** 的 Event Graph 里。


### 44.3 ★ 两条数据通道（最容易混的地方）

|      | **SetByCaller**             | **EffectContext**                    |
| ---- | --------------------------- | ------------------------------------ |
| 方向   | **进去** ⬇                    | **出来** ⬆                             |
| 路径   | 技能 → Spec → ExecCalc        | ExecCalc → Context → 外部              |
| 写入时机 | **创建 Spec 时**（`:65`）        | **ExecCalc 执行中**（`:178 / :207`）      |
| 读出时机 | **ExecCalc 中**（`:150`）      | **GE 执行完之后**（`AttributeSet:172-173`） |
| 装什么  | `TMap<FGameplayTag, float>` | 你自定义的字段                              |
| 用途   | 把技能配好的数值**送进去算**            | 把算出来的结果**带出来**                       |

**一句话**：

```
SetByCaller  = 【进去】的通道   （技能 → 计算）
EffectContext = 【出来】的通道   （计算 → 结果使用方 / 客户端）
```

**为什么 Debuff 必须用 Context？** 因为"这次到底有没有触发 debuff"是 ExecCalc 执行时**随机**出来的  
（`ExecCalc_Damage.cpp:87` `FMath::RandRange(1,100) < 几率`）——创建 Spec 时根本不存在，SetByCaller 帮不上忙。

**为什么不能塞进属性里？** 因为 `IncomingDamage` 用完立刻被清零（`My_AuraAttributeSet.cpp:149` `SetIncomingDamage(0.f)`），装不住。


### 44.4 ★ ExecCalc 有**两个出口**（不是"所有东西都放 Context"）

|        | **出口 A：改属性**                                       | **出口 B：带元数据**                    |
| ------ | -------------------------------------------------- | -------------------------------- |
| API    | `OutExecutionOutput.AddOutputModifier(...)`        | 往 `Spec.GetContext()` 写字段        |
| 放什么    | **数值本身**                                           | **关于这次事件的描述**                    |
| 你的代码   | `My_ExeCalc_Damage.cpp:219-223` → `IncomingDamage` | `:178 / :207` → 暴击、格挡（将来 Debuff） |
| 谁读     | 引擎（GE 系统自动改属性）                                     | **你自己**                          |
| 为什么走这条 | 属性是 GE 系统的本职                                       | "是不是暴击"**没有对应属性**，装不住            |

```cpp
// 出口 A
OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
    UMy_AuraAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Additive, Damage));   // :219

// 出口 B
UMy_AuraAbilitySystemLibrary::SetIsCriticalHit(EffectContextHandle, bIsCritical);             // :207
```


### 44.5 自定义 EffectContext：为什么必须是 Struct、为什么单独一个文件

**它是什么**：跟着 GE 走的「随身包裹」。每次施法 `MakeEffectContext()` 造一个，  
跟着 Spec 走完「ExecCalc → GE 执行结束 → PostGameplayEffectExecute → 复制到客户端」。

**为什么必须是 USTRUCT**：

| 原因           | 说明                                                                 |
| ------------ | ------------------------------------------------------------------ |
| 基类就是 USTRUCT | `FGameplayEffectContext` 本身就是，你只能跟着                                |
| 网络复制         | 需要 `NetSerialize` + `TStructOpsTypeTraits<WithNetSerializer=true>` |
| 反射           | `GetScriptStruct()` 让引擎知道反序列化用哪个类型                                 |
| 会被复制多次       | 所以必须实现 `Duplicate()`（含 HitResult 深拷贝）                              |

**为什么单独一个文件（不放进 `My_AuraDamageGameplayAbility.h`）**：



```
        Ability（逻辑层）        My_AuraDamageGameplayAbility
              ↑ 应该向下依赖
        ExecCalc（计算层）        My_ExeCalc_Damage
              ↑
        AttributeSet（数据层）    My_AuraAttributeSet
              ↑
        Types（纯数据类型）  ← 放这里才对 ✅
```

- 它被 **Ability / ExecCalc / AttributeSet / Globals 四个层共享**
- 放进 GA 的头文件 → **数据层反过来依赖技能层**（层次颠倒）+ 拉进一堆 GAS 依赖
- **老实说这不是编译器硬性规定**：技术上可以在任何头文件里（类外面）声明 `USTRUCT`，共享同一个 `.generated.h`  
  —— 真正的原因是「分层」和「共享」，**不是 UHT 不允许**

**5 个使用触点**（少一个机制就不生效）：

| # | 位置                                                                                                     | 作用                                                     |
| - | ------------------------------------------------------------------------------------------------------ | ------------------------------------------------------ |
| 1 | `Config/DefaultGame.ini:8`<br />`+AbilitySystemGlobalsClassName="/Script/Aura.MyAbilitySystemGlobals"` | ★ **全局注册**                                             |
| 2 | `MyAbilitySystemGlobals.cpp:9`                                                                         | ★ **工厂**：`return new FMY_AuraGamePlayEffectContext();` |
| 3 | `My_AuraAbilityTypes.cpp`                                                                              | `NetSerialize` 实现                                      |
| 4 | `My_AuraAbilitySystemLibrary.cpp:139-169`                                                              | **收口**：`Get/Set` 辅助，内部 `static_cast`                   |
| 5 | `My_ExeCalc_Damage.cpp:178/207`（写）<br />`My_AuraAttributeSet.cpp:172-173`（读）                           | 写入端 / 读取端                                              |

**⚠️ `NetSerialize` 的位掩码坑**：

```cpp
if (bIsBlockedHit)  RepBits |= 1 << 7;
if (bIsCriticalHit) RepBits |= 1 << 8;
Ar.SerializeBits(&RepBits, 9);      // ★ 9 = 最大位号 + 1
```

**加字段必须同时改这个数字，否则新字段静默丢失、不报错。**  
（`FBitReader::SerializeBits` 是精确按位：`BitReader.h:74` `Pos += LengthBits`，不取整到字节）

> 🔍 顺手发现：教程的 `AuraAbilityTypes.cpp` 用了 **0~19 共 20 位**，但写的是 `SerializeBits(&RepBits, 19)`  
> —— bit 19（`RadialDamageOrigin`）在网络复制时会丢。以后抄这段记得「位数 = 最大位号 + 1」。


### 44.6 `FGameplayEffectModCallbackData Data` 里有什么

引擎定义得非常小（`GameplayEffectExtension.h:17-30`）：

```cpp
struct FGameplayEffectModCallbackData
{
    const struct FGameplayEffectSpec&       EffectSpec;      // ← ★ Context 装在这里面
    struct FGameplayModifierEvaluatedData&  EvaluatedData;   // 这次改哪个属性、改成什么
    class UAbilitySystemComponent&          Target;          // ★ 目标 ASC（现成的）
};
```

**所以**：`Data.EffectSpec.GetContext()` 就是"这一次 GE"的 Context。

**为什么很多 GE 都在调却不会串台？** 因为 `Data` 是引擎**为这一次执行现场构造**的（看那个构造函数），  
每个 `Data` 都牢牢绑着它自己那一个 Spec。

**`SetEffectProperty` 做的事 = 把 `Data` 里 3 个字段，补全成一个好用的 `Props`**：

| `Props` 字段            | 从哪来                                                         | 代码行        |
| --------------------- | ----------------------------------------------------------- | ---------- |
| `EffectContextHandle` | `Data.EffectSpec.GetContext()`                              | `:255`     |
| **`SourceASC`**       | **`Context.GetOriginalInstigatorAbilitySystemComponent()`** | `:256`     |
| `SourceAvatarActor`   | `SourceASC->AbilityActorInfo->AvatarActor`                  | `:260`     |
| `SourceController`    | `PlayerController`，空则用 `Pawn->GetController()` 兜底           | `:262-270` |
| `SourceCharacter`     | `Cast<ACharacter>(SourceController->GetPawn())`             | `:273`     |
| `TargetAvatarActor`   | `Data.Target.AbilityActorInfo->AvatarActor`                 | `:280`     |
| `TargetCharacter`     | `Cast<ACharacter>(TargetAvatarActor)`                       | `:283`     |
| **`TargetASC`**       | `Data.Target` **本身**                                        | `:284`     |
|                       |                                                             |            |

**★ 注意 Source / Target 的不对称**：

- **Target 是现成的** —— `PostGameplayEffectExecute` 本来就是 target 的 AttributeSet 在跑，"我是谁"当然知道
- **Source 要绕一圈** —— 只能从 Context 里翻 `GetOriginalInstigatorAbilitySystemComponent()`  
  （拿的是**原始发起者**的 ASC，玩家的 ASC 挂在 PlayerState 上，不是 AuraCharacter）


### 44.7 ★ `PostGameplayEffectExecute` 的真实触发条件

**不是「GE 执行完就一定调」，而是「有一个 Modifier 真的要写属性才调」。**

整个 GAS 插件里**只有一个调用点**（`GameplayEffect.cpp:2933`，在 `InternalExecuteMod` 里）：

```cpp
// GameplayEffect.cpp:2894
bool FActiveGameplayEffectsContainer::InternalExecuteMod(FGameplayEffectSpec& Spec, FGameplayModifierEvaluatedData& ModEvalData)
{
    UAttributeSet* AttributeSet = ... Owner->GetAttributeSubobject(AttributeSetClass);   // :2906

    if (AttributeSet)                                        // ★ 门槛 1：AttributeSet 必须存在
    {
        FGameplayEffectModCallbackData ExecuteData(Spec, ModEvalData, *Owner);   // ★ 构造 Data
        if (AttributeSet->PreGameplayEffectExecute(ExecuteData))                 // ★ 门槛 2：可以拒绝
        {
            ApplyModToAttribute(...);                                            // :2920 真正写值
            AttributeSet->PostGameplayEffectExecute(ExecuteData);                // :2933 ★★ 就是这里
        }
    }
    else
    {
        ABILITY_LOG(Log, TEXT("%s does not have attribute %s. Skipping modifier"), ...);   // :2954 不调用
    }
}
```

**它是「按 Modifier」调用的，不是「按 GE」**（`GameplayEffect.cpp:2140-2146`）：

```cpp
for (int32 ModIdx = 0; ModIdx < SpecToUse.Modifiers.Num(); ++ModIdx)     // 遍历所有 Modifier
{
    ModifierSuccessfullyExecuted |= InternalExecuteMod(SpecToUse, EvalData);   // 每个一次
}
```

| GE 配置                                 | 会调吗              | 原因                              |
| ------------------------------------- | ---------------- | ------------------------------- |
| Instant + **Modifiers**               | ✅ 每个 Modifier 一次 | 有东西要写                           |
| Instant + **ExecCalc 有输出**            | ✅                | `AddOutputModifier` 也算 Modifier |
| Instant + **ExecCalc 无输出**            | ❌                | 循环里没东西                          |
| Duration GE **刚被加上**                  | ❌                | 挂上去 ≠ 执行 Modifier               |
| Duration GE **周期到点**                  | ✅（若有 Modifier）   | `GameplayEffect.cpp:3506`       |
| Duration GE **过期移除**                  | ❌                | 移除不走 Modifier                   |
| **只加 GrantedTags 的 GE**               | ❌                | 没有 Modifier                     |
| **只播 GameplayCue 的 GE**               | ❌                | 没有 Modifier                     |
| `PreGameplayEffectExecute` 返回 `false` | ❌                | 这次修改被丢弃                         |
| 目标 ASC 上**没有这个 AttributeSet**         | ❌                | 打 log 跳过                        |

> ⚠️ **重要例子修正**：**冷却 GE 不会调用它！**  
> 冷却 GE（`GE_FireBolt_Cooldown`）是「**Tag 型 GE**」—— 只有一个 `GrantedTags`，**没有任何 Modifier**，  
> 它根本不碰属性。**这就是"Tag 型 GE"和"数值型 GE"的根本区别。**

**还有两条"改属性但不调用它"的路**（`AbilitySystemComponent.h:213-220` 注释明说）：

```cpp
/**
 *	This does not invoke Pre/PostGameplayEffectExecute calls on the attribute set.
 *	No GameplayEffectSpec is created or is applied!
 */
void ApplyModToAttribute(const FGameplayAttribute &Attribute, ...);
```

| API                                   | 会调 Post 吗       |
| ------------------------------------- | --------------- |
| `ApplyGameplayEffectSpecToSelf(Spec)` | ✅（走 Modifier 时） |
| `ASC->ApplyModToAttribute(...)`       | ❌ **明确不会**      |
| `ASC->ApplyModToAttributeUnsafe(...)` | ❌ 不会            |
| `ASC->SetNumericAttributeBase(...)`   | ❌ 不走这条通道        |


### 44.8 ★ `PostAttributeChange` vs `PostGameplayEffectExecute`

**一句话：一个是「属性层」，一个是「GE 层」。**

|               | `Pre/PostAttributeChange`                                | `Pre/PostGameplayEffectExecute`                |
| ------------- | -------------------------------------------------------- | ---------------------------------------------- |
| **层级**        | **属性层**（AttributeSet 自己的事）                               | **GE 层**（GameplayEffect 系统的事）                  |
| **谁触发**       | **任何**属性赋值                                               | **只有 GE Modifier** 写属性                         |
| **签名**        | `(Attribute, float& NewValue)` / `(Attribute, Old, New)` | `(const FGameplayEffectModCallbackData& Data)` |
| **知道是谁改的吗**   | ❌ **不知道**                                                | ✅ 知道（`Data.EffectSpec` 有完整上下文）                 |
| **能改值 / 拒绝吗** | ✅ Pre 能改值，不能拒                                            | ✅ Pre 能返回 `false` 拒绝                           |
| **典型用途**      | 钳制数值、**依赖属性联动**                                          | **伤害落血 / 飘字 / 死亡 / Debuff**                    |

#### 源码：属性层的唯一入口

```cpp
// AttributeSet.cpp:77 —— 整个 GAS 里只有 AbilitySystemComponent.cpp:342 调它
void FGameplayAttribute::SetNumericValueChecked(float& NewValue, class UAttributeSet* Dest) const
{
    OldValue = DataPtr->GetCurrentValue();
    Dest->PreAttributeChange(*this, NewValue);              // :100
    DataPtr->SetCurrentValue(NewValue);                     // 写内存
    Dest->PostAttributeChange(*this, OldValue, NewValue);   // :102
    MARK_PROPERTY_DIRTY(Dest, StructProperty);              // 标记网络脏 → 触发复制
}
```

而 `SetHealth(x)` 这个宏最终也走这里（`AttributeSet.h:438-446`）：

```cpp
#define GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
    FORCEINLINE void Set##PropertyName(float NewVal) \
    { \
        AbilityComp->SetNumericAttributeBase(Get##PropertyName##Attribute(), NewVal); \
    }
```

→ `SetHealth(50)` → `SetNumericAttributeBase` → `SetNumericAttribute_Internal`(:342) → `SetNumericValueChecked`  
→ **`PreAttributeChange` / `PostAttributeChange`** ✅

#### ★ GE 改属性时，**两套都会走**（洋葱式嵌套）

```
【GE Modifier 改属性】
├─ PreGameplayEffectExecute            GameplayEffect.cpp:2917   ← GE 层（可拒绝）
│   └─ ApplyModToAttribute                                     :2920
│        └─ SetNumericAttribute_Internal                       :2758
│             └─ SetNumericValueChecked
│                  ├─ PreAttributeChange        AttributeSet.cpp:100   ← 属性层（可改值）
│                  ├─ 写内存
│                  ├─ PostAttributeChange       AttributeSet.cpp:102   ← 属性层
│                  └─ MARK_PROPERTY_DIRTY（触发复制）
│   └─ PostGameplayEffectExecute        GameplayEffect.cpp:2933  ← GE 层
└─ 完成

【直接 SetHealth(x)】
SetHealth(x) → SetNumericAttributeBase → SetNumericValueChecked
     ├─ PreAttributeChange
     ├─ 写内存
     └─ PostAttributeChange
✗ 没有 Pre/PostGameplayEffectExecute！
```

> **结论**：`PostAttributeChange` 覆盖面**更大**（所有属性变化），  
> `PostGameplayEffectExecute` 覆盖面**更小**（只有 GE Modifier），但**信息更丰富**。

#### 为什么"升级补满血"必须放 `PostAttributeChange`

你的代码（`My_AuraAttributeSet.cpp:110-121`、`:199-202`）：

```cpp
// PostGameplayEffectExecute 里（处理 IncomingXP）
bTopOffHealthOnLevelUp = true;    // ★ 只置标记，不动血

// PostAttributeChange 里
if (bTopOffHealthOnLevelUp && Attribute == GetMaxHealthAttribute())
{
    SetHealth(GetMaxHealth());     // ★ 此刻才是新 Max
    bTopOffHealthOnLevelUp = false;
}
```

时序：

```
升级（GE 执行 IncomingXP）
   ├─ 加属性点、技能点
   ├─ 标记 bTopOffHealthOnLevelUp = true
   └─ 想在这里 SetHealth(GetMaxHealth())
         ⚠️ 读到的是【旧 Max】—— MaxHealth 的 MMC 聚合器还没重算
   ▼ GE 执行结束
   MMC 重新计算 MaxHealth（因为 Strength 变了）
         └─ SetNumericAttribute_Internal(MaxHealth, 新值)
               └─ ★ PostAttributeChange(MaxHealth, 旧, 新)   ← 只有这里抓得到
                     └─ 此刻 GetMaxHealth() = 新 Max ✅
```

> **核心原因：MMC 刷新走的是「属性层」通道，不是「GE 层」。**  
> 所以 `PostGameplayEffectExecute` 里抓不到 MMC 的刷新结果 —— **只能在 `PostAttributeChange` 里抓。**

#### 决策表：该放哪个

| 你想做的事                    | 放哪                                                       |
| ------------------------ | -------------------------------------------------------- |
| 钳制数值（血量不超过上限）            | **`PreAttributeChange`**（能改值，任何来源都拦得住）                   |
| Max 变了 → Current 跟着调     | `PreAttributeChange`（教程做法）/ `PostAttributeChange`        |
| 处理伤害（落血 / 死亡 / 飘字）       | **`PostGameplayEffectExecute`**（需要来源信息）                  |
| 读 ExecCalc 写的 Context 字段 | **`PostGameplayEffectExecute`**（只有这里有 `Data.EffectSpec`） |
| 升级后补满血（依赖 MMC 刷新）        | **`PostAttributeChange`**                                |
| 给 UI 推数据                 | **`GetGameplayAttributeValueChangeDelegate`**（第三条通道）     |

#### 附：`PreAttributeChange` 里的重入

```cpp
// My_AuraAttributeSet.cpp:100-103
if (Attribute == GetMaxHealthAttribute())
{
    SetHealth(FMath::Min(GetHealth(), NewValue));   // ← 在 Pre 里又 Set 另一个属性
}
```

会造成重入（`PreAttributeChange(MaxHealth)` 还没结束时，`Health` 已经被改了），  
**不会无限递归**（`Health` 的 Pre 不碰 `MaxHealth`），教程也这么做 —— 但记住有这回事。

### 44.9 本章一句话总结

**伤害是两段式的：「写配方」（技能激活）和「算伤害」（火球撞到人）隔着几秒，`ExecCalc` 只在后一段被调用。**

**ExecCalc 有两条出口：数值走 `AddOutputModifier`（改属性），描述数据走 `EffectContext`（带出来）。  
`SetByCaller` 是「进去」的通道，`EffectContext` 是「出来」的通道 —— 方向相反，别混。**

**`PostGameplayEffectExecute` 不是「GE 执行完就调」，而是「有 Modifier 真的写属性才调」——  
所以冷却 GE（纯 Tag 型）永远走不到它。**

**`PostAttributeChange` 是属性层的门卫（任何写入都过），`PostGameplayEffectExecute` 是 GE 层的门卫（只有 GE 引发，但带完整上下文）。  
GE 改属性时两套按「GE 层 → 属性层 → 写 → 属性层 → GE 层」嵌套执行。**

---

## 四十五、GA 数据传输三阶段：Params → Spec → Context

> 本章是「一次伤害」的**数据流总纲**：三个阶段、三个载体、各自归谁。  
> 触发条件、两套回调的细节见第 44 章。


### 45.1 ★ 三阶段总览（本章核心）

```
【阶段①  参数】GA 侧
    FMy_DamageEffectParams
      ├─ 谁产出：GA 的 MakeDamageEffectParamsFromClassDefaults()
      ├─ 存哪：   投射物的 UPROPERTY 成员（跨越飞行时间）
      └─ 方向：   进 ⬇
              │
              ▼  命中时
【阶段②  载体】Spec
    UAuraAbilitySystemLibrary::ApplyDamageEffect(Params)
      ├─ MakeEffectContext()                    → 造 Context
      ├─ MakeOutgoingSpec(GE类, 等级, Context)   → 造 Spec
      ├─ AssignTagSetByCallerMagnitude × N       → ★ 参数写进 Spec
      └─ TargetASC->ApplyGameplayEffectSpecToSelf(Spec)
              │
              ▼  GE 执行
【阶段③  结果】Context
    ExecCalc 读 SetByCaller → 算 → 写 Context
      └─ 方向：出 ⬆（其实双向）
              │
              ▼  GE 执行完
    PostGameplayEffectExecute 读 Context → 落血 / 飘字 / 死亡 / 造 DOT
```

| 阶段 | 载体                                  | 谁产出                | 谁消费                               | 时机          | 方向      | 要复制吗     |
| -- | ----------------------------------- | ------------------ | --------------------------------- | ----------- | ------- | -------- |
| ①  | **`FMy_DamageEffectParams`**        | GA                 | `ApplyDamageEffect`               | 放技能 → 命中    | **进** ⬇ | ❌ 不需要    |
| ②  | **`FGameplayEffectSpec`**           | `MakeOutgoingSpec` | `ExecCalc` / 引擎                   | 命中 → GE 执行  | **运输**  | 跟着 GE    |
| ③  | **`FMY_AuraGamePlayEffectContext`** | `ExecCalc`         | `PostGameplayEffectExecute` / 客户端 | GE 执行中 → 之后 | **出** ⬆ | ✅ **必须** |

> **一句话记**：**Params 装料 → Spec 运输 → Context 回执。**


### 45.2 阶段一：Params —— GA 侧的"参数清单"

```cpp
USTRUCT(BlueprintType)
struct FMy_DamageEffectParams
{
    UPROPERTY() TObjectPtr<UObject>            WorldContextObject;          // 拿 World 用
    UPROPERTY() TSubclassOf<UGameplayEffect>   DamageGameplayEffectClass;   // 用哪个 GE
    UPROPERTY() TObjectPtr<UAbilitySystemComponent> SourceASC;             // 谁打的
    UPROPERTY() TObjectPtr<UAbilitySystemComponent> TargetASC;             // 打谁（命中时才填！）
    UPROPERTY() float        BaseDamage;
    UPROPERTY() float        AbilityLevel;
    UPROPERTY() FGameplayTag DamageType;
    UPROPERTY() float        DebuffChance / DebuffDamage / DebuffFrequency / DebuffDuration;
};
```

**它的 4 个作用**：

| # | 作用                    | 说明                                                                         |
| - | --------------------- | -------------------------------------------------------------------------- |
| 1 | **参数打包**              | 10+ 个参数 → 1 个，调用点可读、加字段不动签名                                                |
| 2 | **跨层跨时间传递**           | GA 填 → 存投射物 → 命中时消费                                                        |
| 3 | **蓝图可用**              | `USTRUCT(BlueprintType)` + `UPROPERTY` → Make/Break；`UPARAM(ref)` → 蓝图能原地改 |
| 4 | ★ **把"造 Spec"推迟到命中时** | 见下                                                                         |

#### ★ 第 4 点才是它存在的真正理由

|            | **旧做法（存 Spec）**             | **新做法（存 Params）**        |
| ---------- | --------------------------- | ------------------------ |
| 造 Spec 的时机 | **生成火球时**                   | **命中时**                  |
| 投射物存什么     | `FGameplayEffectSpecHandle` | `FMy_DamageEffectParams` |
| 命中时的信息     | ❌ **拿不到**（出发时就定死了）          | ✅ 能拿到                    |

**哪些参数必须"命中时"才知道**：

| 参数         | 为什么             |
| ---------- | --------------- |
| **径向伤害原点** | 爆炸中心 = **命中点**  |
| **击退方向**   | = `命中点 − 施法者位置` |
| **死亡冲量**   | 同上              |

> **所以 `TargetASC` 在 `SpawnProjectile` 里传 `nullptr` 是对的** —— 出发时根本不知道打谁：
>
> ```cpp
> Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults(nullptr);   // 出发时
> // ...
> DamageEffectParams.TargetASC = TargetASC;      // 命中时才填（My_ProjectileActor.cpp）
> ```


### 45.3 阶段二：Spec —— 载体（`ApplyDamageEffect` 六步）

```cpp
FGameplayEffectContextHandle UMy_AuraAbilitySystemLibrary::ApplyDamageEffect(const FMy_DamageEffectParams& Params)
{
    const AActor* SourceAvatarActor = Params.SourceASC->GetAvatarActor();                          // ① 拿 Avatar
    const FMy_AuraGameplayTags GameplayTags = FMy_AuraGameplayTags::GetInstance();

    FGameplayEffectContextHandle EffectContextHandle = Params.SourceASC->MakeEffectContext();      // ② 造 Context
    EffectContextHandle.AddSourceObject(SourceAvatarActor);

    FGameplayEffectSpecHandle EffectSpecHandle =                                                   // ③ 造 Spec
        Params.SourceASC->MakeOutgoingSpec(Params.DamageGameplayEffectClass, Params.AbilityLevel, EffectContextHandle);

    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, Params.DamageType,        Params.BaseDamage);      // ④ ★ 写 SetByCaller
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Chance,    Params.DebuffChance);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Damage,    Params.DebuffDamage);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Duration,  Params.DebuffDuration);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Frequency, Params.DebuffFrequency);

    Params.TargetASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data);                        // ⑤ ★ 应用 Spec
    return EffectContextHandle;                                                                     // ⑥ 返回 Context
}
```

#### ⚠️ 两个最容易错的地方（本项目实际踩过）

**坑 1：用错 API —— `ApplyGameplayEffectToSelf` vs `ApplyGameplayEffectSpecToSelf`**

```cpp
// AbilitySystemComponent.h:755
FActiveGameplayEffectHandle ApplyGameplayEffectToSelf(
    const UGameplayEffect* GameplayEffect,              // ← 要 GE 的【类默认对象】
    float Level,
    const FGameplayEffectContextHandle& EffectContext,
    FPredictionKey PredictionKey = FPredictionKey());

// AbilitySystemComponent.h:320
virtual FActiveGameplayEffectHandle ApplyGameplayEffectSpecToSelf(
    const FGameplayEffectSpec& GameplayEffect);          // ← 这个才是要 Spec
```

|       | `ApplyGameplayEffectToSelf`    | `ApplyGameplayEffectSpecToSelf` |
| ----- | ------------------------------ | ------------------------------- |
| 参数    | GE 默认对象 + Level + Context      | **已造好的 Spec**                   |
| 内部行为  | 它自己**再造一遍** `MakeOutgoingSpec` | 直接用你给的 Spec                     |
| 什么时候用 | 你**没有** Spec                   | **你已经有 Spec** ← ★ 你的情况          |

> **写错不只是编译不过** —— 就算能编过，也等于**把刚造的 Spec 扔掉重造，SetByCaller 全丢**。

**坑 2：漏掉整段 `AssignTagSetByCallerMagnitude`**

漏了会怎样（整条链推下来）：

```
Spec 里没有 SetByCaller 数据
   ↓
ExecCalc：Spec.GetSetByCallerMagnitude(Pair.Key, false, 0.f) → 全部返回 0
   ↓
for (DamageToResistance) { Damage += 0 * ... } → Damage 永远是 0
   ↓
IncomingDamage = 0
   ↓
PostGameplayEffectExecute 里 if (LocalIncomingDamage > 0.f) → 【不成立】
   ↓
❌ 不扣血、不飘字、不死亡 —— 而且不报错
```

> **这就是 `Params` 存在的意义**：它就是为了给这一步供料。  
> **没有 SetByCaller，`Params.BaseDamage` 和 4 个 Debuff 参数全是废数据。**

#### 阶段② 的三条要点

| 要点                                        | 说明                                                             |
| ----------------------------------------- | -------------------------------------------------------------- |
| **Spec 不是计算者**                            | 它只负责**运输**（运 SetByCaller + 运 Context），真正算的是挂在 GE 上的 `ExecCalc` |
| **float 走 SetByCaller，非 float 走 Context** | `FVector`/`bool`/自定义类型塞不进 `TMap<Tag,float>`，只能进 Context        |
| **这里是"造 Context"的地方**                     | 而且**输入型**字段（击退/径向）也在这里写进 Context                               |

### 45.4 阶段三：Context —— 结果回传

（机制细节见 **44.5 / 44.7 / 44.8**，这里只放归属）

|            | 内容                                                                |
| ---------- | ----------------------------------------------------------------- |
| **谁写**     | `ExecCalc`（暴击 / 格挡 / Debuff）+ `ApplyDamageEffect`（击退 / 径向 —— 输入型） |
| **谁读**     | `PostGameplayEffectExecute`（落血/飘字/死亡/造 DOT）、客户端（特效）               |
| **为什么要复制** | 服务器算的暴击、Debuff 结果，客户端也要用来显示                                       |
| **为什么双向**  | 击退方向是"进"（给 ExecCalc 算），暴击是"出"（给 AttributeSet 用）                   |

> **`Params` 只进不出 → 不需要复制、没有 `NetSerialize`。**  
> **`Context` 双向 → 必须 `Duplicate` + 必须 `NetSerialize`。**

### 45.5 本章一句话总结

**一次伤害的数据流是「三阶段、三载体」：**

**① `FMy_DamageEffectParams`（GA 装料，进）→ ② `FGameplayEffectSpec`（运输，含 SetByCaller + Context）→ ③ `FMY_AuraGamePlayEffectContext`（回执，出）**

**Params 的真正价值是「把造 Spec 推迟到命中那一刻」—— 这样击退方向、径向原点这些命中时才知道的信息才拿得到。**

**两个最容易错的地方：`ApplyGameplayEffectSpecToSelf` 别写成 `ApplyGameplayEffectToSelf`；`AssignTagSetByCallerMagnitude` 一行都别漏（漏了不报错，只是伤害永远是 0）。**

---

## 四十六、ASC 的身份：AbilityActorInfo 与双端初始化


### 46.1 `GetAbilitySystemComponentFromActorInfo()` 的原理

它没有魔法 —— 就是读一个被**注入**进来的字段：

```cpp
// GameplayAbility.cpp:1053
UAbilitySystemComponent* UGameplayAbility::GetAbilitySystemComponentFromActorInfo() const
{
    if (!ensure(CurrentActorInfo)) { return nullptr; }
    return CurrentActorInfo->AbilitySystemComponent.Get();     // :1059
}
```

**三份信息拼起来**：

| # | 信息                | 谁给的                             | 什么时候                       |
| - | ----------------- | ------------------------------- | -------------------------- |
| ① | "在哪个 ASC 上调的"     | **隐式的 `this`**                  | 调 `TryActivateAbility` 那一刻 |
| ② | "这个 ASC 的宿主/化身是谁" | **`InitAbilityActorInfo(...)`** | 角色初始化时（你写的）                |
| ③ | "这次激活的上下文"        | 引擎**注入**给技能实例                   | `CallActivateAbility` 内部   |

**注入链（`GameplayAbility.cpp`）**：

```
CallActivateAbility(Handle, ActorInfo, ...)          :828
   ├─ PreActivate(...)                               :830  ★ 先注入
   │     └─ SetCurrentInfo(...)                      :789
   │           └─ SetCurrentActorInfo(...)           :1887
   │                 └─ CurrentActorInfo = ActorInfo;// :1872 ★★ 关键赋值
   └─ ActivateAbility(...)                           :831  ← 你的代码从这里开始
```

> **顺序很重要**：`PreActivate`（注入）在 `ActivateAbility`（你的代码）**之前** ——  
> 所以你在 `ActivateAbility` 里一调就能拿到值。

**⚠️ 坑：`NonInstanced` 技能拿不到**

```cpp
// GameplayAbility.cpp:1868
void UGameplayAbility::SetCurrentActorInfo(...) const
{
    if (IsInstantiated())          // ★ 只有实例化的技能才赋值
    {
        CurrentActorInfo = ActorInfo;
        CurrentSpecHandle = Handle;
    }
}
```

| InstancingPolicy        | 能用 `GetAbilitySystemComponentFromActorInfo()` 吗      |
| ----------------------- | ---------------------------------------------------- |
| `NonInstanced`          | ❌ **不能** —— `CurrentActorInfo` 一直是 null，`ensure` 会失败 |
| `InstancedPerActor`     | ✅ 能用                                                 |
| `InstancedPerExecution` | ✅ 能用                                                 |


### 46.2 玩家 ASC 的挂载：PlayerState 创建 + Character 缓存 + 接口

**三个角色**：

| 谁                     | 有什么                                                                       | 语义           |
| --------------------- | ------------------------------------------------------------------------- | ------------ |
| `AMy_AuraPlayerState` | `CreateDefaultSubobject<UMy_AuraAbilitySystemComponent>(...)`             | ASC **住在这里** |
| `AAura_Character`     | `UPROPERTY() TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;` | **只是指针缓存**   |
| `AMyCharacter_Base`   | 实现 `IAbilitySystemInterface::GetAbilitySystemComponent()`                 | 把缓存暴露出去      |

**链路**：

```
① AMy_AuraPlayerState 构造函数（My_AuraPlayerState.cpp:13-16）  ← 创建组件
        │
② AAura_Character::My_InitAbilityActorInfo()（Aura_Character.cpp:166）
        ├─ :171  ASC->InitAbilityActorInfo(AuraPlayerState, this)     ← 告诉 ASC 谁是 Owner/Avatar
        ├─ :178  AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();  ★ 拷指针
        └─ :179  AttributeSet           = AuraPlayerState->GetAttributeSet();
        │
③ 使用
        Character->GetAbilitySystemComponent()                        → 缓存指针
        UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(X)  → 走接口，通用
        PlayerState->GetAbilitySystemComponent()                      → 真组件
        ↑ 三者返回【同一个对象】
```

**为什么要实现接口**：引擎的通用机制靠它 ——

```cpp
// My_ProjectileActor.cpp 命中时
UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor)
// 内部：Cast<IAbilitySystemInterface>(Actor)->GetAbilitySystemComponent()
```

> **火球不需要知道打中的是玩家还是敌人、ASC 挂在谁身上** —— 只要对方实现了接口就能拿到。  
> 这就是"接口 = 通用契约"（同第 27 章的思路）。


### 46.3 为什么两端各初始化一次

```cpp
// Aura_Character.cpp:47
void AAura_Character::PossessedBy(AController* NewController)  // ★ 服务器专属
{
    Super::PossessedBy(NewController);
    My_InitAbilityActorInfo();     // ← 服务器
    AddCharacterAbilities();       // ← 只有服务器（GiveAbility 必须服务器调）
}

// Aura_Character.cpp:58
void AAura_Character::OnRep_PlayerState()                      // ★ 客户端专属
{
    Super::OnRep_PlayerState();
    My_InitAbilityActorInfo();     // ← 客户端
}
```

#### 为什么 `PossessedBy` 只在服务器

```cpp
// Controller.cpp:304-314
void AController::Possess(APawn* InPawn)
{
    if (!bCanPossessWithoutAuthority && !HasAuthority())      // ★ 权限门禁
    {
        UE_LOG(LogController, Warning,
            TEXT("Trying to possess %s without network authority! Request will be ignored."), ...);
        return;                                               // ★ 客户端直接 return
    }
    ...
    OnPossess(InPawn);                                        // :326
}

// Controller.cpp:361  →  InPawn->PossessedBy(this)
```

**客户端走的是完全另一条线**：

```cpp
// PlayerController.cpp:763  ★ _Implementation = RPC
void APlayerController::ClientRestart_Implementation(APawn* NewPawn)
{
    SetPawn(NewPawn);                      // :770
    AcknowledgePossession(GetPawn());      // :788
    // ★ 这条路上【没有】PossessedBy
}
// :868 AcknowledgePossession → :877 ServerAcknowledgePossession（RPC 回服务器）
```

|                  | 服务器                                               | 客户端                                                        |
| ---------------- | ------------------------------------------------- | ---------------------------------------------------------- |
| 触发链              | `Possess` → `OnPossess` → **`Pawn->PossessedBy`** | `ClientRestart`(RPC) → `SetPawn` → `AcknowledgePossession` |
| 会调 `PossessedBy` | ✅                                                 | ❌                                                          |
| PlayerState 就绪   | ✅                                                 | ❌ **还没**（靠复制）                                              |
| 用什么钩子            | `PossessedBy`                                     | **`OnRep_PlayerState`**                                    |

#### 为什么客户端必须等 `OnRep_PlayerState`

```cpp
// Pawn.h:158
UPROPERTY(replicatedUsing=OnRep_PlayerState, ...)
TObjectPtr<APlayerState> PlayerState;      // ★ 这是【复制属性】
```

**`Pawn->PlayerState` 是网络复制过来的**，所以：

```
客户端 Possess 那一刻
   └─ GetPlayerState<AMy_AuraPlayerState>() → ❌ nullptr

（几帧后 PlayerState 复制到位）
   └─ 引擎自动调 OnRep_PlayerState() → ✅ 这时才能拿到
```

而 `My_InitAbilityActorInfo` 里有：

```cpp
AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
check(AuraPlayerState);        // ⚠️ null 就直接崩
```

> **服务器不需要 `OnRep_PlayerState`**（PlayerState 是本地创建的，不走复制 → 不触发）。  
> **两个函数互补，不是重复。**


### 46.4 Owner vs Avatar（及敌人为什么不同）

**玩家**：

```cpp
AuraPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(AuraPlayerState, this);
//                                                                  ↑ OwnerActor    ↑ AvatarActor
```

| 角色              | 是谁                    | 为什么                                                  |
| --------------- | --------------------- | ---------------------------------------------------- |
| **OwnerActor**  | `AMy_AuraPlayerState` | ASC 挂载处，**GAS 数据在这** —— PlayerState 重生/切关卡不销毁，数据才保得住 |
| **AvatarActor** | `AAura_Character`     | 场景里代表玩家，位置/Socket/动画都靠它                              |

| 函数                                         | 返回                  |
| ------------------------------------------ | ------------------- |
| `GetAbilitySystemComponentFromActorInfo()` | PlayerState 上的 ASC  |
| `GetAvatarActorFromActorInfo()`            | **Aura_Character**  |
| `GetOwningActorFromActorInfo()`            | **AuraPlayerState** |

> **这解释了 `SetEffectProperty` 里的"不对称"**（44.6）：  
> 玩家的 Owner ≠ Avatar，所以 `SourceASC` 要从 Context 里翻 `GetOriginalInstigatorAbilitySystemComponent()`。

**敌人**：

```cpp
// Enemy_Characte.cpp:160
AbilitySystemComponent->InitAbilityActorInfo(this, this);   // Owner == Avatar == 自己
```

|                        | 玩家                         | 敌人                 |
| ---------------------- | -------------------------- | ------------------ |
| ASC 创建在哪               | **PlayerState 构造函数**       | **Character 构造函数** |
| `InitAbilityActorInfo` | `(PlayerState, Character)` | `(this, this)`     |
| Character 的 ASC 成员     | **拷贝来的指针**                 | **就是组件本身**         |

> **同一套接口、同一套调用方式，底层挂载方式完全不同** —— 这正是 `IAbilitySystemInterface` 的价值。

### 46.5 本章一句话总结

**UE 能识别"谁释放的技能"，靠的是三份信息拼起来：① `TryActivateAbility` 隐式的 `this`；② 你写的 `InitAbilityActorInfo(Owner, Avatar)`；③ 激活时引擎把 ActorInfo 指针注入技能实例（`PreActivate` → `CurrentActorInfo = ActorInfo`）。**

**`GetAbilitySystemComponentFromActorInfo()` 只是读第 ③ 步那个字段 —— 它的语义是「当前这次激活挂在哪个 ASC 上」，不是静态的"技能拥有者"。**

**玩家的 ASC 住在 PlayerState，Character 只是缓存指针并用 `IAbilitySystemInterface` 暴露出去；  
初始化必须分两端：服务器靠 `PossessedBy`（客户端根本不调它），客户端靠 `OnRep_PlayerState`（因为 `Pawn->PlayerState` 是复制属性，早调会 `check` 崩）。**

---

## 四十七、Debuff 功能完整实现：动态 GE + Context 三段接力

### 47.1 完整链路（一图看懂）

```
【ExecCalc】My_DetermineDebuff
   读 SetByCaller（几率/伤害/时长/频率）→ 掷骰 → 写 Context
        │
        │  ① SetByCaller 是【进去】的通道   ② Context 是【出来】的通道
        ▼
【Context】NetSerialize（bit 9~13，SerializeBits = 14）
        │
        ▼
【AttributeSet】PostGameplayEffectExecute
   └─ if (IsSuccessfulDebuff(Context)) → Debuff(Props)
         ├─ 从 Context 读回 4 个参数
         ├─ NewObject<UGameplayEffect> 现场造一个 GE
         └─ ApplyGameplayEffectSpecToSelf → DOT 周期性掉血
                │
                ▼  每次 tick
           IncomingDamage 改变 → PostGameplayEffectExecute
                → 飘字 / 死亡判定 / HitReact 全部自动复用 ✅
```

**关键设计**：Debuff 的 Modifier **指向 `IncomingDamage`** —— 于是 DOT 的伤害走的是**和即时伤害完全同一条管道**，  
飘字、死亡、受击动画一行都不用重写。


### 47.2 `Debuff()` 六步（`My_AuraAttributeSet.cpp`）

```cpp
void UMy_AuraAttributeSet::Debuff(const FMy_EffectProperties& Props)
{
    const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();

    // ① 从【旧】Context（伤害 GE 的那个）读 ExecCalc 算好的参数
    const FGameplayTag DamageType = UMy_AuraAbilitySystemLibrary::GetDamageType(Props.EffectContextHandle);
    const float DebuffDamage      = UMy_AuraAbilitySystemLibrary::GetDebuffDamage(Props.EffectContextHandle);
    const float DebuffDuration    = UMy_AuraAbilitySystemLibrary::GetDebuffDuration(Props.EffectContextHandle);
    const float DebuffFrequency   = UMy_AuraAbilitySystemLibrary::GetDebuffFrequency(Props.EffectContextHandle);

    // ② 运行时造 GE（没有资产可用，见 47.4 / 47.5）
    const FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"), *DamageType.ToString());
    UGameplayEffect* Effect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));

    // ③ 填 GE 的"周期三件套"
    Effect->DurationPolicy    = EGameplayEffectDurationType::HasDuration;  // ★ 不设默认是 Instant，周期全废
    Effect->Period            = DebuffFrequency;
    Effect->DurationMagnitude = FScalableFloat(DebuffDuration);            // ★ 不能直接赋 float
    Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.DamageToDebuff[DamageType]);  // = Granted Tags
    Effect->bExecutePeriodicEffectOnApplication = false;                   // ★ 见 47.6 坑 1

    // ④ Modifier 指向 IncomingDamage —— 复用整套伤害管道
    FGameplayModifierInfo ModifierInfo;
    ModifierInfo.Attribute         = UMy_AuraAttributeSet::GetIncomingDamageAttribute();
    ModifierInfo.ModifierOp        = EGameplayModOp::Additive;
    ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
    Effect->Modifiers.Add(ModifierInfo);

    // ⑤ 造 Context（必需）+ Spec（★ 用栈对象，别 new）
    FGameplayEffectContextHandle Context = Props.SourceASC->MakeEffectContext();
    Context.AddSourceObject(Props.SourceAvatarActor);

    // ⑥ 应用
    FGameplayEffectSpec Spec(Effect, Context, 1.f);
    Props.TargetASC->ApplyGameplayEffectSpecToSelf(Spec);
}
```


### 47.3 `InheritableOwnedTagsContainer` **就是**编辑器的 "Granted Tags"

```cpp
// GameplayEffect.h:2049-2051
/** These tags are applied to the actor I am applied to */
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Tags,
          meta=(DisplayName="GrantedTags", Categories="OwnedTagsCategory"))
//              ~~~~~~~~~~~~~~~~~~~~~~~~~~ ★ 编辑器显示名
FInheritedTagContainer InheritableOwnedTagsContainer;
```

**容易混的三个容器**（就挨在一起）：

| C++ 变量名                                  | 编辑器显示名                    | 注释原文                                                       | 含义           |
| ---------------------------------------- | ------------------------- | ---------------------------------------------------------- | ------------ |
| `InheritableGameplayEffectTags`          | GameplayEffectAssetTag    | *"tags the GE **has** and **DOES NOT** give to the actor"* | GE **自己**有   |
| **`InheritableOwnedTagsContainer`**      | **GrantedTags** ★         | *"applied **to the actor** I am applied to"*               | **给目标**      |
| `InheritableBlockedAbilityTagsContainer` | GrantedBlockedAbilityTags | —                                                          | 给目标加"封锁技能"标签 |

**验证**（`GameplayEffect.cpp:1233-1257`）：

```cpp
void FGameplayEffectSpec::GetAllGrantedTags(OUT FGameplayTagContainer& Container) const
{
	Container.AppendTags(DynamicGrantedTags);
	if (Def) { Container.AppendTags(Def->InheritableOwnedTagsContainer.CombinedTags); }   // ★ 就是它
}
void FGameplayEffectSpec::GetAllAssetTags(OUT FGameplayTagContainer& Container) const
{
	Container.AppendTags(GetDynamicAssetTags());
	if (Def) { Container.AppendTags(Def->InheritableGameplayEffectTags.CombinedTags); }   // ← 另一个
}
```

> **你其实早就在用它** —— 冷却异步任务里的 `Spec.GetAllGrantedTags(GrantedTags)` 读的就是这个容器，  
> 而 `GE_FireBolt_Cooldown` 那一栏是在**编辑器**里配的。
>
> **"编辑器配" 和 "C++ AddTag" 是同一个字段的两个入口** —— 区别只在于  
> **运行时用 `NewObject` 造的 GE 没有编辑器界面，只能代码填**。


### 47.4 `GetTransientPackage()` 是什么

```cpp
// UObjectGlobals.h:1642 —— ★ 它其实就是 NewObject 的默认 Outer
template< class T >
T* NewObject(UObject* Outer = (UObject*)GetTransientPackage())
```

```cpp
// Obj.cpp:4834-4835 —— 它是在哪创建的
GObjTransientPkg = NewObject<UPackage>(nullptr, TEXT("/Engine/Transient"), RF_Transient);
GObjTransientPkg->AddToRoot();
```

| 点                        | 含义                             |
| ------------------------ | ------------------------------ |
| 名字 = `/Engine/Transient` | 引擎启动时创建的特殊包                    |
| `RF_Transient`           | ★ **瞬态 → 永远不会被保存到磁盘（不进 .pak）** |
| `AddToRoot()`            | 常驻内存                           |

**为什么必须用它**：UObject 有严格的树状结构，每个对象都要挂在某个 Outer 下。选不同的 Outer：

| Outer                     | 结果                                       |
| ------------------------- | ---------------------------------------- |
| ✅ `GetTransientPackage()` | 不属于任何资产 → **不会被打包、不出现在 Content Browser** |
| ⚠️ `this`                 | 生命周期绑在身上，而且会被序列化进关卡/存档                   |
| ❌ 蓝图资产所在的包                | **会被当成那个资产的一部分 → 污染资产**                  |

> **类比**：Transient Package = **草稿纸**（写完就扔）；蓝图资产的包 = **正式书页**（会被出版社印进去）。


### 47.5 `Effect->DurationMagnitude = DebuffDuration;` 为什么编译不过

**因为它的类型不是 `float`**（`GameplayEffect.h:1970`）：

```cpp
FGameplayEffectModifierMagnitude DurationMagnitude;    // ★ 不是 float
```

**为什么设计成这么复杂** —— 它要支持 4 种取值模式（`:237-258` 的 4 个构造函数）：

| 模式                     | 类型                             | 含义                          |
| ---------------------- | ------------------------------ | --------------------------- |
| ScalableFloat          | `FScalableFloat`               | 常数 / 按等级查曲线                 |
| AttributeBased         | `FAttributeBasedFloat`         | 从属性推导                       |
| CustomCalculationClass | `FCustomCalculationBasedFloat` | 自定义 MMC                     |
| **SetByCaller**        | `FSetByCallerFloat`            | **从 Spec 的 SetByCaller 表读** |

**为什么不能隐式转**：

```cpp
FScalableFloat(float);                          // ScalableFloat.h:23（非 explicit）
FGameplayEffectModifierMagnitude(const FScalableFloat&);   // GameplayEffect.h:243
```

→ `float → FScalableFloat → FGameplayEffectModifierMagnitude` 需要**两次用户定义转换**，  
而 **C++ 标准规定一次隐式转换序列里最多只能有【一次】用户定义转换** → 编译错误。

**修法**（显式做掉第一次）：

```cpp
Effect->DurationMagnitude = FScalableFloat(DebuffDuration);
```

**★ 回到 `Period` 的硬限制**：

| 字段                              | 类型                                            | 支持 SetByCaller？                       |
| ------------------------------- | --------------------------------------------- | ------------------------------------- |
| `DurationMagnitude`             | `FGameplayEffectModifierMagnitude`            | ✅ 支持（`GameplayEffect.cpp:3186` 有专门分支） |
| `Modifiers[].ModifierMagnitude` | `FGameplayEffectModifierMagnitude`            | ✅ 支持                                  |
| **`Period`**                    | **`FScalableFloat`**（`GameplayEffect.h:1974`） | ❌ **不支持**（只有常数/曲线）                    |

→ **`DebuffFrequency` 必须写进 `Period`，传不进去** → **这就是"必须动态造 GE"的硬性原因**。


### 47.6 ★ 动态 GE 的三个坑（本项目实际踩过）

#### 坑 1：`bExecutePeriodicEffectOnApplication` 默认 `true` → 命中瞬间多飘一个数字

```cpp
// GameplayEffect.h:1976-1978
/** If true, the effect executes on application and then at every period interval.
 *  If false, no execution occurs until the first period elapses. */
bool bExecutePeriodicEffectOnApplication;      // 默认 true（GameplayEffect.cpp:60）
```

```cpp
// GameplayEffect.cpp:3231-3234 —— 引擎就是这么干的
if (AppliedEffectSpec.Def->bExecutePeriodicEffectOnApplication)
{
    TimerManager.SetTimerForNextTick(Delegate);      // ★ 下一帧立刻执行一次周期效果
}
```

**现象**：火球命中 → 飘【直伤 100】→ **下一帧**飘【灼烧 5】—— 肉眼看是"同时飘两个数字"。

**修法**：

```cpp
Effect->bExecutePeriodicEffectOnApplication = false;    // 等第一个 Period 过去才开始掉血
```

> **这是设计选择不是 bug**：`true` = "命中立刻烫一下"（很多 ARPG 的灼烧就这德行）；  
> `false` = "延迟发作"（中毒/腐蚀类）。**教程没设这一行**，所以它也是"立刻烫一下"。

#### 坑 2：`StackingType` / `StackLimitCount` 在动态 GE 上**不生效**

```cpp
Effect->StackingType = EGameplayEffectStackingType::AggregateBySource;   // 看起来有用
Effect->StackLimitCount = 1;                                             // 实际没用
```

**引擎判断堆叠靠 `Spec.Def` 的【指针相等】**（`GameplayEffect.cpp:2518-2538`）：

```cpp
FActiveGameplayEffect* FActiveGameplayEffectsContainer::FindStackableActiveGameplayEffect(const FGameplayEffectSpec& Spec)
{
    const UGameplayEffect* GEDef = Spec.Def;
    ...
    for (FActiveGameplayEffect& ActiveEffect : this)
    {
        // ★★ 要求是【同一个 GE 对象】
        if (ActiveEffect.Spec.Def == Spec.Def && (...)) { StackableGE = &ActiveEffect; break; }
    }
}
```

**而 `Debuff()` 每次 `NewObject<UGameplayEffect>` 都造一个全新对象** → `Def` 指针永远不同  
→ **堆叠匹配永远失败** → 连打两枪会有**两个独立的灼烧**。

#### 坑 3：`new FGameplayEffectSpec` 会泄漏

```cpp
// ❌ 教程的写法
if (FGameplayEffectSpec* MutableSpec = new FGameplayEffectSpec(Effect, EffectContext, 1.f))
{
    ...
    Props.TargetASC->ApplyGameplayEffectSpecToSelf(*MutableSpec);
}   // ← 从来没 delete

// ✅ 更安全：FGameplayEffectSpec 是值类型，Apply 内部会拷贝，栈对象就行
FGameplayEffectSpec Spec(Effect, Context, 1.f);
Props.TargetASC->ApplyGameplayEffectSpecToSelf(Spec);
```

`FGameplayEffectSpec` **不是 UObject**（不受 GC 管理）→ `new` 了不 `delete` 就是纯泄漏。

> **教程写 `new` 是为了拿到 Spec 去往 Context 里塞 `SetDamageType`** ——  
> 而那个 `SetDamageType` 目前**全项目没人读**（见 48 章），所以这笔代码纯属成本。

### 47.7 一句话总结

**Debuff 的实现是「Context 三段接力」的收尾：ExecCalc 算好 → Context 带出来 → AttributeSet 里动态造 GE 落地。**

**必须动态造 GE 的硬性原因**：`Period` 是 `FScalableFloat`（不支持 SetByCaller），而 `DebuffFrequency` 必须写进它。

**四个必填项**：`DurationPolicy = HasDuration`、`Period`、`DurationMagnitude`、`InheritableOwnedTagsContainer`（= Granted Tags）。  
**一个建议项**：`bExecutePeriodicEffectOnApplication = false`（否则命中瞬间多飘一个数字）。

---

## 四十八、GAS 语义澄清：Source/Target、IsDead 守卫、类型系统


### 48.1 ★ `ApplyGameplayEffectSpecToSelf` 的 Source / Target 是谁

**`ToSelf` 只决定 Target，Source 由 Context 决定。**

```cpp
// AbilitySystemComponent.cpp:409-417
FGameplayEffectContextHandle UAbilitySystemComponent::MakeEffectContext() const
{
	FGameplayEffectContextHandle Context = FGameplayEffectContextHandle(UAbilitySystemGlobals::Get().AllocGameplayEffectContext());
	// By default use the owner and avatar as the instigator and causer
	// ~~~~~~ ★ 引擎注释原话
	check(AbilityActorInfo.IsValid());
	Context.AddInstigator(AbilityActorInfo->OwnerActor.Get(), AbilityActorInfo->AvatarActor.Get());   // ★★
	return Context;
}
```

|            | 由谁决定                                 | 怎么决定                                                 |
| ---------- | ------------------------------------ | ---------------------------------------------------- |
| **Target** | `ApplyGameplayEffectSpecToSelf` 的调用者 | `this` = 你在哪个 ASC 上调                                 |
| **Source** | **Context**                          | `MakeEffectContext()` 用**调用它的那个 ASC** 的 Owner/Avatar |

**所以正确写法是"两个不同的 ASC 各管一头"**：

```cpp
Props.SourceASC->MakeEffectContext()               // → Source = 攻击者
Props.TargetASC->ApplyGameplayEffectSpecToSelf(Spec)   // → Target = 受害者
```

**⚠️ 两个都用 `TargetASC` 的话**：Context 的 Instigator 变成受害者 →  
ExecCalc 里 `DEFINE_ATTRIBUTE_CAPTUREDEF(..., CriticalHitChance, Source, ...)` 会去抓**被打的人的暴击率**  
→ **不报错，只是数值全错**。

**另**：`ApplyGameplayEffectSpecToTarget(Spec, TargetASC)` 和 `TargetASC->ToSelf(Spec)` **完全等价**  
（`AbilitySystemComponent.cpp:724` 就是一行转发）。


### 48.2 ★ 教程的 `IsDead` 守卫（我一开始读漏了）

`AuraAttributeSet.cpp:132-139`：

```cpp
void UAuraAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	FEffectProperties Props;
	SetEffectProperties(Data, Props);

	// ★★★ 就是这一行 —— 位置很讲究：在 SetEffects 之后、属性分流之前
	if(Props.TargetCharacter->Implements<UCombatInterface>() && ICombatInterface::Execute_IsDead(Props.TargetCharacter)) return;

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())   { ... }
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute()) { HandleIncomingDamage(Props); }
	...
}
```

**没有这一行会怎样**（本项目实际踩过）：

```
敌人死亡（bDead = true）
    ↓
Debuff 的 DOT tick → IncomingDamage 改变 → PostGameplayEffectExecute
    ↓
（没有守卫，继续往下）
    ↓
HandleIncomingDamage → NewHealth = 0 - 5 = -5 → bFatal = true（永远为真！）
    ↓
Die() + SendXPEvent() → IncomingXP += XPReward → 【一直升级】
```

**为什么 `bFatal` 永远为真**：血被 Clamp 到 0，再吃 5 点伤害就是 `-5`，`-5 <= 0` 依然成立。

**一行挡住四个副作用**：

| 副作用             | 有守卫后 |
| --------------- | ---- |
| 反复加 XP → 一直升级   | ✅ 停  |
| 反复 `Die()`      | ✅ 停  |
| 一直飘伤害数字         | ✅ 停  |
| 属性反复变 → 无意义网络复制 | ✅ 停  |

**本项目实现**（比教程多一个判空，更稳）：

```cpp
if (Props.TargetCharacter &&
    Props.TargetCharacter->Implements<UMy_CombatInterface>() &&
    IMy_CombatInterface::Execute_IsDead(Props.TargetCharacter))
{
    return;
}
```

> **教训**：读教程代码时，"守卫/早退"这类**一行就返回**的代码最容易看漏 ——  
> 而它们往往正是解决问题的关键。**上下文要整段读，别只读出错的那一段。**


### 48.3 `static_cast` vs `Cast<>`

|        | **`static_cast<T*>(Ptr)`** | **`Cast<T>(Ptr)`** |
| ------ | -------------------------- | ------------------ |
| 是什么    | **C++ 关键字**                | **UE 模板函数**        |
| 能用在什么上 | 任何类型                       | **只能 `UObject`**   |
| 运行时检查  | ❌ **无**                    | ✅ 有（反射 `IsA`）      |
| 类型不符   | 返回**看似有效实则错误**的指针 → UB     | 返回 **`nullptr`**   |
| 开销     | 0                          | 一次反射查找             |

**为什么这里的 Context 只能用 `static_cast`**：

```cpp
// GameplayEffectTypes.h:218-219
USTRUCT()                                          // ★★ USTRUCT，不是 UCLASS
struct GAMEPLAYABILITIES_API FGameplayEffectContext { ... };
```

**USTRUCT 没有 `IsA()`、没有 `UClass`** → `Cast<>` 用不了。

**更安全的 USTRUCT 版写法**（用 `GetScriptStruct()` 代替 `IsA()`）：

```cpp
const FGameplayEffectContext* Raw = EffectContextHandle.Get();
if (Raw && Raw->GetScriptStruct() == FMY_AuraGamePlayEffectContext::StaticStruct())
{
    return static_cast<const FMY_AuraGamePlayEffectContext*>(Raw)->IsBlockedHit();
}
```

> 教程和本项目都没加（因为 `MyAbilitySystemGlobals::AllocGameplayEffectContext()` 保证类型一定对）——  
> **知道有这条路就行**。


### 48.4 `EffectContext` 的 Get/Set 为什么收口到 Library

**关键点：`Handle.Get()` 返回的是【基类】指针**（`GameplayEffectTypes.h:499`）：

```cpp
FGameplayEffectContext* Get() { return IsValid() ? Data.Get() : nullptr; }   // ★ 基类！
```

**所以 `static_cast` 躲不掉** —— 就算字段改成 `public` 也一样。两条实际写法对比：

```cpp
// ① 直接访问（字段 public）
static_cast<FMY_AuraGamePlayEffectContext*>(Handle.Get())->DebuffDamage = 5.f;   // 78 字符

// ② 走 Library
UMy_AuraAbilitySystemLibrary::SetDebuffDamage(Handle, 5.f);                       // 58 字符 ✅ 更短
```

**而且引擎自己就是这么设计的**：`FGameplayEffectContext` 基类的字段也是 `protected`（`GameplayEffectTypes.h:389-400`），  
并提供 `GetInstigator()` 访问器，`Handle` 上还包了 `AddInstigator()` 转发（`:518`）。

**Library 的真正价值（3 条）**：

| # | 价值            | 说明                                                 |
| - | ------------- | -------------------------------------------------- |
| 1 | **判空收口**      | `Handle.Get()` 可能是 null，忘了判就崩；Library 里判一次，所有调用点安全 |
| 2 | **cast 只写一次** | 换 Context 类型只改一个文件，不用满项目找 `static_cast<长类型名>`      |
| 3 | **蓝图可用**      | ★ **蓝图无法 `static_cast` C++ 子类** —— 这条是硬限制          |

**结论**：直接访问**不会更省事**，只是把成本从"Library 写一次"挪到"每个调用点各写一次"。


### 48.5 "收口"是什么意思

> **把散落在多处的"同一件事"，集中到一个地方做。**

|       | 散口                                                                 | 收口                                                           |
| ----- | ------------------------------------------------------------------ | ------------------------------------------------------------ |
| 生活类比  | 公司 30 人每人兜里一把大门钥匙，换密码要挨个通知                                         | 门口设收发室，只改一个地方                                                |
| 本项目例子 | 每个文件各自 `static_cast<FMY_AuraGamePlayEffectContext*>(Handle.Get())` | `UMy_AuraAbilitySystemLibrary::SetDebuffDamage(Handle, 5.f)` |
| 成本    | **每次调用**都要付（cast + 判空）                                             | **一次性**（写 10 个小函数）                                           |
| 风险    | "有的地方改了、有的地方忘了"                                                    | 无                                                            |

**你项目里已经有很多"收口"**：

| 已存在的东西                             | 收口了什么                                |
| ---------------------------------- | ------------------------------------ |
| `IAbilitySystemInterface`          | "从任意 Actor 拿 ASC" → 火球不用知道打中的是玩家还是敌人 |
| `SetEffectProperty(Data, Props)`   | "从 Data 推导 Source/Target 完整信息"       |
| `ApplyDamageEffect(Params)`        | "用 Params 造 Spec 并应用"                |
| `BindAbilityAction(..., InputTag)` | "把按键和 Tag 绑在委托上"                     |
| Library 里那 10 个 Get/Set            | "怎么从 Handle 拿到我的 Context"            |

### 48.6 一句话总结

**`ToSelf` 只管 Target，Source 由 `MakeEffectContext()` 的调用者决定 —— 写错不报错，只是数值全错。**

**`PostGameplayEffectExecute` 开头的 `IsDead` 早退，一行挡住"死后还在处理 GE"引发的连锁问题（一直升级 / 反复 Die / 一直飘字）。**

**`FGameplayEffectContext` 是 USTRUCT → `Cast<>` 用不了 → 只能用 `static_cast`；而 `Handle.Get()` 返回基类指针，所以 cast 躲不掉 —— 这正是把 Get/Set 收口到 Library 的理由（判空 + 只写一次 + 蓝图可用）。**

---

## 四十九、状态型特效与委托生命周期

> 本章回答两个问题：**什么时候需要自定义 Niagara 组件**；**委托该用哪种绑定方式**。


### 49.1 ★ 三类特效：谁负责"结束"决定一切

| 类型               | 谁负责开始 | **谁负责结束**                     | 项目里的例子                                                                                  | 要自定义组件吗                                         |
| ---------------- | ----- | ----------------------------- | --------------------------------------------------------------------------------------- | ----------------------------------------------- |
| **① 一次性**        | 触发点代码 | **Niagara 自己**（Duration 到了就停） | 命中特效 `My_ProjectileActor.cpp:94`、点击提示 `AuraPlayerController.cpp:189`、FireBlast Cue、升级特效 | ❌ 直接 `SpawnSystemAtLocation` / `Activate(true)` |
| **② Actor 生命期型** | 触发点代码 | **Actor 自己**（销毁时一起走）          | （拖尾类，项目里目前没有）                                                                           | ❌ 挂上就行                                          |
| **③ 状态型**        | 状态出现  | ★ **必须有人盯着状态**                | **Burn / Stun Debuff**、**被动技能特效**                                                       | ✅ **必须自定义组件**                                   |

**铁证**：项目里**只有两个**自定义 Niagara 组件，而**两个都是状态型**：

- `UDebuffNiagaraComponent` —— 监听 **GameplayTag**
- `UPassiveNiagaraComponent` —— 监听装备状态

**它们结构几乎一样（这不是巧合）**：

|                  | `UDebuffNiagaraComponent`                  | `UPassiveNiagaraComponent`              |
| ---------------- | ------------------------------------------ | --------------------------------------- |
| 构造               | `bAutoActivate = false;`                   | 同                                       |
| `BeginPlay` 注册监听 | `RegisterGameplayTagEvent(DebuffTag, ...)` | `ActivatePassiveEffect.AddUObject(...)` |
| ASC 没就绪的兜底       | `GetOnASCRegisteredDelegate()`             | 同                                       |
| 状态变 → 亮/灭        | `DebuffTagChanged`                         | `OnPassiveActivate`                     |
| 额外判断             | `IsDead`（死了别亮）                             | `ActivateIfEquipped`（没装备别亮）             |

> **判断标准只有一条**：**这个特效有没有一个需要被关掉的「状态」？**


### 49.2 状态型难在哪：**开始容易，结束难**

Debuff 有 **5 条结束路径**：

| # | 怎么结束        | 手动版要写          | 组件版                             |
| - | ----------- | -------------- | ------------------------------- |
| 1 | Duration 到期 | `Deactivate()` | 自动（Tag 计数 1→0）                  |
| 2 | 被驱散         | `Deactivate()` | 自动                              |
| 3 | 被免疫         | 压根没 Activate   | 自动（Tag 一直 0）                    |
| 4 | **主人死亡**    | `Deactivate()` | ⚠️ **Tag 可能没变** → 需额外处理（见 49.4） |
| 5 | ASC 销毁      | —              | 组件跟角色一起销毁                       |

**手动版漏一个就是"残影"bug**；组件版只盯一个 Tag，**一个监听点覆盖大部分路径**。

**另一个本质差别：网络**

|      | 一次性特效                                                            | 状态型特效                           |
| ---- | ---------------------------------------------------------------- | ------------------------------- |
| 谁播   | 服务器用 `NetMulticast` RPC 广播<br />（如 `MulticastPlayImpactEffects`） | **每个端各自响应自己收到的 Tag**            |
| 为什么  | "碰撞"只发生在服务器                                                      | ★ **不需要额外 RPC** —— Tag 复制本身就是广播 |
| 数据通道 | RPC                                                              | **`GrantedTags`（会复制）**          |

> ⚠️ **关键**：`IncomingDamage` 是 Meta Attribute，**只在服务器变** →  
> 靠它驱动特效的话客户端永远看不到；而 **Tag 是复制的** → 客户端自动同步。


### 49.3 ★ `AddLambda` vs `AddWeakLambda`

|                  | **`AddLambda(L)`** | **`AddWeakLambda(O, L)`**        |
| ---------------- | ------------------ | -------------------------------- |
| 多存什么             | 只存 lambda          | lambda + **`TWeakObjectPtr<O>`** |
| 对象死了             | ❌ **照样执行** → 野指针   | ✅ **静默跳过**                       |
| 能 `RemoveAll(O)` | ❌ 没绑对象             | ✅                                |

**源码证据**（`DelegateInstancesImpl.h:846-855`）：

```cpp
private:
	// Context object - the validity of this object controls the validity of the lambda
	//                 ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ★ 引擎注释原话
	TWeakObjectPtr<UserClass> ContextObject;
	mutable typename TRemoveConst<FunctorType>::Type Functor;
```

```cpp
// :835-844
bool ExecuteIfSafe(ParamTypes... Params) const final
{
	if (ContextObject.IsValid()) { (void)this->Payload.ApplyAfter(Functor, Params...); return true; }
	return false;                                  // 死了 → 静默跳过
}
```

**为什么这里必须用**：组件订阅的是**角色的委托**，角色很可能比组件活得久；  
而 lambda 里 `[this]` 捕获的 `this` **不被 GC 追踪**（不是 UPROPERTY）→  
组件销毁后委托仍持有它 → 角色下次广播时执行 → 解引用已销毁的 `this`。

> **判断口诀**：**"这个委托会不会比我活得久？"** 会 → **必须 `AddWeakLambda`**。
>
> ⚠️ **教程自己两处不一致**：`PassiveNiagaraComponent.cpp:27` 用 `AddLambda`（不安全），  
> `DebuffNiagaraComponent.cpp:27` 用 `AddWeakLambda`（安全）→ **照后者写**。


### 49.4 ★ 死亡处理的两条路径（本项目实际实现）

```cpp
// 路径 A：Tag 变化时判 IsDead
void DebuffTagChanged(...)
{
	const bool bOwnerAlive = ... && !IMy_CombatInterface::Execute_IsDead(GetOwner());
	if (NewCount > 0 && bOwnerAlive) { Activate(); } else { Deactivate(); }
}

// 路径 B：订阅死亡委托
CombatInterface->GetOnDeath().AddDynamic(this, &UMy_DebuffNiagaraComponent::OnOwnerDeath);
void OnOwnerDeath(AActor*) { Deactivate(); }
```

|      | **路径 A**                                  | **路径 B**             |
| ---- | ----------------------------------------- | -------------------- |
| 触发时机 | **Tag 变化**时（加/减）                          | **死亡那一刻**            |
| 防的是  | 「死后**才**发生 Tag 变化」（延迟 GE 加 Tag / GE 到期移除） | ★ 「**死亡时 Tag 根本没变**」 |

**路径 A 单独不够**：

```
角色死亡 → Debuff GE 的 Duration 还有 3 秒 → Tag 还在
        → Tag 没变 → DebuffTagChanged 根本不会被调用
        → 特效留在尸体上 ❌
        → ★ 只有路径 B 能救
```

**两条都会调 `Deactivate()`**（死亡时一次、GE 到期时一次），但 **`Deactivate()` 幂等，无害**。

**★ 本项目写法比教程更好**：

|                   | 教程                                                                                                      | 本项目                                         |
| ----------------- | ------------------------------------------------------------------------------------------------------- | ------------------------------------------- |
| 路径 B              | `MulticastHandleDeath` 里**硬编码** `BurnDebuffComponent->Deactivate(); StunDebuffComponent->Deactivate();` | 角色只 `OnDeath.Broadcast(this)`，**组件自己订阅自己关** |
| 加第 3 个 Debuff 要改哪 | ❌ **必须改角色**                                                                                             | ✅ **完全不用改**                                 |
| 角色需要知道有哪些组件吗      | ✅ 需要                                                                                                    | ❌ 不需要                                       |

### 49.5 "ASC 就绪"委托：为什么需要、为什么必须过接口

**为什么需要**：组件的 `BeginPlay` 可能**早于 ASC 初始化**（玩家的 ASC 要等 `OnRep_PlayerState`）  
→ 不能假设 ASC 一定在，也不能每帧轮询 → 用委托"你好了告诉我一声"。

```cpp
if (ASC) { ASC->RegisterGameplayTagEvent(...).AddUObject(...); }
else if (CombatInterface)
{
	CombatInterface->GetOnASCRegistered().AddWeakLambda(this, [this](UAbilitySystemComponent* InASC)
	{
		InASC->RegisterGameplayTagEvent(...).AddUObject(...);
	});
}
```

**为什么过接口而不是 `Cast<AAuraCharacterBase>`**：组件是挂在**任何战斗单位**上的通用零件 →  
`Cast<具体类>` 会把它绑死；`Cast<ICombatInterface>` 只要求"你是个战斗单位"。

> ⚠️ **两个必须成对的东西（本项目都踩过）**：
>
> 1. **接口必须返回引用**（`FMy_ASCRegisteredSignature&`）——  
>    返回**值**的话 `AddWeakLambda` 加到的是**临时副本**上，广播时什么都不触发（**静默失效**）
> 2. **必须有 `Broadcast`** —— 教程在玩家/敌人的 `InitAbilityActorInfo` 各广播一次；  
>    漏了同样**静默失效**（不报错、不崩，只是监听永远不生效）

### 49.6 一句话总结

**判断"要不要自定义 Niagara 组件"只看一条：这个特效有没有一个需要被关掉的「状态」。**  
**状态型（Debuff / 被动）→ 必须自定义组件；一次性（命中 / 爆炸 / 升级）→ 直接播。**

**状态型难在"结束"**：Debuff 有 5 条结束路径 → 手动关必漏；  
组件只盯一个 Tag → **一个监听点覆盖大部分路径**，而且搭 Tag 复制的便车，**零网络代码**。

**订阅长寿命委托必须用 `AddWeakLambda`**（lambda 里 `[this]` 不被 GC 追踪），  
**且"死亡"要两条路径都做**（Tag 变化 + 死亡委托）—— 因为死亡时 Tag 可能没变。

---

## 五十、UE 接口的 U 类与 I 类

### 50.1 `UINTERFACE` 模式：为什么有两个类

```cpp
UINTERFACE(MinimalAPI, BlueprintType)
class UMy_CombatInterface : public UInterface     // ← U 类：反射层的"壳"
{
	GENERATED_BODY()
};

class AURA_API IMy_CombatInterface                // ← I 类：逻辑层的"实体"
{
	GENERATED_BODY()
	// 虚函数、UFUNCTION、委托都声明在这
};
```

|     | **U 类**                                               | **I 类**                           |
| --- | ----------------------------------------------------- | --------------------------------- |
| 有什么 | `StaticClass()`、`UClassType`（由 `GENERATED_BODY()` 生成） | 虚函数、`Execute_Xxx` 静态函数            |
| 干什么 | 承载 `UClass`，被**反射查询**                                 | 声明虚函数，被 **`Cast` / `Execute_`** 用 |


### 50.2 ★ 用在哪（本项目踩过的 C2039 报错）

**报错原文**：

```
Class.h(3785): Error C2039 : "StaticClass": 不是 "IMy_CombatInterface" 的成员
```

**根因**（`Class.h:3781-3786`）：

```cpp
template<class T>
FORCEINLINE bool UObject::Implements() const
{
	UClass const* const MyClass = GetClass();
	return MyClass && MyClass->ImplementsInterface(T::StaticClass());
	//                                        ~~~~~~~~~~~~~~~ ★ 要 T 有 StaticClass()
}
```

**`StaticClass()` 只有 UCLASS / UINTERFACE 类才有** —— I 类只是普通 C++ 类，没有它。

| 用法                                                                   | 写哪个       | 内部机制                                        |
| -------------------------------------------------------------------- | --------- | ------------------------------------------- |
| `Obj->Implements<**U**My_CombatInterface>()`                         | ★ **U 类** | `T::StaticClass()`                          |
| `Class->ImplementsInterface(**U**My_CombatInterface::StaticClass())` | ★ **U 类** | 同上                                          |
| `Cast<**I**My_CombatInterface>(Obj)`                                 | **I 类**   | `InterfaceType::UClassType`（I 类生成的 typedef） |
| `**I**My_CombatInterface::Execute_IsDead(Obj)`                       | **I 类**   | 反射执行函数定义在 I 类上                              |
| `Cast<**I**...>(Obj)->SomeFunc()`                                    | **I 类**   | 调 C++ 虚函数                                   |

> **口诀**：**「查类型用 U，调用 / 转换用 I」**

**自查命令**（有输出就是写错了）：

```powershell
Get-ChildItem -Path Source -Recurse -File -Include *.cpp,*.h |
  Select-String -Pattern 'Implements<I\w+'
```


### 50.3 ★ 委托选型：原生 vs DYNAMIC（由"谁来处理"决定）

本项目正好有两个委托，**声明方式刻意相反**：

|         | **`FMy_ASCRegisteredSignature`**                    | **`FMy_DeathSignature`**                                        |
| ------- | --------------------------------------------------- | --------------------------------------------------------------- |
| 声明      | `DECLARE_MULTICAST_DELEGATE_OneParam`<br />★ **原生** | `DECLARE_**DYNAMIC**_MULTICAST_DELEGATE_OneParam`<br />★ **动态** |
| 绑定方式    | `AddWeakLambda` / `AddUObject`                      | **`AddDynamic`**（要求回调是 `UFUNCTION()`）                           |
| **谁处理** | **纯 C++**（`UMy_DebuffNiagaraComponent`）             | ★ **蓝图**（`BlueprintImplementableEvent`）                         |
| 内部存什么   | C++ 函数指针 / lambda                                   | **函数名字符串**（走反射）                                                 |
| 性能      | 快                                                   | 慢（`ProcessEvent`）                                               |

**教程的 `OnDeathDelegate` 就是给蓝图用的**（`AuraBeamSpell.h:30-33`）：

```cpp
UFUNCTION(BlueprintImplementableEvent)
void PrimaryTargetDied(AActor* DeadActor);      // ← C++ 只声明，实现在 GA_Electrocute 蓝图里
```

**规律**：

> **处理者在 C++ → 用原生委托；处理者在蓝图 → 必须用 DYNAMIC。**

**为什么闪电链需要"死亡通知"**：闪电链依次电击 N 个目标 ——  
主目标死了要**结束技能**，附加目标死了要**跳过**；  
没有委托就只能每帧轮询所有目标（丑 + 抓不准时机）。

> **顺带**：教程用 `IsAlreadyBound` 防重复绑定（因为 `TraceFirstTarget` 会被多次调用）——  
> 这和笔记 31.4 那条「`AddLambda` 重复绑定坑」是同一个问题。


### 50.4 GameplayCue 是什么（一句话 + 要点）

**GAS 的「表现层投递系统」** —— 逻辑层只发一个 `GameplayCue.XXX` Tag，  
引擎按 Tag 在 `GameplayCueNotifyPaths` 扫出来的映射表里找到 Notify 蓝图，并在**所有客户端**播放。

| 要点            | 说明                                                                                                                    |
| ------------- | --------------------------------------------------------------------------------------------------------------------- |
| **两种 Notify** | `UGameplayCueNotify_Static`（UObject，一次性）/ `AGameplayCueNotify_Actor`（AActor，可持续）<br />内置子类：`Burst`（粒子+音效）、`HitImpact` |
| **四个事件**      | `OnActive` / `WhileActive`（每帧）/ `Executed` / `Removed`                                                                |
| **两种入口**      | GE 资产的 `GameplayCues` 数组（最常用）/ 代码调 `ExecuteGameplayCue`（本项目 `AuraFireBall.cpp:41`）                                    |
| **自带网络复制**    | `InvokeGameplayCueExecuted` 走 NetMulticast —— 解决笔记第 10 章那条"服务器放特效客户端看不见"                                              |
| ⚠️ **最易踩的坑**  | Notify 蓝图里的 `GameplayCueTag` **必须和触发时用的 Tag 一致**，否则**静默不执行、不报错**                                                      |

**本项目的配置**：

```ini
; Config/DefaultGame.ini:9-10
+GameplayCueNotifyPaths=/Game/Blueprints/AbilitySystem/GameplayCueNotifies
+GameplayCueNotifyPaths=/Game/MyBlueprints/AbilitySystem/Enemy/Cue
```

**和自定义组件的分工**：

|        | GameplayCue                                     | 自定义 Niagara 组件               |
| ------ | ----------------------------------------------- | ---------------------------- |
| 适合     | **一次性表现**（爆炸 / 命中 / 音效）                         | **需要"自治"的持续状态**（Debuff / 被动） |
| 持续型能用吗 | ✅ 能（`AddGameplayCue` + `Actor` 型 Notify）        | ✅ 能                          |
| 缺点     | 持续型仍要 `Add` / `Remove` **成对调用**（有漏掉 Remove 的风险） | 换特效要改组件的资产引用                 |

### 50.5 附：一次 BOM 脚本事故（教训）

我写"全项目 BOM 审计"脚本时，条件写成了「**无 BOM 就补**」，  
而不是「**含非 ASCII 且无 BOM 才补**」→ **一次性改了 183 个文件**（含大量教程参考文件）。

**已全部还原**（剥掉那 3 个字节，脚本是幂等的）。

**教训**：

- **批处理脚本的"影响范围"必须先打印出来再执行**（先列名单 → 确认 → 再改），不要一边判定一边写
- 本项目 BOM 的正确判据是：**`非 ASCII` 且 `无 BOM`** ——  
  纯 ASCII 的文件加不加 BOM 都行，**但别去动它们**（会污染 git diff，把用户自己的改动淹掉）

### 50.6 一句话总结

**UE 接口有两个类：`Implements<>` / `ImplementsInterface()` 用 U 类（要 `StaticClass()`），  
`Cast<>` / `Execute_Xxx` 用 I 类。口诀：查类型用 U，调用 / 转换用 I。**

**委托选型由"谁来处理"决定：处理者在 C++ → 原生委托；处理者在蓝图 → DYNAMIC（`AddDynamic` + `UFUNCTION`）。**

**GameplayCue 是"用 Tag 投递表现"的通用机制**（自带网络复制），适合一次性表现；  
需要"自治"的持续状态（Debuff / 被动）用自定义组件更省心。

---

## 五十一、灼烧期间不播 HitReact：Activation Blocked Tags 机制

> 起因：敌人被点燃（Burn）后，DOT 每 tick 掉一次血，**每 tick 都被判定为「挨打」**，  
> 于是受击动画被反复触发 —— 敌人在地上抽搐个不停、路也走不了。
>
> 解决办法：在 `My_GA_HitReact` 的 **`Activation Blocked Tags`** 里加上 `My_Debuff.Burn`。

### 51.1 触发源：DOT 每一次 tick 都会喊一次 HitReact

`My_AuraAttributeSet.cpp:181-195`：

```cpp
else   // 没死
{
    FGameplayTagContainer TagContainer;
    TagContainer.AddTag(FMy_AuraGameplayTags::GetInstance().My_EffectGranted_HitReact);
    Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);   // ← 185 行：喊受击
}
...
if (UMy_AuraAbilitySystemLibrary::IsSuccessfulDebuff(Props.EffectContextHandle))
{
    Debuff(Props);                                              // ← 194 行：挂 DOT
}
```

因为 DOT 的伤害走的是**同一条** `IncomingDamage` 通道：

```
DOT 每 0.5s tick → 改 IncomingDamage
   → PostGameplayEffectExecute → HandleIncomingDamage
        → 没死 → TryActivateAbilitiesByTag(HitReact)   ← 每 tick 喊一遍
```

**被烧 5 秒 = 喊 10 遍受击。**

> ★ 注意代码顺序：**先喊 HitReact（185 行），后挂 DOT（194 行）** ——  
> 这个顺序决定了「直击那一下仍然会播」，见 51.5。

### 51.2 关键认知：`TryActivateAbilitiesByTag` 不是「硬启动」

它不绕开检查，而是走**完整的激活链**：

```
TryActivateAbilitiesByTag(Tag)
   └─ TryActivateAbility(Handle)
        └─ InternalTryActivateAbility
             └─ CanActivateAbility
                  └─ DoesAbilitySatisfyTagRequirements(...)   // GameplayAbility.cpp:356
```

**所以「Tag 不合适」能挡住它。**

### 51.3 `ActivationBlockedTags` 检查的是【自己】身上的 Tag

`GameplayAbility.cpp:214-231`：

```cpp
if (ActivationBlockedTags.Num() || ActivationRequiredTags.Num())
{
    static FGameplayTagContainer AbilitySystemComponentTags;
    AbilitySystemComponentTags.Reset();

    AbilitySystemComponent.GetOwnedGameplayTags(AbilitySystemComponentTags);   // ★ 查自己
    if (AbilitySystemComponentTags.HasAny(ActivationBlockedTags))
    {
        bBlocked = true;                                                        // ★ 有就激活失败
    }
    if (!AbilitySystemComponentTags.HasAll(ActivationRequiredTags)) { bMissing = true; }
}
```

> **语义**：「只要我自己身上有这些 Tag，我这个技能就不许激活。」
>
> `My_GA_HitReact` 的 `Ability Tags` = `My_EffectGranted.HitReact`（`TryActivateAbilitiesByTag` 靠它找到技能），  
> 加进 `Activation Blocked Tags` 的是 `My_Debuff.Burn`。


### 51.4 `My_Debuff.Burn` 怎么跑到敌人身上的 —— Tag 生命周期 = DOT 生命周期

```
① My_AuraAttributeSet.cpp:228   Debuff() 给动态 GE 挂 Granted Tags
   Effect->InheritableOwnedTagsContainer.AddTag(*DebuffTagPtr);   // My_Debuff.Burn
                          │
② GE 被应用时，引擎把 Granted Tags 写进 Owner 的 Tag 表
   GameplayEffect.cpp:3384
   Owner->UpdateTagMap(Effect.Spec.Def->InheritableOwnedTagsContainer.CombinedTags, 1);
                          │
③ 敌人 ASC 从此【拥有】My_Debuff.Burn → GetOwnedGameplayTags() 里就有它
                          │
④ DOT 到期被移除时撤销
   GameplayEffect.cpp:3684
   Owner->UpdateTagMap(..., -1);
```

配套证据：`FGameplayEffectSpec::GetAllGrantedTags`（`GameplayEffect.cpp:1233-1240`）  
= `DynamicGrantedTags` + `Def->InheritableOwnedTagsContainer.CombinedTags`。

★ **Tag 的存在时间恰好等于 `DebuffDuration`** —— 灼烧期间不抽、灼烧一结束立刻恢复，正是想要的效果。

> 这也解释了为什么**用 Tag 而不是加代码判断**很划算：  
> 「灼烧中」这个状态**本来就已经有现成的 Tag 在表达**了（GE 的 Granted Tags），  
> 直接复用它就行，零代码。

### 51.5 完整时序：为什么「直击那一下」仍然会播

```
【火球直击，非致命】
  └─ HandleIncomingDamage
       ├─ ① TryActivateAbilitiesByTag(HitReact)      // 185 行，先喊
       │      → 此刻身上【还没有】Burn tag → 通过 → ✅ 播放受击（被打当然要抽）
       └─ ② Debuff() → 挂 DOT GE → Burn tag 上身     // 194 行，后挂（UpdateTagMap +1）

【0.5s 后 DOT tick】
  └─ HandleIncomingDamage
       └─ TryActivateAbilitiesByTag(HitReact)
              → GetOwnedGameplayTags() 里有 My_Debuff.Burn
              → ActivationBlockedTags 命中 → bBlocked = true
              → ❌ 激活失败 → 不播受击   ← 就是想要的效果
  ...（重复 N 次，全被挡）

【DOT 到期被移除】
  └─ UpdateTagMap(-1) → Burn tag 消失
       → 之后任何伤害 → HitReact 又能播了 ✅
```


### 51.6 ★ 六组 Tag 栏位对照表（最容易配错的地方）

名字很像，但**方向和对象完全不同**：

| 栏位                               | 引擎检查处                                                            | 语义                               | 一句话                                |
| -------------------------------- | ---------------------------------------------------------------- | -------------------------------- | ---------------------------------- |
| **Ability Tags**                 | —                                                                | 这个技能**叫什么名字**                    | `TryActivateAbilitiesByTag` 靠它找到技能 |
| **Activation Blocked Tags**      | `GameplayAbility.cpp:222`                                        | **我自己有这些 Tag → 我就不能激活**          | 「我中毒了就别让我抽」✅ 本次用的                  |
| **Activation Required Tags**     | `GameplayAbility.cpp:227`                                        | 我自己**必须全有**才能激活                  | 「只有狂暴状态才能放」                        |
| **Block Abilities with Tag**     | `GameplayAbility.cpp:209` → `AreAbilityTagsBlocked(AbilityTags)` | **我激活期间**，让**别的**带这些 Tag 的技能无法激活 | 「我放大招时别人别插队」                       |
| **Cancel Abilities with Tag**    | 激活时                                                              | **我激活时把别人取消掉**                   | 「我一放技能就打断你读条」                      |
| **Source / Target Blocked Tags** | `GameplayAbility.cpp:237 / 253`                                  | 检查**施法方 / 目标方**（另一个人）的 Tag       | 用于「对别人」的场景                         |

> **记忆法**：
>
> - **Activation** 开头 → 管**自己能不能放**
> - **Block / Cancel** 开头 → 管**别人**（我激活时影响别人）
> - **Source / Target** 开头 → 管**对面那个人**

### 51.7 ⚠️ 这个方案的副作用：一刀切

| 场景               | 会不会播受击          |
| ---------------- | --------------- |
| 火球直击（挂 DOT 之前）   | ✅ 播             |
| 灼烧 DOT tick      | ❌ 不播（**这正是目的**） |
| **灼烧期间被第二发火球直击** | ❌ **也不播**（副作用）  |
| **灼烧期间被近战砍**     | ❌ **也不播**（副作用）  |
| 灼烧结束后被打          | ✅ 恢复正常          |

**它挡的是「身上有 Burn tag 时的所有 HitReact 激活」，而不是「DOT 这一次伤害」。**


### 51.8 【待定 · 以后再决定】方案 B：在代码里区分「这次伤害是不是 DOT tick」

**触发条件**：如果哪天觉得「**灼烧期间新挨的直击也应该抽**」，那 `Activation Blocked Tags` 就不够精确了，  
就要换成方案 B。

**做法**：给 Context 加一个「这次是 DOT 伤害」的标记，触发 HitReact 前判一下：

```cpp
else
{
    // 只有不是 DOT tick 才播受击
    if (!UMy_AuraAbilitySystemLibrary::IsDOTDamage(Props.EffectContextHandle))
    {
        FGameplayTagContainer TagContainer;
        TagContainer.AddTag(FMy_AuraGameplayTags::GetInstance().My_EffectGranted_HitReact);
        Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);
    }
}
```

**标记要打在哪里**：`My_AuraAttributeSet.cpp:240` —— `Debuff()` 里**新造的那个 Context**：

```cpp
FGameplayEffectContextHandle Context = Props.SourceASC->MakeEffectContext();
Context.AddSourceObject(Props.SourceAvatarActor);
UMy_AuraAbilitySystemLibrary::SetIsDOTDamage(Context, true);   // ★ 关键
```

**涉及改动（备忘清单）**：

1. `FMY_AuraGamePlayEffectContext` 加 `bool bIsDOTDamage` + Get/Set（`My_AuraAbilityTypes.h`）
2. `NetSerialize` 加一位 —— **当前最大位号已经是 14**（DeathImpulse），新位号 15 →  
   `SerializeBits(&RepBits, 16)`；⚠️ 加了字段忘了改位数 = **新字段静默丢失**（不报错，只是客户端收不到）
3. `My_AuraAbilitySystemLibrary` 加 `Get/SetIsDOTDamage`
4. `HandleIncomingDamage` 里加上面那个判断

**取舍**：

| 方案                                   | 优点                          | 缺点                                     |
| ------------------------------------ | --------------------------- | -------------------------------------- |
| **A. `Activation Blocked Tags`（当前）** | **零代码**，纯配置；Tag 生命周期自动跟随 GE | 一刀切：灼烧期间**所有**受击都不播                    |
| **B. Context 标记 + 代码判断**             | 精确：只有 DOT tick 不播           | 要动结构体 + `NetSerialize` + Library 四五个文件 |
| A + B 一起                             | 最稳（双保险）                     | —                                      |

**结论：先按 A 用着。等真觉得「灼烧期间被打却不抽」别扭了，再上 B。**


### 51.9 附：同一个根因的另一处 —— DOT 打死人没有死亡冲量【待定】

`Debuff()` 里那个新造的 Context（`My_AuraAttributeSet.cpp:240`）**除了没带 DOT 标记，也没带 `DeathImpulse`**：

```cpp
FGameplayEffectContextHandle Context = Props.SourceASC->MakeEffectContext();  // ← 全新，DeathImpulse = (0,0,0)
Context.AddSourceObject(Props.SourceAvatarActor);
FGameplayEffectSpec Spec(Effect, Context, 1.f);
Props.TargetASC->ApplyGameplayEffectSpecToSelf(Spec);
```

于是被灼烧打死时，`HandleIncomingDamage` 从 Context 里取到的冲量是 `(0,0,0)`：

```
【直击打死】Context A（ApplyDamageEffect 造的）→ DeathImpulse ✅ → 尸体飞出去 ✅
【灼烧 DOT 打死】Context B（Debuff() 造的）   → DeathImpulse ❌ (0,0,0) → 尸体原地不动 ❌
```

**注意**：`Die()` 其实**被调用了**（尸体也变布娃娃），只是**传进去的冲量是零向量**。

**最小修法**（在 `My_AuraAttributeSet.cpp:240` 之后两行）：

```cpp
// ★ 把【旧】Context 的死亡冲量转存到【新】Context
UMy_AuraAbilitySystemLibrary::SetDeathImpulse(
    Context,
    UMy_AuraAbilitySystemLibrary::GetDeathImpulse(Props.EffectContextHandle));
```

⚠️ **不能**顺手把 `bIsSuccessfulDebuff` 也复制过去 ——  
那会让 DOT **每次 tick 都再挂一个新 DOT**（`HandleIncomingDamage` 末尾会再调 `Debuff()`），无限套娃。  
现在因为新 Context 该标志默认 `false`，天然不会递归。

> **共同根因**：`Debuff()` 新造的 Context 是个「白板」。  
> 凡是 DOT 打死人/触发受击时需要的信息，**都得手动从旧 Context 搬过去** ——  
> 这跟第 45 章「Params → Spec → Context 三段接力」是同一个道理：  
> **Context 不会自动继承任何东西。**

### 51.10 一句话总结

**`Activation Blocked Tags` 的语义是「我自己身上有这些 Tag，我就不许激活」——  
它查的是 `GetOwnedGameplayTags()`（自己 ASC）而不是对面。**

**而 `My_Debuff.Burn` 是 DOT GE 的 `Granted Tags`，  
由引擎在 GE 应用 / 移除时自动 `UpdateTagMap(+1 / -1)`（`GameplayEffect.cpp:3384 / 3684`）挂到敌人 ASC 上 ——  
所以这个 Tag 的存在时间恰好等于灼烧持续时间。**

**`TryActivateAbilitiesByTag` 走完整 `CanActivateAbility` 检查（`GameplayAbility.cpp:356 → 222`），  
所以 DOT 每 tick 想喊受击时，一看到身上的 Burn 就直接判失败 → 不播。  
直击那一下仍然会播，因为代码顺序是「先喊 HitReact、后挂 DOT」。**

**副作用是一刀切：灼烧期间所有受击都不播。  
若要「灼烧期间新挨的直击仍然要抽」，需改用方案 B（给 Context 打 DOT 标记 + 代码判断），  
见 51.8 的备忘清单。**

---

## 五十二、三条链路总览：Debuff / DeathImpulse / Knockback

> 这一章把「伤害附带的三件事」串成一张总图：  
> **Debuff（持续伤害）**、**DeathImpulse（死亡击飞）**、**Knockback（受击位移）**。  
> 三条链路走的是**同一根骨架**，区别只在「**在哪判定**」和「**结果放哪**」。

### 52.1 共同骨架：四段式

```
① 能力 BP 配置      Damage Type / Debuff Xxx / Death Impulse Magnitude / Knockback Xxx
        │
        ▼
② 打包参数          MakeDamageEffectParamsFromClassDefaults(AActor* TargetActor)
        │              → FMy_DamageEffectParams（一个"原料箱"结构体）
        ▼
③ 分流              ApplyDamageEffect(Params)
        │              ├─ float  → Spec 的 SetByCaller（ExecCalc 读）
        │              └─ 非float → Context（PostGameplayEffectExecute 读）
        ▼
④ 消费              ExecCalc（判定）/ AttributeSet（造 GE、Die、LaunchCharacter）
```

**记住一句话：能力给值 → 中间某处判定 → AttributeSet 执行。**


### 52.2 总览图

```
【能力 BP】敌人 Melee / 火球 / Aura 的火球
   Damage Type │ Debuff Chance·Damage·Duration·Frequency │ Death Impulse Magnitude │ Knockback Chance·Magnitude
        │
        │ ① MakeDamageEffectParamsFromClassDefaults(TargetActor)      My_AuraDamageGameplayAbility.cpp:16
        ▼
   FMy_DamageEffectParams Params          （My_AuraAbilityTypes.h:6）
        │
        ├─【近战】Params.DeathImpulse = ToTarget * Magnitude          My_AuraDamageGameplayAbility.cpp:43
        │         Params.Knockback    = 掷骰通过 ? ToTarget * Magnitude : 0   ← ★ 52.6
        │
        └─【投射物】ExposeOnSpawn 带过去，撞人时才算
                   DamageEffectParams.DeathImpulse = GetActorForwardVector() * Magnitude   My_ProjectileActor.cpp:73
                   DamageEffectParams.Knockback    = 掷骰通过 ? Rotation(45°) * Magnitude : 0  My_ProjectileActor.cpp:76
        │
        │ ② ApplyDamageEffect(Params)                                  My_AuraAbilitySystemLibrary.cpp:126
        ▼
   ┌───────────────────────────────┴────────────────────────────────┐
   │ SetByCaller（float，给 ExecCalc 读）                            │ Context（非 float，给 Post 读）
   │   DamageType        = BaseDamage                               │   SetDeathImpulse(Params.DeathImpulse)
   │   My_Debuff_Chance  = Params.DebuffChance                      │   SetKnockback(Params.Knockback)
   │   My_Debuff_Damage / _Duration / _Frequency                    │   （★ 没有 KnockbackChance！）
   └───────────────────────────────┬────────────────────────────────┘
                                   │
                                   ▼
                    GameplayEffectSpec ──► ExecCalc My_ExeCalc_Damage
                                   │
                                   │ ③ My_DetermineDebuff（My_ExeCalc_Damage.cpp:72）
                                   │      读 My_Debuff_Chance + 目标抗性 → 掷骰
                                   │      命中 → 把结果写回 Context：
                                   │        SetIsSuccessfulDebuff(true)
                                   │        SetDamageType(DamageType)
                                   │        SetDebuffDamage / _Duration / _Frequency
                                   ▼
                    PostGameplayEffectExecute ──► 同 Context
                                   │
                                   ▼
              UMy_AuraAttributeSet::HandleIncomingDamage     My_AuraAttributeSet.cpp:160
                                   │
                    ┌──────────────┼───────────────────────────┐
                    │              │                           │
              bFatal│         !bFatal│                           │
                    ▼              ▼                           ▼
        GetDeathImpulse    TryActivate(HitReact)      IsSuccessfulDebuff?
        → Die(Impulse)     GetKnockback → LaunchCharacter   → Debuff(Props)
                    │              │                           │
                    ▼              ▼                           ▼
        MulticastHandleDeath  （受击位移）           造 DOT GE（GrantedTags = Debuff Tag）
        Mesh / Weapon              每秒 IncomingDamage += DebuffDamage
        AddImpulse                 → 又回到 HandleIncomingDamage（循环）
```


### 52.3 ★ 三条链路对照表（最重要的一张表）

|             | **Debuff**                                               | **DeathImpulse**                     | **Knockback**                                             |
| ----------- | -------------------------------------------------------- | ------------------------------------ | --------------------------------------------------------- |
| 原始参数        | `DebuffChance` / `Damage` / `Frequency` / `Duration`     | `DeathImpulseMagnitude`              | `KnockbackChance` / `Magnitude`                           |
| 参数存放        | BP → `Params`                                            | BP → `Params`                        | BP → `Params`                                             |
| **在哪判定**    | **ExecCalc**（`My_DetermineDebuff`）                       | **不判定**（死了就飞）                        | **上游**：近战 `MakeDamageEffectParams…`／投射物 `OnSphereOverlap` |
| **为什么在那判定** | 需要**目标抗性**（只有 ExecCalc 抓得到）；且 Chance 已进 Spec             | —                                    | Chance **没进 GE**，下游读不到（见 52.7）                            |
| **结果放哪**    | Context：`bIsSuccessfulDebuff` + `DamageType` + 3 个 float | `Params.DeathImpulse` → Context      | `Params.Knockback` → Context                              |
| 结果类型        | bool + Tag + float                                       | `FVector`                            | `FVector`                                                 |
| **谁消费**     | `My_AuraAttributeSet::Debuff()`                          | `HandleIncomingDamage` 的 `bFatal` 分支 | `HandleIncomingDamage` 的 `!bFatal` 分支                     |
| 最终表现        | 每秒掉血（DOT GE）                                             | `Mesh` / `Weapon` 的 `AddImpulse`     | `LaunchCharacter`                                         |
| 触发时机        | 可能触发（几率）                                                 | **必触发**（只要致死）                        | 可能触发（几率）                                                  |


### 52.4 链路 A：Debuff（逐段）

| 段 | 位置                                        | 做什么                                                                                               |
| - | ----------------------------------------- | ------------------------------------------------------------------------------------------------- |
| ① | 能力 BP                                     | 配 `Damage Type` + `DebuffChance/Damage/Frequency/Duration`                                        |
| ② | `My_AuraDamageGameplayAbility.cpp:26-29`  | 原样搬进 `Params`（**不判定**）                                                                            |
| ③ | `My_AuraAbilitySystemLibrary.cpp:137-141` | `AssignTagSetByCallerMagnitude` 写进 **Spec**                                                       |
| ④ | `My_ExeCalc_Damage.cpp:72-152`            | **判定**：读 Chance → 算「几率 × (100−抗性)/100」→ 掷骰 → 写 **Context**                                        |
| ⑤ | `My_AuraAttributeSet.cpp:192-195`         | `IsSuccessfulDebuff` 为真 → 调 `Debuff()`                                                            |
| ⑥ | `My_AuraAttributeSet.cpp:205-252`         | 造动态 GE：`GrantedTags = DamageToDebuff[DamageType]`，`Period/Duration`，**按 Debuff Tag 分流加 Modifier** |
| ⑦ | GE 每 tick                                 | `IncomingDamage += DebuffDamage` → 回到 `HandleIncomingDamage`                                      |

**关键代码：**

```cpp
// ④ 判定（ExecCalc）
const float EffectiveDebuffChance = SourceDebuffChance * (100.f - TargetDebuffResistance) / 100.f;
const bool bDebuff = FMath::RandRange(1, 100) < EffectiveDebuffChance;
if (bDebuff)
{
    UMy_AuraAbilitySystemLibrary::SetIsSuccessfulDebuff(ContextHandle, true);
    UMy_AuraAbilitySystemLibrary::SetDamageType(ContextHandle, DamageType);
    UMy_AuraAbilitySystemLibrary::SetDebuffDamage / _Duration / _Frequency(...);
}
```

```cpp
// ⑥ 造 GE（AttributeSet）—— ★ 按 Debuff 种类分流
const FGameplayTag* DebuffTagPtr = GameplayTags.DamageToDebuff.Find(DamageType);
if (DebuffTagPtr == nullptr) { return; }                       // 找不到就跳过，不崩
Effect->InheritableOwnedTagsContainer.AddTag(*DebuffTagPtr);   // = GE 蓝图的 "Granted Tags"
Effect->Period = DebuffFrequency;
Effect->DurationMagnitude = FScalableFloat(DebuffDuration);
Effect->bExecutePeriodicEffectOnApplication = false;           // 等第一个 Period 才掉血

if (DebuffTagPtr->MatchesTagExact(GameplayTags.My_Debuff_Burn))  // ★ 只有灼烧掉血
{
    FGameplayModifierInfo ModifierInfo;
    ModifierInfo.Attribute = UMy_AuraAttributeSet::GetIncomingDamageAttribute();
    ModifierInfo.ModifierOp = EGameplayModOp::Additive;
    ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
    Effect->Modifiers.Add(ModifierInfo);
}
```

**「哪种伤害 → 哪种 Debuff」的表**（`My_AuraGamePlayTags_Singleton.cpp:305-309`）：

| 伤害类型                     | Debuff Tag           | 现在有数值效果吗 |
| ------------------------ | -------------------- | -------- |
| `My_DamageType.Fire`     | `My_Debuff.Burn`     | ✅ 每秒掉血   |
| `My_DamageType.Lighting` | `My_Debuff.Stun`     | ❌ 只挂 Tag |
| `My_DamageType.Arcane`   | `My_Debuff.Arcane`   | ❌ 只挂 Tag |
| `My_DamageType.Physical` | `My_Debuff.Physical` | ❌ 只挂 Tag |

> **「效果种类」由 Debuff Tag 决定，不是由 DamageType 决定。**  
> 判断要写 `if (DebuffTagPtr->MatchesTagExact(...))` 而不是 `if (DamageType == ...)` ——  
> 将来物理配一个「流血」，只要加个分支，伤害类型那边的逻辑不用动。


### 52.5 链路 B：DeathImpulse（逐段）

| 段  | 位置                                    | 做什么                                                                                                          |
| -- | ------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
| ①  | 能力 BP                                 | 配 `Death Impulse Magnitude`（6000~14000 量级）                                                                   |
| ②  | `My_AuraDamageGameplayAbility.cpp:43` | 近战：`Params.DeathImpulse = ToTarget * Magnitude`（**必给，不掷骰**）                                                  |
| ②' | `My_ProjectileActor.cpp:73`           | 投射物：`= GetActorForwardVector() * Magnitude`                                                                  |
| ③  | `My_AuraAbilitySystemLibrary.cpp:133` | `SetDeathImpulse(Context, Params.DeathImpulse)` → 写 **Context**                                              |
| ④  | `My_AuraAttributeSet.cpp:169-178`     | `bFatal` → `GetDeathImpulse(Context)` → `CombatInterface->Die(Impulse)`                                      |
| ⑤  | `My_CombatInterface.h:60`             | `virtual void Die(const FVector& DeathImpulse) = 0;`（**跨类抽象口**）                                              |
| ⑥  | `MyCharacter_Base.cpp:107-110`        | `Die()` → `MulticastHandleDeath(Impulse)`（NetMulticast）                                                      |
| ⑦  | `MyCharacter_Base.cpp:113-126`        | `Weapon->AddImpulse(Impulse * 0.1f, NAME_None, true)`<br />`GetMesh()->AddImpulse(Impulse, NAME_None, true)` |

**方向差异（重要）：**

| 来源  | 方向算法                                         | 说明               |
| --- | -------------------------------------------- | ---------------- |
| 近战  | `(Target - Self).Rotation()` + `Pitch = 45°` | 对着目标，抬高 45°（斜上飞） |
| 投射物 | `GetActorForwardVector()`                    | 顺着飞来的方向          |

**为什么 `Die()` 要带参数？**（第 27 章「接口居中翻译」的同一套路）

- `AttributeSet` **不能** `Cast<AAuraEnemy>`（会反向依赖、加新敌人要改数据层）
- 所以定义 `ICombatInterface::Die(const FVector&)` —— **「你是战斗单位，就得能按这个方向死」**
- 谁实现了接口谁就自动能用，`AttributeSet` 一行都不用改

**注意**：`AddImpulse` 是 **`UPrimitiveComponent`** 的方法，不在 `AActor` / `ACharacter` 上 ——  
所以必须先 `GetMesh()` / `Weapon` 拿到组件再调。


### 52.6 链路 C：Knockback（逐段）

| 段  | 位置                                       | 做什么                                                                                                                         |
| -- | ---------------------------------------- | --------------------------------------------------------------------------------------------------------------------------- |
| ①  | 能力 BP                                    | 配 `Knockback Chance`（示例 0 / 20）、`Knockback Magnitude`（示例 400 / 600）                                                         |
| ②  | `My_AuraDamageGameplayAbility.cpp:49-52` | **近战：在这里掷骰** `<br>` `if (FMath::RandRange(1,100) < KnockbackChance) Params.Knockback = ToTarget * Magnitude;`               |
| ②' | `My_ProjectileActor.cpp:76-89`           | **投射物：撞人时掷骰** `<br>` 命中 → `Rotation.Pitch = 45°` → `Rotation.Vector() * Magnitude`；`else` 兜底清零                              |
| ③  | `My_AuraAbilitySystemLibrary.cpp:134`    | `SetKnockback(Context, Params.Knockback)`                                                                                   |
| ④  | `My_AuraAttributeSet.cpp:186-190`        | 非致命分支：`GetKnockback(Context)` → `if (!IsNearlyZero(1.f))` → `Props.TargetCharacter->LaunchCharacter(Knockback, true, true)` |

```cpp
// ④ 消费
const FVector Knockback = UMy_AuraAbilitySystemLibrary::GetKnockback(Props.EffectContextHandle);
if (!Knockback.IsNearlyZero(1.f))
{
    Props.TargetCharacter->LaunchCharacter(Knockback, true, true);   // XY 和 Z 都覆盖
}
```

**为什么掷骰放"上游"而不是 `HandleIncomingDamage` 里？**

> **因为 Debuff 的 DOT 每 tick 也会走 `HandleIncomingDamage`。**  
> 如果把掷骰放那里，就会变成「被灼烧时每 0.5 秒重新掷一次骰」——  
> 烧着烧着人就被推着走。**一次攻击只能掷一次骰。**


### 52.7 ★ 判据：判定只能发生在「读得到 Chance 的地方」

| 位置                           | 读得到 `DebuffChance`? | 读得到 `KnockbackChance`? |
| ---------------------------- | ------------------- | ---------------------- |
| 能力（`Params`）                 | ✅                   | ✅                      |
| 投射物（成员 `DamageEffectParams`） | ✅                   | ✅                      |
| **Spec / ExecCalc**          | ✅（走了 SetByCaller）   | ❌ **没写进去**             |
| **Context / AttributeSet**   | ❌（只有判定结果）           | ❌（只有结果向量）              |

**根因**：`ApplyDamageEffect` 把 Debuff 的 4 个 float 都 `AssignTagSetByCallerMagnitude` 了，  
**唯独没有 `My_Knockback_Chance`**：

```cpp
// My_AuraAbilitySystemLibrary.cpp:133-141
SetDeathImpulse(EffectContextHandle, Params.DeathImpulse);
SetKnockback(EffectContextHandle, Params.Knockback);          // ← 只传【结果向量】
FGameplayEffectSpecHandle EffectSpecHandle = ...MakeOutgoingSpec(...);

AssignTagSetByCallerMagnitude(EffectSpecHandle, Params.DamageType,   Params.BaseDamage);
AssignTagSetByCallerMagnitude(EffectSpecHandle, My_Debuff_Chance,    Params.DebuffChance);   // ★ 传了
AssignTagSetByCallerMagnitude(EffectSpecHandle, My_Debuff_Damage,    Params.DebuffDamage);
AssignTagSetByCallerMagnitude(EffectSpecHandle, My_Debuff_Duration,  Params.DebuffDuration);
AssignTagSetByCallerMagnitude(EffectSpecHandle, My_Debuff_Frequency, Params.DebuffFrequency);
// ← 没有 My_Knockback_Chance 这一行 → ExecCalc 读不到 → 只能在能力/投射物里判
```

**想让 Knockback 也去 ExecCalc 统一判定？要补两处：**

1. `ApplyDamageEffect` 里加一行 `AssignTagSetByCallerMagnitude(..., My_Knockback_Chance, Params.KnockbackChance)`
2. ExecCalc 里掷骰后 `SetKnockback(Spec.GetContext(), 方向向量)`

| 方案                  | 优点                     | 缺点                    |
| ------------------- | ---------------------- | --------------------- |
| **当前（能力 + 投射物各自掷）** | 改动小                    | **两处代码，容易漏**（近战就漏过一次） |
| **搬进 ExecCalc**     | 一处覆盖所有伤害路径；和 Debuff 对称 | 要补 SetByCaller + 方向计算 |


### 52.8 传输通道怎么选

| 数据                                                       | 走哪条通道                                        | 原因                                                    |
| -------------------------------------------------------- | -------------------------------------------- | ----------------------------------------------------- |
| 伤害值、Debuff 4 个 float                                     | **SetByCaller**（`TMap<FGameplayTag, float>`） | 是 float，且 ExecCalc 要读                                 |
| `DeathImpulse` / `Knockback`（**FVector**）                | **Context**                                  | **`SetByCallerTagMagnitudes` 只能装 float，FVector 塞不进去** |
| `bIsSuccessfulDebuff` / `IsBlockedHit` / `IsCriticalHit` | **Context**                                  | 布尔结果，非 float                                          |


### 52.9 Context 的 NetSerialize 位表（加字段必看）

`FMY_AuraGamePlayEffectContext::NetSerialize`（`My_AuraAbilityTypes.cpp`）：

| 位  | 字段                        |
| -- | ------------------------- |
| 0  | `Instigator`              |
| 1  | `EffectCauser`            |
| 2  | `AbilityCDO`              |
| 3  | `SourceObject`            |
| 4  | `Actors`                  |
| 5  | `HitResult`               |
| 6  | `bHasWorldOrigin`         |
| 7  | `bIsBlockedHit`           |
| 8  | `bIsCriticalHit`          |
| 9  | **`bIsSuccessfulDebuff`** |
| 10 | `DebuffDamage`            |
| 11 | `DebuffDuration`          |
| 12 | `DebuffFrequency`         |
| 13 | `DamageType`              |
| 14 | **`DeathImpulse`**        |
| 15 | **`Knockback`**           |

```cpp
// ★★ 位数 = 最大位号 + 1。当前最大位号是 15，所以写 16。
Ar.SerializeBits(&RepBits, 16);
```

> ⚠️ **加了新字段却忘了改这里 → 新字段静默丢失**  
> （只在客户端失效，不报错、不崩溃、很难查）。


### 52.10 文件 ↔ 函数 责任表

| 文件                                  | 函数                                                                                           | 在这三条链路里的角色                                                     |
| ----------------------------------- | -------------------------------------------------------------------------------------------- | -------------------------------------------------------------- |
| `My_AuraDamageGameplayAbility.h`    | `DebuffChance/Damage/Frequency/Duration`、`DeathImpulseMagnitude`、`KnockbackChance/Magnitude` | **三条链路的参数源头**（C++ 默认值）                                         |
| `My_AuraDamageGameplayAbility.cpp`  | `MakeDamageEffectParamsFromClassDefaults`                                                    | **打包 `Params`**；近战算 `DeathImpulse`；**近战掷 Knockback**           |
| `My_ProjectileActor.cpp`            | `OnSphereOverlap`                                                                            | **投射物掷 Knockback**；投射物算 `DeathImpulse`                         |
| `My_AuraAbilitySystemLibrary.cpp`   | `ApplyDamageEffect`                                                                          | **分流器**：float → SetByCaller；FVector/bool → Context             |
| 同上                                  | `Get/SetDeathImpulse`、`Get/SetKnockback`、`Get/SetDamageType`、`Get/SetDebuff…`                | **Context 读写门面**（`static_cast` + 空指针检查）                        |
| `My_ExeCalc_Damage.cpp`             | `Execute_Implementation`                                                                     | 抓 4 个抗性、调 `My_DetermineDebuff`、算最终伤害                           |
| 同上                                  | `My_DetermineDebuff`                                                                         | **Debuff 判定**（掷骰 + 把结果写进 Context）                              |
| `My_AuraAttributeSet.cpp`           | `HandleIncomingDamage`                                                                       | **总调度**：致命→`Die`；非致命→HitReact + `LaunchCharacter`；最后→`Debuff`  |
| 同上                                  | `Debuff`                                                                                     | **造 DOT GE**（GrantedTags + Period + 按 Debuff Tag 分流的 Modifier） |
| `My_CombatInterface.h`              | `Die(const FVector&)`                                                                        | 跨类调用的**抽象口**（让 AttributeSet 不依赖具体角色类）                          |
| `MyCharacter_Base.cpp`              | `Die` / `MulticastHandleDeath`                                                               | **死亡表现**：`Mesh` / `Weapon` 的 `AddImpulse`                      |
| `Enemy_Characte.cpp`                | `Die`                                                                                        | 敌人额外处理（`SetLifeSpan` + 黑板 `Dead`）                              |
| `My_AuraAbilityTypes.h`             | `FMy_DamageEffectParams`                                                                     | **参数原料箱**（BP → 打包 → 执行前）                                       |
| 同上                                  | `FMY_AuraGamePlayEffectContext`                                                              | **结果箱**（跨 Spec / ExecCalc / Post 传递）                           |
| `My_AuraAbilityTypes.cpp`           | `NetSerialize`                                                                               | Context 的网络复制（位表见 52.9）                                        |
| `My_AuraGamePlayTags_Singleton.cpp` | `DamageToDebuff` / `DamageToResistance`                                                      | **伤害类型 → Debuff / 抗性** 的映射表                                    |

### 52.11 本次修掉的两个坑

**坑 1：击退几率形同虚设（近战）**

```cpp
// ❌ 改前：无条件赋值 → KnockbackChance 填 0 也照样击退
Params.Knockback = ToTarget * KnockbackMagnitude;

// ✅ 改后：先掷骰
if (FMath::RandRange(1, 100) < KnockbackChance)
{
    Params.Knockback = ToTarget * KnockbackMagnitude;
}
```

外加投射物补 `else { DamageEffectParams.Knockback = FVector::ZeroVector; }` 兜底  
（防止参数生成阶段预置过非零值）。

**坑 2：所有 Debuff 都掉血**

```cpp
// ❌ 改前：无条件加 IncomingDamage Modifier → Physical / Arcane / Stun 也每秒掉血
Effect->Modifiers.Add(ModifierInfo);

// ✅ 改后：按 Debuff 种类分流，只有 Burn 掉血
if (DebuffTagPtr->MatchesTagExact(GameplayTags.My_Debuff_Burn))
{
    Effect->Modifiers.Add(ModifierInfo);
}
```

**两个坑的共同点**：**「几率」这个词出现在代码里，但从来没有人读它。**  
配置项在蓝图里静静地躺着，代码一边倒地无条件执行 ——  
**排查这类问题的第一步：全局搜那个参数名，看它被读过几次。**


### 52.12 一句话总结

**三条链路共用一根骨架：  
`能力 BP 配参数 → MakeDamageEffectParamsFromClassDefaults 打包 → ApplyDamageEffect 分流 → ExecCalc 判定 → AttributeSet 消费`。**

|                  | 判定在哪                             | 结果怎么走                       | 谁执行                                             |
| ---------------- | -------------------------------- | --------------------------- | ----------------------------------------------- |
| **Debuff**       | **ExecCalc**（要目标抗性）              | Context：bool + Tag + float  | `Debuff()` 造 DOT GE → 每秒掉血                      |
| **DeathImpulse** | 不判定（致死必给）                        | `Params` → Context（FVector） | `Die()` → `MulticastHandleDeath` → `AddImpulse` |
| **Knockback**    | **上游**（能力 / 投射物，因为 Chance 没进 GE） | `Params` → Context（FVector） | `HandleIncomingDamage` → `LaunchCharacter`      |

**判据：判定只能发生在「读得到 Chance 的地方」。**  
Debuff 的 Chance 走了 SetByCaller 进 Spec → ExecCalc 能判；  
Knockback 的 Chance 没进 GE → 只能在调用 `ApplyDamageEffect` 之前判。

**传输通道的规矩：float 走 SetByCaller（ExecCalc 要读），FVector / bool 走 Context。**

**`Die(const FVector&)` 之所以要带参数：让 `AttributeSet` 通过 `ICombatInterface` 调用，  
不 `Cast` 到任何具体角色类（同第 27 章「接口居中翻译」）。**

---

## 五十三、FireBolt 多火球生成 + 追踪（Homing）

> 需求：一次施法发射**多枚**焰矢，呈**扇形均匀散开**，并且**每一枚都能自己追踪目标**。  
> 目标可能是**敌人 Actor**，也可能是**地面上的一个点**。

### 53.1 拆成两个独立问题

| 问题      | 本质                 | 用到的机制                                             |
| ------- | ------------------ | ------------------------------------------------- |
| **多火球** | 每次循环换一个**朝向**      | `GetEvenSpreadRotators` + 循环 `SpawnActorDeferred` |
| **追踪**  | 给每枚弹指定一个**追踪目标组件** | `ProjectileMovement->HomingTargetComponent`       |


### 53.2 多火球：扇形均匀扩散

**工具函数**（`My_AuraAbilitySystemLibrary.cpp`）：

```cpp
TArray<FRotator> UMy_AuraAbilitySystemLibrary::GetEvenSpreadRotators(
    const FVector& Forward, const FVector& RotateAxis, float TotalSpreadAngle, int32 Count)
{
    TArray<FRotator> ResultRots;
    if (Count <= 0) return ResultRots;

    if (Count == 1)                      // ★ 必须特例：否则下面要除 (Count - 1) = 0
    {
        ResultRots.Add(Forward.Rotation());
        return ResultRots;
    }

    for (int32 i = 0; i < Count; i++)
    {
        // 当前这一发相对 Forward 的偏移角
        float CurrentAngle = (-TotalSpreadAngle / 2.f) + (TotalSpreadAngle * (float)i / (Count - 1));
        // 以 Forward 为基准，绕 Axis 轴旋转
        FVector Dir = Forward.RotateAngleAxis(CurrentAngle, RotateAxis);
        ResultRots.Add(Dir.Rotation());
    }
    return ResultRots;
}
```

**公式拆解**：

```
CurrentAngle = -总角度/2 + 总角度 × i/(Count-1)
               └─起点─┘    └───────步长───────┘

  从 -45° 均匀走到 +45°（SpawnSpread = 90）
```

**角度分配表**（`SpawnSpread = 90`，轴 = `FVector::UpVector` → 水平扇开）：

| Count | 各发的角度                          |
| ----- | ------------------------------ |
| 1     | 0°（特例）                         |
| 2     | −45°, +45°                     |
| 3     | −45°, 0°, +45°                 |
| 4     | −45°, −15°, +15°, +45°         |
| 5     | −45°, −22.5°, 0°, +22.5°, +45° |

> **注意 `(Count - 1)` 这个分母** —— 它保证**首尾正好落在 ±总角度/2 上**（而不是平分区间）。  
> 所以 `Count == 1` 会**除以 0**，必须单独处理（这段代码已经挡了）。
>
> 另外还有一个 `GetEvenSpreadDirections` 版本返回 `FVector`，逻辑完全一样，只是不转 `FRotator`。

**火球数量**（`My_AuraFireBolt.cpp`）：

```cpp
NumProjectiles = FMath::Min(NumProjectiles, GetAbilityLevel());   // 每级多一发，但有上限
```


### 53.3 `SpawnActorDeferred`：为什么不能直接用 `SpawnActor`

因为**有些东西必须在 `BeginPlay` 之前设好**：

```cpp
AMy_ProjectileActor* Projectile = GetWorld()->SpawnActorDeferred<AMy_ProjectileActor>(
    ProjectileClass,
    SpawnTransform,
    GetOwningActorFromActorInfo(),                      // Owner
    Cast<APawn>(GetOwningActorFromActorInfo()),         // Instigator
    ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults(nullptr);  // ← 生成前设置
Projectile->ProjectileMovement->bIsHomingProjectile = bLaunchHomingProjectile;
Projectile->ProjectileMovement->HomingAccelerationMagnitude = FMath::FRandRange(...);
Projectile->ProjectileMovement->HomingTargetComponent = ...;

Projectile->FinishSpawning(SpawnTransform);             // ← 到这里 BeginPlay 才执行
```

|           | `SpawnActor`                    | `SpawnActorDeferred`                                                |
| --------- | ------------------------------- | ------------------------------------------------------------------- |
| 执行顺序      | Spawn → **立即 BeginPlay** → 返回指针 | Spawn → 返回指针（**未 BeginPlay**）→ 你设置属性 → `FinishSpawning` → BeginPlay |
| 能改构造后的成员吗 | ✅ 能改，但 `BeginPlay` 已经跑过了        | ✅ **能在 BeginPlay 前设好**                                              |
| 用途        | 一般 Actor                        | **需要"出生前配置"的 Actor**（投射物、特效）                                        |

> 这也是 `DamageEffectParams` 为什么标 `meta=(ExposeOnSpawn = true)`（`My_ProjectileActor.h:26`）——  
> 它本来就是给 deferred spawn 用的。


### 53.4 追踪：两种目标，两种接法

```cpp
if (HomingTarget && HomingTarget->Implements<UMy_CombatInterface>())
{
    // ① 目标是【敌人 Actor】→ 直接追它的根组件
    Projectile->ProjectileMovement->HomingTargetComponent = HomingTarget->GetRootComponent();
}
else
{
    // ② 目标是【地面上的一个点】→ 造一个虚拟组件放在那里当追踪点
    Projectile->HomingTargetSceneComponent = NewObject<USceneComponent>(Projectile);
    Projectile->HomingTargetSceneComponent->SetWorldLocation(ProjectileTargetLocation);
    Projectile->ProjectileMovement->HomingTargetComponent = Projectile->HomingTargetSceneComponent;
}

// ③ 开关 + 加速度（每发随机，让弹道略有差异）
Projectile->ProjectileMovement->bIsHomingProjectile = bLaunchHomingProjectile;
Projectile->ProjectileMovement->HomingAccelerationMagnitude = FMath::FRandRange(HomingAccelerationMin, HomingAccelerationMax);
```

**为什么 Actor 要检查 `Implements<UMy_CombatInterface>()`？**  
因为 `HomingTarget` 是从蓝图传进来的 `AActor*`，可能是地面点（用 `AActor*` 传的 **nullptr 之外的占位**），  
也可能是敌人。**用接口而不是 `Cast<AAuraEnemy>`** —— 和第 27/52 章同一个思路：  
「你是战斗单位，就能被追踪」。


### 53.5 ★★ 最重要的一条：地面追踪点的 **GC 坑**

`My_ProjectileActor.h`：

```cpp
// 【强引用成员】用来保住虚拟追踪点组件，防止GC回收
UPROPERTY()
TObjectPtr<USceneComponent> HomingTargetSceneComponent;
```

**为什么必须自己存一份？** —— 因为引擎那边的字段是个**弱指针**：

`ProjectileMovementComponent.h:193`
```cpp
/** The component we are homing towards... */
TWeakObjectPtr<USceneComponent> HomingTargetComponent;      // ← ★ 弱引用！
```

```
NewObject<USceneComponent>(Projectile)        ← 造出来了，但谁"持有"它？
        │
        ▼
ProjectileMovement->HomingTargetComponent     ← TWeakObjectPtr，不构成强引用
        │                                         → 没人持有 → GC 时被回收！
        ▼
UPROPERTY() TObjectPtr<USceneComponent>
    HomingTargetSceneComponent                ← ★ 这才是"强引用"，组件靠它活着
```

**症状**：不加这个 `UPROPERTY()`，火球飞一会儿就突然**不追踪了**（直线飞出去）——
因为追踪点组件被 GC 悄悄回收了，`HomingTargetComponent` 变成 `nullptr`。
**不报错、不崩溃，只是"有时候好像不灵"** —— 典型的 GC 问题特征。

**销毁时主动切断**（`My_ProjectileActor.cpp` `Destroyed()`）：
```cpp
void AMy_ProjectileActor::Destroyed()
{
    ...
    Super::Destroyed();

    // 主动切断强引用
    HomingTargetSceneComponent = nullptr;
}
```
投射物都没了，追踪点也没用了 —— 早点断开放 GC 一条生路。

> **规律**：**引擎字段是弱指针时，你必须自己用 `UPROPERTY()` 持有。
> 凡是"我 `NewObject` 出来、交给别人的弱引用字段用"的东西，都要问一句：谁在保它？**

### 53.6 Pitch 抬高：只在远距离才做

```cpp
// 先算距离
float Dist = 0.f;
if (HomingTarget && HomingTarget->Implements<UMy_CombatInterface>())
{
    Dist = FVector::Dist(SockLoc, HomingTarget->GetActorLocation());   // 敌人：用真实位置
}
else
{
    Dist = FVector::Dist(SockLoc, ProjectileTargetLocation);           // 地面点：用传入位置
}

// 只有【远距离】且 bOverridePitch 为 true 才抬高 Pitch
if (bOverridePitch && Dist >= HomingMinDistance)      // HomingMinDistance = 300
{
    BaseRotation.Pitch = PitchOverride;
}
```

| 距离 | Pitch | 效果 |
|---|---|---|
| `< 300`（近距离） | 不抬高，用原始瞄准角 | 近处不"抛"出去，直接打 |
| `>= 300`（远距离） | 用 `PitchOverride`（如 45°） | 抛物线射出，配合追踪画出弧线 |

> 注意**敌人目标用 `GetActorLocation()`** 而不是 `ProjectileTargetLocation` ——
> 因为对 Actor 目标时，传进来的可能是"脚下的地面点"或光标点，用真实位置算距离才准。

### 53.7 和 DeathImpulse / Knockback 的衔接

```cpp
Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults(nullptr);
                                                                        // ↑ 注意是 nullptr
```

**投射物传 `nullptr`** → `if (IsValid(TargetActor))` 不成立 → 第 52 章里那段
"近战默认方向计算"**不执行** → `Params.DeathImpulse` / `Params.Knockback` 保持 `(0,0,0)`。

**这是对的**：投射物的方向和击退判定要等**撞到人的那一刻**才知道
（`My_ProjectileActor.cpp:73 / 76`），提前算没意义。

```
近战：参数生成时就知道目标 → 当场算方向 + 掷击退骰
投射物：参数生成时还不知道撞谁 → 等 OnSphereOverlap 再算
```

### 53.8 文件 ↔ 函数 表

| 文件 | 函数/成员 | 角色 |
|---|---|---|
| `My_AuraFireBolt.h` | `SpawnSpread` | 扇形总角度（90°） |
| 同上 | `bLaunchHomingProjectile` / `HomingAccelerationMin·Max` | 追踪开关 + 加速度随机范围 |
| 同上 | `HomingMinDistance` | 超过这个距离才抬高 Pitch（300） |
| `My_AuraFireBolt.cpp` | `SpawnProjectiles` | **主流程**：算朝向 → 循环 DeferredSpawn → 配追踪 → FinishSpawning |
| `My_AuraProjectileSpell.h` | `NumProjectiles` | 火球数量上限（5） |
| `My_AuraAbilitySystemLibrary.cpp` | `GetEvenSpreadRotators` / `GetEvenSpreadDirections` | **扇形均匀角度**（纯函数工具） |
| `My_ProjectileActor.h` | `HomingTargetSceneComponent` | **★ 追踪点组件的强引用**（防 GC） |
| `My_ProjectileActor.cpp` | `Destroyed` | 主动切断强引用 |
| 同上 | `OnSphereOverlap` | 撞人时算 `DeathImpulse` / 掷 `Knockback` 骰（第 52 章） |

### 53.9 一句话总结

**多火球 = 把"一个朝向"变成"一组均匀朝向"** ——
`GetEvenSpreadRotators` 用 `-总角度/2 + 总角度 × i/(Count-1)` 从 −45° 走到 +45°，
`Count==1` 要特例（分母是 `Count-1`）。

**追踪 = 给每枚弹的 `ProjectileMovement->HomingTargetComponent` 指定一个组件** ——
敌人直接给 `GetRootComponent()`；地面点要**自己 `NewObject` 一个 `USceneComponent`**。

**★ 地面点那个组件必须用 `UPROPERTY() TObjectPtr<USceneComponent>` 自己持有** ——
因为 `HomingTargetComponent` 是 `TWeakObjectPtr`（`ProjectileMovementComponent.h:193`），
**不构成强引用**，不自己保就会被 GC 回收，表现为"飞一会儿突然不追踪了"，且不报错。

**发射用 `SpawnActorDeferred` + `FinishSpawning`** —— 因为 `DamageEffectParams`、追踪目标
都必须在 `BeginPlay` 之前设好。

**给投射物传 `MakeDamageEffectParamsFromClassDefaults(nullptr)`** ——
方向和击退骰留到撞人时再算（`OnSphereOverlap`），近战则在参数生成时就算。

---

## 五十四、网络复制实战：从「服务器对、客户端不对」到 Homing 修复

> **症状**：ListenServer 下服务器自己射的火球正常拐弯追踪，
> 但**客户端看到的火球是一条直线**；而且"服务器明明击中了，客户端看着像没击中"
> —— **伤害是对的，表现是错的**。
>
> 这一章把定位过程和最终方案完整记下来，这类问题以后还会遇到。

### 54.1 ★ 三步定位法（通用套路）

遇到「服务器对、客户端不对」，按顺序问三个问题：

| 步骤 | 问自己 | 这次的结果 |
|---|---|---|
| **① 这段代码两端都执行吗？** | 有没有 `HasAuthority()` 提前 return？ | ✅ `SpawnProjectiles` 开头就 `if (!HasAuthority()) return;` |
| **② 我改的那个东西是 `Replicated` 属性吗？** | 找 `UPROPERTY(Replicated)` / `DOREPLIFETIME` | ❌ `UProjectileMovementComponent` **一个属性都不复制** |
| **③ 里面有没有"随机 / 算出来"的值？** | `FRandRange` / `RandRange` / 时间戳 / 指针 | ✅ `FRandRange` → 必须服务器算一次再复制 |

**三条都中 = 就是这个 bug。**

### 54.2 根因 ①：`UProjectileMovementComponent` 一个属性都不复制

引擎 `ProjectileMovementComponent.cpp` **没有重写 `GetLifetimeReplicatedProps`**
→ 组件上所有属性都是**纯本地**的：

```cpp
// ProjectileMovementComponent.h
:84   UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Homing)
      uint8 bIsHomingProjectile:1;                             // ← 没有 Replicated
:186  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Homing)
      float HomingAccelerationMagnitude;                       // ← 没有 Replicated
:193  UPROPERTY(VisibleInstanceOnly, BlueprintReadWrite, Category=Homing)
      TWeakObjectPtr<USceneComponent> HomingTargetComponent;   // ← 没 Replicated，还是弱指针
```

而追踪设置只在服务器的 `SpawnProjectiles` 里做过（客户端开局就 `return`）
→ 客户端那份投射物：`bIsHomingProjectile = false`、`HomingTargetComponent = nullptr` → **直线飞**。

### 54.3 根因 ②：`bReplicates` 和 `bReplicateMovement` 是【两层独立开关】

| 层级 | 开关 | 管什么 |
|---|---|---|
| **① Actor 级** | `bReplicates = true` | 这个 **Actor** 会不会被复制到客户端（**客户端能不能看到它**） |
| **② 属性级** | `UPROPERTY(Replicated)` + `DOREPLIFETIME` | 这个**属性**会不会跟着走 |

```
bReplicates = false                        → 客户端【根本看不到】火球
bReplicates = true，属性没标 Replicated      → 客户端看得到火球，但属性全是默认值  ← ★ 原来的状态
bReplicates = true，属性标了 Replicated      → 客户端看得到 + 拿到正确数据          ← ★ 修好后
```

引擎里 `AActor::InitializeDefaults()`（`Actor.cpp:116-136`）只设了 `bReplicates = false`，
**通篇没有给 `bReplicateMovement` 赋默认值**（`Actor.h:251` 的声明也没有初始化器）
→ 位域默认 0 = **false**。

> ★ **`bReplicates = true` 只让 Actor 被创建出来，并不代表它的"位置 / 属性"会同步。**

（`bReplicateMovement` 是"位置同步"的开关，方案 A 是"客户端本地也模拟"，**两者不要同时开**，会打架抖动。）



### 54.4 方案 A：复制「能重建状态的信息」，而不是「重建好的对象」

**核心思想：**

```
❌ 服务器把对象调好，指望复制过去      → 对象本身不可复制 → 失败
✅ 复制"能重建状态的数据" → 两端跑同一段组装逻辑 → 两端状态一致
```

**`My_ProjectileActor.h` 加 4 个复制属性：**

```cpp
	UPROPERTY(ReplicatedUsing = OnRep_HomingSetup) TObjectPtr<AActor> HomingTargetActor;  // 敌人
	UPROPERTY(ReplicatedUsing = OnRep_HomingSetup) FVector           HomingTargetLocation; // 地面点
	UPROPERTY(ReplicatedUsing = OnRep_HomingSetup) bool              bHomingEnabled;
	UPROPERTY(ReplicatedUsing = OnRep_HomingSetup) float             HomingAcceleration;  // ★ 服务器骰好的值
```

**`GetLifetimeReplicatedProps` 里注册这 4 个（`DOREPLIFETIME`）。**

**`ApplyHomingSetup()` —— 幂等的组装函数：**

```cpp
void AMy_ProjectileActor::ApplyHomingSetup()
{
	if (!ProjectileMovement) return;

	USceneComponent* TargetComp = nullptr;
	if (IsValid(HomingTargetActor))
	{
		TargetComp = HomingTargetActor->GetRootComponent();        // ① 敌人 → 根组件
	}
	else if (!HomingTargetLocation.IsNearlyZero())
	{
		if (!HomingTargetSceneComponent)                           // ★ 守卫：只创建一次
		{
			HomingTargetSceneComponent = NewObject<USceneComponent>(this);
		}
		HomingTargetSceneComponent->SetWorldLocation(HomingTargetLocation);
		TargetComp = HomingTargetSceneComponent;                   // ② 地面点 → 自建组件
	}

	ProjectileMovement->HomingTargetComponent = TargetComp;
	ProjectileMovement->bIsHomingProjectile = bHomingEnabled && (TargetComp != nullptr);
	ProjectileMovement->HomingAccelerationMagnitude = HomingAcceleration;
}
```

**`SpawnProjectiles`（服务器）只交"信息"，不再直接设组件：**

```cpp
	const bool bTrackActor = HomingTarget && HomingTarget->Implements<UMy_CombatInterface>();

	Projectile->HomingTargetActor    = bTrackActor ? HomingTarget : nullptr;
	Projectile->HomingTargetLocation = bTrackActor ? FVector::ZeroVector : ProjectileTargetLocation;
	Projectile->bHomingEnabled       = bLaunchHomingProjectile;
	// ★ 加速度是随机的：必须在服务器骰【一次】，把结果复制过去（客户端绝不要重骰）
	Projectile->HomingAcceleration   = FMath::FRandRange(HomingAccelerationMin, HomingAccelerationMax);

	Projectile->FinishSpawning(SpawnTransform);
```

**为什么"组件指针"不能直接复制？** 三个原因：

| 原因 | 说明 |
|---|---|
| ① 字段没标 `Replicated` | 引擎根本不会打包它 |
| ② 就算标了也是**弱指针** | `TWeakObjectPtr` 不能作为复制目标 |
| ③ **客户端根本没有这个对象** | `NewObject<USceneComponent>` 那行只在服务器跑 → 客户端不存在对应物 |

**所以复制"目标是谁 / 在哪"（`AActor*` + `FVector`），客户端自己造。**



### 54.5 ★ 客户端的调用时序：`OnRep` 与 `BeginPlay`（引擎证据）

| 端 | 时序 |
|---|---|
| **服务器** | `SpawnActorDeferred`（创建，**不** BeginPlay）→ 设属性 → `FinishSpawning` → `BeginPlay` → `ApplyHomingSetup()` **（1 次）** |
| **客户端** | 网络通道**重建** Actor → 填初始属性 → `PostReceivedBunch` → `OnRep` → `ApplyHomingSetup()` → `PostNetInit` → `BeginPlay` → `ApplyHomingSetup()` **（又 1 次）** |

**三条引擎证据：**

| # | 位置 | 内容 |
|---|---|---|
| ① | `DataReplication.cpp:1513-1531` | `PostReceivedBunch()` **无条件**调 `CallRepNotifies(true)` → **初始包也会触发 `OnRep`** |
| ② | `DataChannel.cpp:3181` → `:3195` | `PostReceivedBunch()` 在 **3181**，`PostNetInit()` 在 **3195** → **`OnRep` 一定在 `BeginPlay` 之前** |
| ③ | `DataChannel.cpp:3191` 注释 | *"After all properties have been initialized, call PostNetInit. **This should call BeginPlay() so initialization can be done with proper starting values.**"* |

**`AActor::PostNetInit()`（`Actor.cpp`）：**
```cpp
void AActor::PostNetInit()
{
	if (!HasActorBegunPlay())
	{
		const UWorld* MyWorld = GetWorld();
		if (MyWorld && MyWorld->HasBegunPlay())
		{
			DispatchBeginPlay();        // ← ★ 复制属性【应用完之后】才派发 BeginPlay
		}
	}
}
```

> ★ **记住这条引擎约定**：**动态生成的 Actor，客户端的 `BeginPlay` 在初始属性应用之后。**
> （但**关卡里摆放的** Actor 不走这条路 —— 客户端直接加载关卡。）

### 54.6 ★ 为什么 `OnRep` 会触发 3 次（而不是 1 次）

**`OnRep` 是按「发生变化的属性个数」触发的**（`RepLayout.cpp:4423` 逐属性 `AddUnique`，
`CallRepNotifies` 再逐个调它的 `RepNotifyFunc`）。
你 4 个属性**共用同一个回调函数** → 就按变化的个数调。

| 属性 | CDO 默认 | 追**地面点**时 | 变了？ | 追**敌人**时 | 变了？ |
|---|---|---|---|---|---|
| `HomingTargetActor` | `nullptr` | `nullptr` | ❌ | `Enemy` | ✅ |
| `HomingTargetLocation` | `(0,0,0)` | 地面点（非零） | ✅ | `(0,0,0)` | ❌ |
| `bHomingEnabled` | `false` | `true` | ✅ | `true` | ✅ |
| `HomingAcceleration` | `0.f` | `6500.f` | ✅ | `6500.f` | ✅ |
| | | | **3 次** | | **3 次** |

**两种分支都恰好 3 次**（这次实测日志也正好是 3 行 `OnRep`）。

### 54.7 组装函数必须【幂等】

客户端会跑 **4 次**（3 次 `OnRep` + 1 次 `BeginPlay`），服务器 1 次。

| 第几次 | 谁触发 | `ApplyHomingSetup` 做什么 |
|---|---|---|
| **1** | `OnRep_HomingSetup` | `if (!HomingTargetSceneComponent)` → **新建**组件 → 定位 → 设 3 个字段 |
| **2/3/4** | 其余 `OnRep` + `BeginPlay` | `if` 挡住 → **复用**同一组件 → 再用**同样的值**设一遍 |

**没有累加、没有副作用** → 跑 1 次和跑 4 次结果完全一样。

> ⚠️ **如果 `ApplyHomingSetup` 里有 `++`、`Add`、`NewObject` 而没有守卫，
> 多次调用就会出事**（比如造出 4 个追踪点组件）。
>
> **这就是为什么把它抽成一个"幂等"函数，让 `BeginPlay` + `OnRep` 都调它** ——
> 不管引擎在哪个时机回调、回调几次，结果都对。



### 54.8 ⚠️ 踩到的编译坑：`ENetMode` **不是 UENUM**

写诊断日志时想这样写：

```cpp
*UEnum::GetValueAsString(A->GetNetMode()),      // ❌ 编译报错
```

`UEnum::GetValueAsString(const EnumType)` 是个静态模板，里面有：

```cpp
template<typename EnumType>
FORCEINLINE static FString GetValueAsString(const EnumType EnumeratorValue)
{
	static_assert(TIsEnum<EnumType>::Value, "Should only call this with enum types");
	...
}
```

需要 `TIsEnum<T>` —— 也就是**必须是 UENUM**。
而 `ENetMode` 在 `EngineBaseTypes.h` 里是**裸的 `enum ENetMode`**（前面没有 `UENUM()`）
→ `TIsEnum<ENetMode>` 为 false → **`static_assert` 直接报错**。

**✅ 正确做法：手写 `switch`：**

```cpp
	const TCHAR* ModeStr = TEXT("?");
	switch (P->GetNetMode())
	{
	case NM_Standalone:      ModeStr = TEXT("Standalone");      break;
	case NM_DedicatedServer: ModeStr = TEXT("DedicatedServer"); break;
	case NM_ListenServer:    ModeStr = TEXT("ListenServer");    break;
	case NM_Client:          ModeStr = TEXT("Client");          break;
	default: break;
	}
```

（`ENetMode` 只用于 `AActor::GetNetMode()` 这类地方，**没有反射信息**。）



### 54.9 `#if ENABLE_DRAW_DEBUG` 与 `UKismetSystemLibrary::DrawDebugXxx` 的区别

| | **全局函数版**（`DrawDebugHelpers.h`） | **蓝图库版**（`UKismetSystemLibrary`） |
|---|---|---|
| 写法 | `DrawDebugSphere(GetWorld(), Center, ...)` | `UKismetSystemLibrary::DrawDebugSphere(this, Center, ...)` |
| 声明 | `DrawDebugHelpers.h:17-231`，**被 `#if ENABLE_DRAW_DEBUG` 包着** | `KismetSystemLibrary.h`，**永久存在，没包** |
| **调用处要 `#if` 吗** | ✅ **必须** | ❌ **不用** |
| Shipping 里 | 符号**不存在** → 不加宏就 **LNK2019** | 函数**存在但是空实现** → 什么都不画 |
| 要 include | `DrawDebugHelpers.h` | `Kismet/KismetSystemLibrary.h` |
| 蓝图能用 | ❌ | ✅（`BlueprintCallable` + `meta=(DevelopmentOnly)`） |

**引擎证据**（`KismetSystemLibrary.cpp`）—— 宏搬进了**函数体内部**：

```cpp
void UKismetSystemLibrary::DrawDebugLine(const UObject* WorldContextObject, ...)
{
#if ENABLE_DRAW_DEBUG                       // ★ 宏在函数体内，不在声明处
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		::DrawDebugLine(World, LineStart, LineEnd, Color.ToFColor(true), false, LifeTime, SDPG_World, Thickness);
	}                                      // ↑ :: 就是在调全局版
#endif
}
```

> **一句话**：全局版**声明本身被裁掉** → 调用处必须自己加 `#if`；
> 蓝图库版把 `#if` 藏进函数体 → **调用处不用管**。



### 54.10 诊断日志模板（可直接抄）

**一条日志看清「哪个端 / 哪个实例 / 追踪生效没有」：**

```cpp
static void LogHomingState(const AMy_ProjectileActor* P, const TCHAR* Phase)
{
	if (!P) return;
	// ENetMode 不是 UENUM → 手写 switch（见 54.8）
	const TCHAR* RoleStr = TEXT("?");
	switch (P->GetLocalRole())
	{
	case ROLE_Authority:       RoleStr = TEXT("Authority");       break;
	case ROLE_AutonomousProxy: RoleStr = TEXT("AutonomousProxy"); break;
	case ROLE_SimulatedProxy:  RoleStr = TEXT("SimulatedProxy");  break;
	default: break;
	}
	// ... ModeStr 同理 ...

	const UProjectileMovementComponent* PM = P->ProjectileMovement;
	UE_LOG(LogAura, Warning,
		TEXT("[Homing] %-9s | %-6s %-14s Role=%-15s | %-26s | Homing=%d Accel=%7.1f Sim=%d | TgtActor=%-18s TgtComp=%-24s TgtLoc=%s MyLoc=%s"),
		Phase, P->HasAuthority() ? TEXT("SERVER") : TEXT("CLIENT"), ModeStr, RoleStr, *P->GetName(),
		PM ? (PM->bIsHomingProjectile ? 1 : 0) : -1,
		PM ? PM->HomingAccelerationMagnitude : -1.f,
		PM ? (PM->bSimulationEnabled ? 1 : 0) : -1,
		*GetNameSafe(P->HomingTargetActor.Get()),
		*GetNameSafe(PM ? PM->HomingTargetComponent.Get() : nullptr),
		*P->HomingTargetLocation.ToCompactString(),
		*P->GetActorLocation().ToCompactString());
}
```

**调用点故意放在 `ApplyHomingSetup()`【之后】** —— 这样日志里的状态才是**组装完成后**的真实状态。

另外可以画个红球做**可视化**验证（在追踪点画，两端应该重合）：

```cpp
#if ENABLE_DRAW_DEBUG
	if (TargetComp)
	{
		DrawDebugSphere(GetWorld(), TargetComp->GetComponentLocation(), 60.f, 12, FColor::Red, false, 5.f);
	}
#endif
```



### 54.11 实测日志解读（修复成功的样子）

```
[Homing] BeginPlay | SERVER ListenServer Role=Authority       | My_BP_FireBoltActor_C_0 | Homing=1 Accel=6500.0 Sim=1 | TgtActor=None TgtComp=SceneComponent_0 TgtLoc=...
[Homing] OnRep     | CLIENT Client       Role=SimulatedProxy  | My_BP_FireBoltActor_C_0 | Homing=1 Accel=6500.0 Sim=1 | TgtActor=None TgtComp=SceneComponent_0 TgtLoc=...
[Homing] OnRep     | CLIENT Client       Role=SimulatedProxy  | ... 同上 ...
[Homing] OnRep     | CLIENT Client       Role=SimulatedProxy  | ... 同上 ...
[Homing] BeginPlay | CLIENT Client       Role=SimulatedProxy  | ... 同上 ...
```

| 检查项 | 预期 | 说明 |
|---|---|---|
| 服务器行数 | **1**（只有 `BeginPlay`） | ✅ |
| 客户端行数 | **4**（`OnRep`×3 → `BeginPlay`） | ✅ 见 54.6 / 54.5 |
| **客户端 `Homing`** | **`1`** | ★ **这次修复的核心** |
| **两端 `Accel`** | **必须相同**（如都是 `6500.0`） | ★ 证明随机值复制成功、客户端没重骰 |
| `TgtActor=None` | 追地面点分支 | `TgtComp` 会是各自 `NewObject` 的 `SceneComponent_0`（**两端同名只是巧合**） |
| `TgtActor=BP_EnemyBase_C_0` | 追敌人分支 | `TgtComp` 是敌人的根组件 |

> ⚠️ **名字分不出端** —— 实测服务器那行也是 `..._C_0`。
> **必须看 `NM_ListenServer` / `NM_Client` 和 `Role`。**

### 54.12 一句话总结

**网络复制的是「属性的值」，不是「你执行过的代码」。**

> 你原来的写法：服务器**直接改组件的运行时状态** →
> 那段代码客户端不执行、改出来的状态也从不会被发过去。
>
> 正确的写法：**复制"能重建状态的数据"（`AActor*` + `FVector` + 骰好的数值），
> 让两端跑同一段幂等的组装逻辑。**

**三步定位法**：① 两端都执行吗 → ② 是 `Replicated` 属性吗 → ③ 有随机值吗。

**时序**：服务器 `BeginPlay` 1 次；客户端 `OnRep`×N（N = 变化的属性个数）→ `BeginPlay` 1 次。
**`OnRep` 一定在 `BeginPlay` 之前**（`DataChannel.cpp:3181 → 3195`）。

**随机值（`FRandRange`）必须服务器算一次再复制** —— 否则两端轨迹不同，这跟"同步"是两回事。

---

## 五十五、ASC 输入三入口（Pressed / Held / Released）与任务回调时序

> 起因：`AbilityInputTagPressed/Held/Released` 这三个函数为什么这么写？
> 为什么激活写在 `Held` 里？`InvokeReplicatedEvent` 到底干什么？
> `if (IsActive())` 在首次按下时不是永远为假吗？

### 55.1 三个入口的触发时机

绑定见 `AuraInputComponent.h:31-44`（`BindAbilityActions`）：

| Enhanced Input 事件 | 语义 | 绑定函数 | 调用次数 |
|---|---|---|---|
| `ETriggerEvent::Started` | **按下瞬间**（边沿） | `AbilityInputTagPressed` | **一次** |
| `ETriggerEvent::Triggered` | **按住期间**（电平） | `AbilityInputTagHeld` | **每帧一次** |
| `ETriggerEvent::Completed` | **松开瞬间**（边沿） | `AbilityInputTagReleased` | **一次** |

**记住"边沿 vs 电平"，后面所有问题都从这里解释。**

### 55.2 每个函数实际做什么

| 教程函数 | 调用的引擎函数 | `Spec.InputPressed` | 转发钩子 | 广播事件 |
|---|---|---|---|---|
| `AbilityInputTagPressed` | `AbilitySpecInputPressed` | → **true** | 仅 `IsActive()` 时 | `InputPressed`（仅 `IsActive()` 时） |
| `AbilityInputTagHeld` | `AbilitySpecInputPressed` | → **true**（**不是 false**！） | 仅 `IsActive()` 时（**每帧**） | ❌ **不广播** |
| `AbilityInputTagReleased` | `AbilitySpecInputReleased` | → **false** | 仅 `IsActive()` 时 | `InputReleased`（仅 `IsActive()` 时） |

> ★ **把标记设回 `false` 的是 `Released`，不是 `Held`。**
> `Pressed` 和 `Held` 调的是**同一个函数** `AbilitySpecInputPressed`。

### 55.3 底层就两个机制，一定要分清

```
① 标记 Spec.InputPressed（电平 / 状态："按键现在按着没有"）
     AbilitySpecInputPressed  → true
     AbilitySpecInputReleased → false
   谁读：WaitInputPress / WaitInputRelease 的 bTestAlreadyXxx 检测
         （蓝图节点上的 Test Already Pressed / Test Already Released 勾选框）
   ★ Task 只在【自己 Activate() 的那一刻】读一次这个标记（快照），之后不再读！
   解决："Task 开始等的时候，按键【已经】是按住状态了"

② 事件 InvokeReplicatedEvent（边沿 / 一次性："刚刚按/松了一下"）
     广播给注册了委托的 AbilityTask
     （AbilityTask_WaitInputPress / _WaitInputRelease 内部监听的就是它）
   解决："Task 开始等【之后】，按键才按/松"
```

**它们解决的是两个不同时间窗的问题，不是"谁补谁"。**

### 55.4 AbilityTask 内部的两条路

`AbilityTask_WaitInputPress.cpp:55-80`：

```cpp
void UAbilityTask_WaitInputPress::Activate()
{
	// ★ 路径 A：只在【这一刻】读一次标记（快照）
	if (bTestInitialState && IsLocallyControlled())
	{
		FGameplayAbilitySpec* Spec = Ability->GetCurrentAbilitySpec();
		if (Spec && Spec->InputPressed)
		{
			OnPressCallback();      // 立刻回调
			return;                 // ★ 直接结束，【不注册委托】
		}
	}

	// ★ 路径 B：注册委托，之后一直等事件
	DelegateHandle = ASC->AbilityReplicatedEventDelegate(InputPressed, ...)
	                    .AddUObject(this, &UAbilityTask_WaitInputPress::OnPressCallback);
}
```

| 条件 | 走哪条 |
|---|---|
| 蓝图勾了 **`Test Already Pressed` / `Test Already Released`** | 先走 A（命中就结束），**没命中才**走 B |
| **没勾** | **只走 B**（标记完全不参与） |

> `WaitInputPress` 头文件原话：*"**Will return 0 if input was already down.**"*

### 55.5 为什么"激活"写在 `Held` 里，不写在 `Pressed` 里

**`Pressed` 只有一次机会；`Held` 每帧都有机会。**

技能激活**可能失败**，原因大多是**暂时**的：

| 失败原因 | 持续多久 |
|---|---|
| 冷却还没走完 | 剩几秒 |
| 蓝 / 血不够 | 等到回蓝 |
| 被 `ActivationBlockedTags` 挡住 | 状态持续期间 |
| 正在播别的技能 | 动画时长 |

**只在 `Pressed` 激活 → 那一次失败就得松手重按**；
**写在 `Held` → 每帧重试 → "按住不放，冷却一结束就自动放出来"。**

而 `if (!IsActive())` 这个守卫保证技能进入激活后**不会重复激活**。

> **火球实测**：按住 LMB，冷却一结束就自动再射一发。

### 55.6 为什么 `Held` 里【不】广播事件

`InvokeReplicatedEvent` 是**一次性事件**语义，而 `Held` 每帧调用：

- 每帧广播 → `WaitInputPress` 的委托每帧触发一次，逻辑全乱
- 其中的 `ServerSetReplicatedEvent` 是 **Reliable RPC**，每帧发一个**会把网络打爆**

而"按住"这个**持续状态**已经由 ① 的标记表达了，不需要重复发事件。

### 55.7 `Held` 里为什么也要调 `AbilitySpecInputPressed`？

引擎实现（`AbilitySystemComponent_Abilities.cpp:2575-2594`）：

```cpp
void UAbilitySystemComponent::AbilitySpecInputPressed(FGameplayAbilitySpec& Spec)
{
	Spec.InputPressed = true;                       // ① 打标记
	if (Spec.IsActive())
	{
		// The ability is active, so just pipe the input event to it
		if (NonInstanced) { Spec.Ability->InputPressed(...); }
		else { for (Instance : Spec.GetAbilityInstances()) Instance->InputPressed(...); }   // ② 转发
	}
}
```

**它干两件事：① 打标记 ② 转发钩子。**

| 场景 | 效果 |
|---|---|
| 普通流程（`Pressed` 已设过标记） | **对标记冗余** |
| 技能激活后每帧 | ★ **每帧把"按住"喂给技能实例的 `InputPressed()` 钩子** |
| `Pressed` 被 `Player.Block.InputPressed` 挡掉 | 只有 `Held` 能补上标记 |

> **教程把三个入口都写成"先同步输入状态，再决定动作"** —— 统一、防御式，代价是每帧一个 bool 赋值。

### 55.8 【转发钩子】是干什么的 —— 引擎自己的例子

`GameplayAbility.h:385-389`：

```cpp
/** Input binding stub. */
virtual void InputPressed(...) {};
/** Input binding stub. */
virtual void InputReleased(...) {};
```

**空实现，留给 C++ 子类 override。** 引擎自己就 override 了一个
（`GameplayAbility_CharacterJump.cpp:36-42`）：

```cpp
void UGameplayAbility_CharacterJump::InputReleased(...)
{
	if (ActorInfo != NULL && ActorInfo->AvatarActor != NULL)
	{
		CancelAbility(Handle, ActorInfo, ActivationInfo, true);   // ★ 松开跳跃键 → 取消技能
	}
}
```

→ **可变高度跳跃：按住跳得高，松手就停。**

> ⚠️ **这是普通 C++ `virtual`，不是 `UFUNCTION`** → 不需要 `_Implementation`，蓝图中也 **override 不了**。

### 55.9 `Pressed` 里 `if (IsActive())` 什么时候才为真 —— 通道 A / B 的关系

**首次按下时它确实是 `false`**（激活发生在下一帧的 `Held`），所以那次广播不执行 —— **这是正常的**。

它真正生效的场景是：**「按下」发生在技能激活【之后】**

| 场景 | 说明 |
|---|---|
| 技能被别的方式激活（被动 / 别的技能 / GameplayEvent）之后，才等玩家按一下 | 那次按下就是"技能的第二次按键周期" |
| 技能还活着时玩家**松开再按**（二段输入） | 蓄力技 / 持续施法 |

> **为什么非它不可**：`Held` 从不广播，`Spec.InputPressed` 标记 Task 又只在创建时读一次
> → **第二次按下没有任何其他机制能通知到 Task**。



### 55.10 引擎的"标准答案"：`AbilityLocalInputPressed`

`AbilitySystemComponent_Abilities.cpp:2483-2511`（**一个函数干完所有事**）：

```cpp
ABILITYLIST_SCOPE_LOCK();
for (FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
{
	if (Spec.InputID == InputID)
	{
		if (Spec.Ability)
		{
			Spec.InputPressed = true;                       // ① 【无条件】设标记
			if (Spec.IsActive())
			{
				if (Spec.Ability->bReplicateInputDirectly && IsOwnerActorAuthoritative() == false)
				{
					ServerSetInputPressed(Spec.Handle);
				}
				AbilitySpecInputPressed(Spec);              // ② 已激活 → 转发钩子
				InvokeReplicatedEvent(InputPressed, ...);   // ③ 已激活 → 广播事件
			}
			else
			{
				TryActivateAbility(Spec.Handle);            // ④ 未激活 → 激活
			}
		}
	}
}
```

**教程就是把引擎这一个函数，按"边沿 / 电平"拆成了两个入口**
（`Pressed` 拿走 ①②③，`Held` 拿走 ①②④ 并去掉 ③）。

> 注意引擎把 `Spec.InputPressed = true` **单独写成一行（①）**，
> 而 `AbilitySpecInputPressed`（②）放在 `IsActive()` 里 ——
> **说明引擎认为 ② 的主要价值是"转发钩子"，不是设置标记。**

### 55.11 ⚠️ 三个函数漏了 `FScopedAbilityListLock`

教程 `AuraAbilitySystemComponent.cpp:81 / 98 / 115` 三个函数都有：

```cpp
	FScopedAbilityListLock ActiveScopeLoc(*this);
```

**而 `My_AuraAbilitySystemComponent.cpp` 这三处没有**（文件里其它地方有，`:394` 还写着
"FScopedAbilityListLock 是遍历 ActivatableAbilities 时必须加的锁"）。

**为什么这里也需要**：`Held` 的循环体里调了 `TryActivateAbility`，
它会改动 `ActivatableAbilities` 数组（`InstancedPerExecution` 会往 Spec 的实例数组里加东西）
→ **迭代器失效 / 数组重分配 → 崩溃或跳过**。

**建议补上（3 行）。**

### 55.12 一句话总结

> **三个函数各干一件事：**
> - **`Pressed`** → 标记 `true`（+ 已激活时广播 `InputPressed` 事件）
> - **`Held`** → 标记 `true`（+ 已激活时每帧转发钩子）；**不广播事件**
> - **`Released`** → 标记 **`false`**（+ 已激活时广播 `InputReleased` 事件）
>
> **Task 两条路：**
> - **① 标记路** —— 只在 `Activate()` **那一刻读一次**（快照），要勾 `Test Already *` 才走
> - **② 委托路** —— 注册委托，之后靠 `InvokeReplicatedEvent` 广播触发
>
> **标记管"你开始等的时候按键是什么状态"，事件管"你等的过程中按键发生了什么"。**
>
> **激活写在 `Held`** 是为了"每帧重试 → 按住不放，一能放就放"。

---

## 五十六、GameplayCue 的网络模型：预测与广播的双触发陷阱

> **背景**：Electrocute（电磁炮）用了一个 GameplayCue `GameplayCue.My_ShockLoop`。
> `On Active` 里 `Spawn System Attached` 生成一个 **Infinite 的 Niagara 光束**，`On Remove` 里 `Destroy Component` 销毁它。
>
> **现象**：
> - **服务器（主机）施法** → 光束正常消失 ✅
> - **客户端施法** → **客户端画面上光束永久残留** ❌，但服务器画面上消失了
>
> **直觉猜测**：「是不是 Niagara 没复制？」
>
> **结论**：**不是。Niagara 本来就不该复制，这是设计。**
> 真正的 bug 是 —— **客户端跑了 2 次 `On Active`，却只跑了 1 次 `On Remove`**。

---



### 56.1 ★ 核心结论：复制的是「事件」，不是「特效」

先纠正一个最根本的认知：

> **GameplayCue 复制的不是 Niagara 组件，而是「cue 事件」。**
> **每一台机器各自在本地 spawn 自己的一份特效。**

所以：

```
服务器看到的 Niagara  ≠  客户端看到的 Niagara
         ↑                        ↑
    服务器本地 spawn          客户端本地 spawn
```

**这是两个完全不同的对象。服务器那个消失了，跟客户端那个没有任何关系。**

#### 源码证据 ①：Cue Actor 是各端【本地 Spawn】的

```cpp
// GameplayCueManager.cpp:498
SpawnedCue = World->SpawnActor<AGameplayCueNotify_Actor>(CueClass,
                TargetActor->GetActorLocation(), TargetActor->GetActorRotation(), SpawnParams);
```

不是复制过来的 Actor，是**每台机器的 `UWorld` 自己造出来的**。

#### 源码证据 ②：cue 列表会复制给所有人

```cpp
// AbilitySystemComponent.cpp:1609-1614
FDoRepLifetimeParams Params;                       // Condition 默认 COND_None
Params.bIsPushBased = true;
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, ActiveGameplayCues, Params);   // ← 所有人
...
Params.Condition = COND_SkipOwner;
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, MinimalReplicationGameplayCues, Params);
```

#### 源码证据 ③：服务器 Add 时广播一个「多播事件」

```cpp
// AbilitySystemComponent.cpp:1310  AddGameplayCue_Internal
if (IsOwnerActorAuthoritative())
{
    bool bWasInList = HasMatchingGameplayTag(GameplayCueTag);

    bIsNetDirty = true;
    ForceReplication();
    GameplayCueContainer.AddCue(GameplayCueTag, ScopedPredictionKey, GameplayCueParameters);  // 只入数组，不播事件

    {
        FPredictionKey PredictionKeyForRPC = ScopedPredictionKey;
        ...
        // 调用多播 RPC，让所有客户端【本地】跑一次 OnActive
        if (IAbilitySystemReplicationProxyInterface* ReplicationInterface = GetReplicationInterface())
        {
            ReplicationInterface->Call_InvokeGameplayCueAdded_WithParams(GameplayCueTag, PredictionKeyForRPC, GameplayCueParameters);
        }
    }

    if (!bWasInList)
    {
        InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::WhileActive, GameplayCueParameters);
    }
}
```

⚠️ **注意 `FActiveGameplayCueContainer::AddCue` 本身【不播任何事件】**（`GameplayCueInterface.cpp:220-237`），它只做两件事：把 cue 塞进数组 + `UpdateTagMap(Tag, 1)`。

**所以服务器端 `OnActive` 的唯一来源，就是那个多播 RPC 在服务器本地也执行了一次。**

---



### 56.2 ★ 客户端的 `OnRemove` 只有【一条路】能走到

这是整个问题的关键。

```cpp
// AbilitySystemComponent.cpp:1378
void UAbilitySystemComponent::RemoveGameplayCue_Internal(const FGameplayTag GameplayCueTag, FActiveGameplayCueContainer& GameplayCueContainer)
{
    if (IsOwnerActorAuthoritative())                       // ← 只有服务器进得来
    {
        bool bWasInList = HasMatchingGameplayTag(GameplayCueTag);

        bIsNetDirty = true;
        ForceReplication();
        GameplayCueContainer.RemoveCue(GameplayCueTag);    // 数组变化 → 复制给客户端

        if (bWasInList)
        {
            FGameplayCueParameters Parameters;
            InitDefaultGameplayCueParameters(Parameters);
            InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::Removed, Parameters);   // :1395 服务器本地
        }
        // Don't need to multicast broadcast this, ActiveGameplayCues replication handles it   :1397
    }
    else if (ScopedPredictionKey.IsLocalClientKey())       // ← 客户端几乎永远进不来
    {
        GameplayCueContainer.PredictiveRemove(GameplayCueTag);
    }
}
```

⚠️⚠️ **客户端在 `EndAbility` 里调用的 `RemoveGameplayCue` 是【空操作】** —— 因为 `EndAbility` 时没有预测窗口，`ScopedPredictionKey.IsLocalClientKey()` 为假。

那客户端靠什么触发 `OnRemove`？**只有 FastArray 的复制删除通知**：

```cpp
// GameplayCueInterface.cpp:182
void FActiveGameplayCue::PreReplicatedRemove(const struct FActiveGameplayCueContainer &InArray)
{
    if (!InArray.Owner) { return; }

    // We don't check the PredictionKey here like we do in PostReplicatedAdd. PredictionKey tells us
    // if we were predictely created, but this doesn't mean we will predictively remove ourselves.
    if (bPredictivelyRemoved == false)                     // ← ⚠️ 这个标志会让复制删除被【整个跳过】
    {
        InArray.Owner->UpdateTagMap(GameplayCueTag, -1);
        InArray.Owner->InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::Removed, Parameters);
    }
}
```

#### 还有一道「一次性闸门」

```cpp
// GameplayCueNotify_Actor.cpp:195-212   HandleGameplayCue 开头
// Handle multiple event gating
{
    if (EventType == EGameplayCueEvent::OnActive && !bAllowMultipleOnActiveEvents && bHasHandledOnActiveEvent)
    {
        return;
    }
    ...
    if (EventType == EGameplayCueEvent::Removed && bHasHandledOnRemoveEvent)
    {
        return;                                            // ← 每个 Cue 实例的 OnRemove 只跑一次
    }
}
```

> `bAutoDestroyOnRemove = false`、`bAllowMultipleOnActiveEvents = true` 是构造函数默认值（`:29` / `:33`）。

**结论：无论 `On Active` 跑了多少次，`On Remove` 永远只跑一次。**
→ **`On Active` 跑了 N 次，就有 N-1 个对象永远没人销毁。**

---



### 56.3 ★ 实测数据：一次客户端施法，客户端 `On Active` 跑了 2 次

> ⚠️ **前提（2026-10-07 补充）**：本节这次实验的 cue 是加在**自己**身上的（Target = self / `On Owner`），所以客户端能预测。
> 如果把 cue 改到**敌人**身上，客户端进不了预测分支，`On Active` 只会跑 1 次 —— 见第 57 章 57.5 / 57.7。

在 `My_GC_ShockLoop` 的 `On Active` / `On Remove` 开头各加一个 `Print String`：

```
[ON ACTIVE] IsServer={0}  HasAuth={1}
[ON REMOVE] IsServer={0}  HasAuth={1}  BeamValid={2}
```

在 **Listen Server + 1 Client** 下从客户端放 Electrocute，屏幕输出（PIE 会自动加 `Server:` / `Client 1:` 前缀）：

```
Server:   [ON Remove]  IsServer=true   HasAuth=true
Client 1: [ON Remove]  IsServer=false  HasAuth=true
Client 1: [ON ACTIVE]  IsServer=false  HasAuth=true
Server:   [ON ACTIVE]  IsServer=true   HasAuth=true
Client 1: [ON ACTIVE]  IsServer=false  HasAuth=true
```

#### 把循环展开就看明白了

每次客户端施法产生的固定序列（5 条消息）：

```
① Ca  Client  [ON ACTIVE]   ← 客户端【预测】路径
② Sa  Server  [ON ACTIVE]   ← 服务器权威 Add，多播在本地也执行一次
③ Ca  Client  [ON ACTIVE]   ← 服务器多播到达客户端   ⚠️ 多出来的这一次
        ...技能持续期间...
④ Sr  Server  [ON Remove]
⑤ Cr  Client  [ON Remove]   ← 只销毁了 ③ 那个 Niagara
   ↑ ① 那个永久残留 ❌
```

|  |  |  |
| --- | --- | --- |
**循环串**：`Ca Sa Ca Sr Cr | Ca Sa Ca Sr Cr | …`

| 截到的 5 行窗口 | 对应位置 |
|---|---|
| `Sa Ca Ca Sa Ca`（只打了 Active 时） | 位置 2–6 ✅ |
| `Sr Cr Ca Sa Ca`（加上 Remove 后） | 位置 4–8 ✅ |

两次截图都严丝合缝 —— **诊断成立。**

#### 每次客户端施法的统计

| 端 | `On Active` | `On Remove` | Niagara 结果 |
|---|---|---|---|
| **Server** | 1 | 1 | ✅ 干净 |
| **Client 1** | **2** ⚠️ | **1** | ❌ **剩一个** |

---



### 56.4 为什么会多出 ③：多播 RPC 的「吸收」机制失效了

多播 RPC 在客户端执行时，本来有一道「吸收」判断，避免和本地预测重复播放：

```cpp
// AbilitySystemComponent.cpp:1468
void UAbilitySystemComponent::NetMulticast_InvokeGameplayCueAdded_WithParams_Implementation(
    const FGameplayTag GameplayCueTag, FPredictionKey PredictionKey, FGameplayCueParameters Parameters)
{
    // If server generated prediction key and auto proxy, skip this message.
    bool bIsMixedReplicationFromServer = (ReplicationMode == EGameplayEffectReplicationMode::Mixed
                                          && PredictionKey.IsServerInitiatedKey()
                                          && AbilityActorInfo->IsLocallyControlledPlayer());

    if (IsOwnerActorAuthoritative() || (PredictionKey.IsLocalClientKey() == false && !bIsMixedReplicationFromServer))
    {
        InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::OnActive, Parameters);   // ← 认领失败就再跑一次
    }
}
```

**客户端要被"吸收"掉，必须 `PredictionKey.IsLocalClientKey() == true`** —— 也就是广播里带的 key 必须能被客户端认出「这是我自己的预测 key」。

而这个 key 在服务器发出前会被改写：

```cpp
// AbilitySystemComponent.cpp:1323-1343
FPredictionKey PredictionKeyForRPC = ScopedPredictionKey;
if (ReplicationMode == EGameplayEffectReplicationMode::Mixed)
{
    if (GameplayCueContainer.bMinimalReplication)
    {
        PredictionKeyForRPC = FPredictionKey::CreateNewServerInitiatedKey(this);
    }
    else
    {
        // Its ok to just throw out a server replicated prediction key ...
        if (ScopedPredictionKey.IsServerInitiatedKey())
        {
            PredictionKeyForRPC = FPredictionKey();        // ← 清成【无效 key】
        }
    }
}
```

> **失效条件**：只要 cue 是在**预测窗口之外**添加的（例如放在 `WaitGameplayEvent` 的回调里 —— 本项目 `My_GA_Electrocute` 正是用 `My_Event.Montage.Electrocute` 事件触发），
> 服务器那边的 `ScopedPredictionKey` 已经不是客户端激活时那个 key（或是服务器发起的 key）→ 发出去的是**无效 key**
> → 客户端 `IsLocalClientKey()` 为假 → **吸收失败 → 第二次 `On Active`**。

---

### 56.5 为什么「服务器施法」就正常？

因为 **服务器施法时，客户端没有预测路径**：

| 谁施法 | 客户端有没有预测 | 客户端的 `On Active` 次数 |
|---|---|---|
| **服务器（主机）** | ❌ 没有（不是它的能力） | **1**（只收到广播） |
| **客户端** | ✅ 有（`LocalPredicted`） | **2**（预测 1 + 广播 1） |

**只有客户端自己施法时才会走预测路径 → 才会多一次 → 才会残留。**
这正是现象"服务器施法没事、客户端施法就残留"的根本原因。

---

### 56.6 ⚠️ 踩坑：`Has Authority` 对 Cue Actor **恒为 `true`**

调试图里客户端那几行 `HasAuth=true` 不是 bug，是**必然**：

```cpp
// Actor.h:4297
FORCEINLINE_DEBUGGABLE bool AActor::HasAuthority() const
{
    return (GetLocalRole() == ROLE_Authority);
}
```

`AGameplayCueNotify_Actor` 是各端 **`World->SpawnActor` 本地造**的（`GameplayCueManager.cpp:498`）。
**本地 Spawn 出来的 Actor，在它自己的世界里 `Role == ROLE_Authority`。**

> ⚠️ **所以 `Has Authority` 对 GameplayCue Actor 完全没有区分能力，在每一台机器上都是 `true`。**

✅ **正确的判据是 `Is Server`**（世界级，不是 Actor 级）：

| 机器 | `Is Server` | `Has Authority`（Cue Actor 上） |
|---|---|---|
| Listen Server 主机 | `true` | `true` |
| 远程客户端 | `false` | **`true`** ⚠️ 陷阱 |
| 专用服务器 | `true` | `true` |

---



### 56.7 ⚠️ 踩坑：蓝图里**没有** `Get Net Mode` / `Get Local Role`

这两个名字是 **C++ 侧**的叫法，蓝图里**不存在**：

```cpp
// EngineBaseTypes.h:827  —— 注意：上面【没有】 UENUM()
enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client, NM_MAX, };

// Actor.h:2809  —— 注意：上面【没有】 UFUNCTION()
ENetMode GetNetMode() const;

// Actor.h:684-687  —— Role 在 private 区，且没有 BlueprintReadOnly
private:
    UPROPERTY(Replicated, VisibleInstanceOnly, Category=Networking)
    TEnumAsByte<enum ENetRole> Role;
```

- `ENetMode` 不是 `UENUM` → 蓝图没有这个类型 → **没有 `Get Net Mode` 节点**
- `GetNetMode()` 没有 `UFUNCTION` → 不反射进蓝图
- `Role` 是 `private` 且无 `BlueprintReadOnly` → **没有 `Get Local Role` 节点**

#### 蓝图里【真正能用】的网络判断节点

| 节点名 | 出处 |
|---|---|
| **`Is Server`** | `KismetSystemLibrary.h:213` `UFUNCTION(BlueprintPure)` |
| **`Has Authority`** | `Actor.h:1648` `UFUNCTION(BlueprintCallable, Category="Networking")` |
| `Is Dedicated Server` | `KismetSystemLibrary.h:217` |
| `Is Standalone` | `KismetSystemLibrary.h:221` |

---



### 56.8 调试打印的正确姿势

> 目的：回答两个问题 —— **「这台机器是哪个端？」** 和 **「这个事件跑了几次？」**

在 `My_GC_ShockLoop` 的 `On Active` / `On Remove` 开头插 `Print String`：

```
On Active 执行输出 ──► Print String ──► (原来的 Spawn System Attached)
```

字符串用 **`Format Text`** 节点拼（`Format` 框里写模板，`{0}` `{1}` 会自动长出引脚）：

| 事件 | 模板 | 引脚接什么 |
|---|---|---|
| `On Active` | `[ON ACTIVE] IsServer={0}  HasAuth={1}` | `0`←`Is Server`；`1`←`Has Authority` |
| `On Remove` | `[ON REMOVE] IsServer={0}  HasAuth={1}  BeamValid={2}` | `0`←`Is Server`；`1`←`Has Authority`；`2`←`Is Valid`(输入接 `Beam System` 变量) |

`Format Text` 的输出（`Text`）拖到 `Print String` 的 `In String`（`String`）时，UE 会自动插一个 `To String (Text)` 转换节点。

`Print String` 上记得把 **`Duration` 调成 5.0**（默认 2 秒容易看漏）。

#### 读法

| 读数 | 含义 |
|---|---|
| `IsServer=true` | 这一行来自**服务器**世界 |
| `IsServer=false` | 这一行来自**客户端**世界 |
| 同一个世界里 `[ON ACTIVE]` 出现 **2 次** | ⚠️ 特效被 spawn 了两次 |
| `[ON REMOVE]` 只出现 **1 次** | `bHasHandledOnRemoveEvent` 闸门 → 只销毁一个 |
| `BeamValid=true` | `On Remove` 时成员变量还有效（但**不代表场景里没别的残留**）|

> **PIE 提示**：Listen Server 模式下，两端的 `Print String` 都会打到同一个屏幕缓冲区，引擎会自动加 `Server:` / `Client 1:` 前缀，所以**一张截图就能看到两端的全部输出**。

---

### 56.9 修复：让 `On Active` 幂等

**核心思路：不要假设 `On Active` 只跑一次。每次进 `On Active`，先把上一轮的产物清掉。**

```
On Active
  │
  ├─► Branch ( Condition = Is Valid (Beam System) )
  │        └─ True ──► Destroy Component ( Target = Beam System )
  │
  ├─► (汇合) Spawn System Attached ──► SET Beam System
  │
  └─► Set Niagara Variable (Vectors) ...
```

**走一遍**：

| 步骤 | 发生什么 |
|---|---|
| ① 客户端 `On Active` | `Beam System` 空 → 直接 Spawn → `Beam System` = Niagara ① |
| ③ 客户端 `On Active`（第二次） | `Is Valid(Beam System)` 为真 → **先销毁 ①** → Spawn ② |
| ⑤ 客户端 `On Remove` | 销毁 ② |
| 结果 | **无残留** ✅ |

---



### 56.10 三种修复方案对比

| 方案 | 改动量 | 稳健性 | 说明 |
|---|---|---|---|
| **A. `On Active` 幂等** | ⭐ 最小（加 1 个 Branch + 1 个 Destroy） | 好 | **推荐先做这个**，直击根因 |
| **B. 用数组存所有 spawned 组件** | 中 | 更好 | 新增 `TArray<NiagaraComponent*> SpawnedBeams`，`On Active` 里 `Add`，`On Remove` 里 `For Each Loop` → `Destroy Component`。**有多少清多少** |
| **C. 改成「组件式 Cue」** | 较大（重构） | 最好 | 不用运行时 `Spawn`，直接在蓝图 Components 面板加 Niagara 组件；`On Active` → `Activate()`，`On Remove` → `Deactivate()`，Class Defaults 勾 **`Auto Destroy on Remove`**。**结构上不可能产生第二个对象** |
| **D. 交给 GameplayEffect 管** | 中 | 好 | 建 `GE_ShockLoop`（Infinite），把 cue 填进 `GameplayCues` 数组并勾 `WhileActive`，GA 里 `ApplyGameplayEffect`。加/删 cue 由引擎的 GE 生命周期驱动，网络路径最成熟 |

> ⚠️ **方案 B 有个前提**：`Get Components By Class` 只能找到**挂在 Cue Actor 自己身上**的组件。
> 本项目的光束是 attach 到**敌人的 Mesh**（`TargetAttachComponent`）上的，所以方案 B 需要改成把组件 attach 到 `self`，或者老实维护数组。
> 方案 C 天然满足这个前提。

---

### 56.11 验收标准

改完后再从客户端放一次 Electrocute：

| 检查项 | 期望 |
|---|---|
| 客户端 `[ON ACTIVE]` 打印次数 | **仍然是 2** —— 这是引擎行为，改不掉也**不用管** |
| 客户端 `[ON REMOVE]` | 1 |
| **技能结束后客户端画面** | **光束消失，无残留** ✅ |
| 服务器画面 | 光束消失 ✅ |

> **别搞错重点**：`On Active` 打印 2 次是**正常的**（预测一次 + 广播一次）。
> 真正要修的是「两次 spawn 只销毁一次」这个**不对称**。

---



### 56.12 文件 ↔ 源码 速查表

| 概念 | 位置 |
|---|---|
| Cue Actor 本地 Spawn | `GameplayCueManager.cpp:498` |
| `AddGameplayCue_Internal`（权威端 3 条路） | `AbilitySystemComponent.cpp:1310` |
| 多播 RPC 发出点 | `AbilitySystemComponent.cpp:1348` |
| 多播 RPC 实现（吸收判断） | `AbilitySystemComponent.cpp:1468` |
| `RemoveGameplayCue_Internal` | `AbilitySystemComponent.cpp:1378` |
| "removal 靠复制，不发多播" 注释 | `AbilitySystemComponent.cpp:1397` |
| cue 容器复制条件 | `AbilitySystemComponent.cpp:1614 / 1632` |
| `AddCue`（不播事件） | `GameplayCueInterface.cpp:220` |
| `PredictiveRemove` / `PredictiveAdd` | `GameplayCueInterface.cpp:276 / 301` |
| `PreReplicatedRemove`（客户端 OnRemove 唯一来源） | `GameplayCueInterface.cpp:182` |
| `PostReplicatedAdd`（播 WhileActive） | `GameplayCueInterface.cpp:199` |
| `OnRemove` 一次性闸门 | `GameplayCueNotify_Actor.cpp:208` |
| `bAutoDestroyOnRemove` / `bAllowMultipleOnActiveEvents` 默认值 | `GameplayCueNotify_Actor.cpp:29 / 33` |
| `HasAuthority()` | `Actor.h:4297` |
| `ENetMode` 非 UENUM | `EngineBaseTypes.h:827` |
| `GetNetMode()` 非 UFUNCTION | `Actor.h:2809` |
| `Is Server` 蓝图节点 | `KismetSystemLibrary.h:213` |
| `Has Authority` 蓝图节点 | `Actor.h:1648` |

---



### 56.13 一句话总结

> **GameplayCue 的网络模型是「广播事件 + 各端本地实例化」—— 特效从来不复制，也不该复制。**
>
> **所以「特效消失」这件事，服务器和客户端是各管各的：**
> - **服务器**：`RemoveGameplayCue` 权威分支 → 本地播 `OnRemove`
> - **客户端**：**只能等 `ActiveGameplayCues` 复制删除** → `PreReplicatedRemove` → `OnRemove`
> - 客户端自己调 `RemoveGameplayCue` 是**空操作**
>
> **本次 bug 的完整链条：**
> 1. 客户端施法 → 走 `LocalPredicted` 预测路径 → **`On Active` 第 1 次**（spawn Niagara ①）
> 2. 服务器权威 Add → 多播 RPC → 客户端认领失败（key 无效）→ **`On Active` 第 2 次**（spawn Niagara ②，覆盖 `Beam System`）
> 3. 技能结束 → 复制删除到达 → **`On Remove` 只跑 1 次**（`bHasHandledOnRemoveEvent` 闸门）→ 只销毁 ②
> 4. **① 永久残留**
>
> **教训：写 GameplayCue 的 `On Active` 时，永远假设它可能被调用多次 —— 先清旧的，再 spawn 新的。**
> **凡是「申请资源」的代码，配对的「释放资源」代码也必须能处理「申请了多次」的情况。**
>
> ⚠️ **前提补充（2026-10-07）**：本章的「客户端 2 次」是在 **cue 加在自己身上**（Target = self）时测得的。
> cue 加在**敌人**身上时客户端不会预测，`On Active` 只有 1 次 —— 见第 57 章 57.5 / 57.7。

---

## 五十七、GameplayCue 的预测去重与回滚：key「只回原主」+ 回执对账

> **背景**：3 人 Listen Server（Server + Client 1 + Client 2）。
> `My_GA_Electrocute` 里有两种 cue 调用，目标不同：
>
|  |  |  |  |
| --- | --- | --- | --- |
> | 节点 | Target | cue 落在谁的 ASC 上 |
> |---|---|---|
> | `Add GameplayCue On Actor (Looping)` | Mouse Hit Actor（**敌人**） | 敌人的 ASC |
> | `Execute GameplayCueWithParams On Owner` | self（**自己**） | 自己的 ASC |
>
> **实测现象**：
> - ShockLoop 打在**敌人**身上 → `Server` 先播，`Client 1` / `Client 2` 各 1 次（每端都只有 1 次，谁都不 double）
> - Execute 打在**自己**身上 → 触发端 `Client 1` **2 次**，`Server` 1 次，`Client 2` 1 次
>
> **结论**：**「cue 加在谁的 ASC 上」直接决定客户端能不能预测它**，进而决定会不会出现「预测 + 广播」双份。
> 去重和回滚是**两条独立通道**，不能混在一起理解。

---

### 57.1 ★ 先分清两条通道：一条管「别重复播」，一条管「播错了能不能撤」

| | 通道 A：去重 | 通道 B：回执对账 |
|---|---|---|
| 载体 | 多播 RPC（`NetMulticast_InvokeGameplayCueAdded_WithParams`） | 复制的 prediction key 表（`ReplicatedPredictionKeyMap`） |
| 作用 | 让「已经本地预测过的那台客户端」不要再播一遍 | 告诉客户端「你那次预测，服务器到底做没做」 |
| 判据 | `PredictionKey.IsLocalClientKey()` | 挂在该 key 上的委托（拒绝 or 追上） |
| 失败时 | 表现层多播一次（就是 double） | 触发回滚，把预测播的效果撤掉 |

> **一句话**：去重是「服务器打包时就没把 key 发给别人」；回执是「服务器回头告诉你那笔账平不平」。

---



### 57.2 ★ key「只回原主」——去重的真正机制

关键代码就一段（`GameplayPrediction.cpp:9`），注释本身就是答案：

```cpp
/** The key to understanding this function is that when a key is received by the server,
    we note which connection gave it to us. We only serialize the key back to that client. */
bool FPredictionKey::NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess)
{
    uint8 ValidKeyForConnection = 0;
    if (Ar.IsSaving())
    {
        /**
         *  Only serialize the payload if we have no owning connection (Client sending to server)
         *  or if the owning connection is this connection (Server only sends the prediction key to the client who gave it to us)
         *  or if this is a server initiated key (valid on all connections)
         */
        ValidKeyForConnection = (PredictiveConnectionKey == 0 || ((UPTRINT)Map == PredictiveConnectionKey) || bIsServerInitiated) && (Current > 0);
    }
    ...
    if (Ar.IsLoading())
    {
        // We are reading this key: the connection that gave us this key is the predictive connection
        if (!bIsServerInitiated)
            PredictiveConnectionKey = (UPTRINT)Map;
    }
}
```

而判断函数只有一行（`GameplayPrediction.h:351`）：

```cpp
/** A key was generated by the local client if it's valid and not a server key,
    prediction keys for other clients will serialize down as 0 and be invalid */
bool IsLocalClientKey() const { return Current > 0 && !bIsServerInitiated; }
```

⚠️ **注意它根本不去比较 connection id。** 所以「这是不是我自己预测的那次」，是在**序列化阶段**就决定好的：

| 收件人 | 收到的 `Current` | `IsLocalClientKey()` | 行为 |
|---|---|---|---|
| key 的原主人 | 原值（非 0） | `true` | **跳过**，因为本地已经预测播过 |
| 其他客户端 / 模拟代理 | **0** | `false` | **照播** |
| 服务器自己 | 原值 | `true`（但先命中 `IsOwnerActorAuthoritative()`） | 照播 |

> 所以去重不是「客户端自己想想播没播过」，而是「**服务器打包时就没把 key 发给你**」。

---



### 57.3 Add 的送达通道有**三条**，分工明确

| 事件 | 谁送到的 | 去重判据 |
|---|---|---|
| `OnActive` | 服务器发**多播 RPC**（服务器本地也执行一次） | `IsLocalClientKey()` **或** Mixed 模式补丁 |
| `WhileActive` | **`ActiveGameplayCues` 数组复制**（`PostReplicatedAdd`） | `PredictionKey.IsLocalClientKey()` |
| `Removed` | **`ActiveGameplayCues` 数组复制删除**（`PreReplicatedRemove`） | `bPredictivelyRemoved` |

```cpp
// GameplayCueInterface.cpp:199  数组复制进来时
void FActiveGameplayCue::PostReplicatedAdd(const FActiveGameplayCueContainer &InArray)
{
    InArray.Owner->UpdateTagMap(GameplayCueTag, 1);      // ⚠️ 先无条件记账
    if (PredictionKey.IsLocalClientKey() == false)       // 预测过的不播
        InArray.Owner->InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::WhileActive, Parameters);
}

// GameplayCueInterface.cpp:182  数组里被删掉时
void FActiveGameplayCue::PreReplicatedRemove(const FActiveGameplayCueContainer &InArray)
{
    if (bPredictivelyRemoved == false)                   // 预测移除过的跳过
    {
        InArray.Owner->UpdateTagMap(GameplayCueTag, -1);
        InArray.Owner->InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::Removed, Parameters);
    }
}
```

⚠️ **`Remove` 没有任何 RPC**，客户端只能靠数组复制删除拿到 `Removed`（`AbilitySystemComponent.cpp:1397` 注释原话：
`// Don't need to multicast broadcast this, ActiveGameplayCues replication handles it`）。

---



### 57.4 ★ 预测正确性怎么判定：一张「欠条」+ 一次「对账」

客户端预测添加 cue 时，除了记账，还会在这个 key 上**挂一张欠条**（`GameplayCueInterface.cpp:301`）：

```cpp
void FActiveGameplayCueContainer::PredictiveAdd(const FGameplayTag& Tag, FPredictionKey& PredictionKey)
{
    Owner->UpdateTagMap(Tag, 1);                                  // ① 记一笔占位
    PredictionKey.NewRejectOrCaughtUpDelegate(                    // ② 拒绝和追上【绑同一个回调】
        FPredictionKeyEvent::CreateUObject(ToRawPtr(Owner), &UAbilitySystemComponent::OnPredictiveGameplayCueCatchup, Tag));
}
```

欠条被触发时执行的判断（`AbilitySystemComponent.cpp:1729`）：

```cpp
void UAbilitySystemComponent::OnPredictiveGameplayCueCatchup(FGameplayTag Tag)
{
    RemoveLooseGameplayTag(Tag);                 // 撤掉自己预测时记的那一笔
    if (HasMatchingGameplayTag(Tag) == 0)        // 撤完 tag 没了
    {
        // Invoke Removed event if we no longer have this tag (probably a mispredict)
        InvokeGameplayCueEvent(Tag, EGameplayCueEvent::Removed);
    }
}
```

**为什么这样能判断对错**——比的是 tag 计数：

| 情况 | 客户端的 tag 计数 | 撤掉自己那笔后 | 结果 |
|---|---|---|---|
| 预测对了（服务器也加了，数组复制下来又 +1） | 2 | **1 ≠ 0** | 什么都不做，预测转正 ✅ |
| 预测错了（服务器没做，数组复制压根没发生） | 1 | **0** | 立刻 `Removed`，把预测播的效果撤回 ❌ |

两张欠条被触发的两条路径：

| 触发路径 | 什么时候 | 源码 |
|---|---|---|
| **拒绝**（Rejected） | 服务器明确激活失败 → `ClientActivateAbilityFailed` RPC → `FPredictionKeyDelegates::BroadcastRejectedDelegate` | `AbilitySystemComponent_Abilities.cpp:1976` |
| **追上**（CaughtUp） | 服务器把处理到的 key 写进复制表 → 客户端 `FReplicatedPredictionKeyItem::OnRep` → `FPredictionKeyDelegates::CatchUpTo` | `GameplayPrediction.cpp:320` |

> **所以客户端不需要「自己检查」预测对不对**：服务器要么把 key 写进回执表（确认），要么发失败通知/被跨过去（拒绝），两种都会执行那张欠条，而欠条里的 tag 计数差自己会说该不该撤。

---



### 57.5 ★★ 本文重点：预测只作用于「客户端有 key 的 ASC」

客户端那段分支只有两个入口（`AbilitySystemComponent.cpp:1310`）：

```cpp
if (IsOwnerActorAuthoritative())                 // 入口 1：权威（服务器）
{ ... 真的加 ... }
else if (ScopedPredictionKey.IsLocalClientKey()) // 入口 2：我自己的预测 key
{ ... PredictiveAdd + 本地播 OnActive / WhileActive ... }
// 否则：什么都不做
```

⚠️ 注意 `ScopedPredictionKey` 是**调用 `AddGameplayCue` 的那个 ASC 自己的成员变量**。

所以**把 cue 加在敌人身上**时（客户端侧）：

| 检查 | 结果 |
|---|---|
| 敌人 ASC `IsOwnerActorAuthoritative()` | ❌ 客户端上敌人是模拟代理，不是权威 |
| 敌人 ASC 的 `ScopedPredictionKey` 是我自己的 key 吗 | ❌ 预测 key 挂在**玩家自己 ASC** 上，敌人 ASC 上是空的（0） |
| 结论 | **两个入口都进不去 → 客户端这次调用等于什么都没干**（没播、没记账、没挂欠条） |

> **本质**：GAS 的预测是「预测**自己**的状态」。加在别人身上的 cue，对你客户端来说是**服务器说了算的世界状态**，你没资格预测。
> 这也解释了为什么打敌人这条路上永远看不到 double —— **不是被跳过了，而是压根没有预测这回事**。

因此在敌人这件事上，**触发者 Client 1 和其他 Client 2 地位完全平等**：大家都是消费者，唯一的生产者是服务器。

---

### 57.6 实测对照（3 人 Listen Server）

| 场景 | Server | 触发端 Client 1 | 第三方 Client 2 | 谁先播 |
|---|---|---|---|---|
| **Add 打在敌人身上**（当前实现） | 1 | 1（多播回声，晚约半个 RTT） | 1 | **Server 先** |
| Add 打在自己身上（LocalPredicted） | 1 | 1（本地预测先播，收到的多播被 skip） | 1 | **Client 1 先** |
| Execute 打在自己身上（LocalPredicted） | 1 | **2**（预测 1 + 多播 1） | 1 | **Client 1 先** |
| Execute 打在自己身上（ServerOnly） | 1 | 1 | 1 | Server 先 |

⚠️ **光看「次数」区分不了前三种**（都是 1），唯一能区分的是**谁先** —— 所以要判断是谁预测的，必须看**时序**，而不是次数。

> **PIE 打印顺序是可信的**：所有 PIE 世界在同一个进程里，`AddOnScreenDebugMessage` 是**全局一个队列**，队列顺序就是真实的调用顺序。
> 但屏幕打印默认是**最新的在最下面**，读的时候别读反；要定死就用 `FPlatformTime::Seconds()` 打时间戳，或直接看 **Output Log**（带毫秒时间戳）。

**为什么「先 Server」是必然**：Client 1 那一下没产生任何本地输出，生产者只有服务器；多播只能由服务器发出，两个客户端都是在收到多播之后才播，顺序只能是 `Server → Client 1 → Client 2`。

---

### 57.7 ✅ 冲突已澄清：第 56 章那次 cue 是加在**自己**身上

> （2026-10-07 补充，本人确认）

第 56 章 56.3 的实测（客户端 `[ON ACTIVE]` 跑 2 次）**当时 cue 是加在「自己」身上的** —— 走的是
Target=self / `On Owner` 那条路，客户端确实预测了。**所以 56.3 的归因（第 1 次 = 客户端预测路径）本身没错。**

它和本文 57.5 不冲突，因为两者说的是**不同的目标**：

| 实验 | cue 加在谁的 ASC 上 | 客户端能预测吗 | 客户端 `On Active` | 谁先播 |
|---|---|---|---|---|
| 第 56 章（当时配置） | **自己** | ✅ 能 | **2**（预测 + 多播） | 触发端先 |
| 第 57 章（当前配置） | **敌人** | ❌ 不能 | **1**（只有多播） | Server 先 |

⚠️ **所以 56.3 的结论要带前提才成立**：只有当「cue 加在自己身上」时，客户端才会出现「预测 1 次 + 多播 1 次」。
**一旦把 cue 改到敌人身上，客户端就没有预测那一次了**，`On Active` 只剩多播那一次 —— 56.3 的「客户端 2 次」
不能无脑套用到敌人身上。

#### 一条可直接复用的判据

> 排查 GameplayCue 网络表现时，**第一个问题永远是「这个 cue 加在谁的 ASC 上」**：
> - 加在**自己**（`On Owner`）→ 客户端能预测 → 可能出现「预测 + 多播」双份（第 56 章就是这种）
> - 加在**别人**（`On Actor` = 敌人 / 队友）→ 客户端进不了预测分支 → 每端各 1 次，服务器先播（第 57 章这种）

### 57.8 实践清单

| 需求 | 该怎么做 |
|---|---|
| 循环 / 状态型表现（ShockLoop、光环、Buff 特效） | 用 **Add / Remove**：有数组复制兜底、有去重判据、有回滚欠条 |
| 一次性表现（命中火花、音效） | 用 **Execute**：接受它**不可回滚**（不进数组、无欠条） |
| 只想自己看、不参与复制与预测 | `ExecuteGameplayCue_NonReplicated` |
| 想让「打敌人」时触发者也有即时反馈 | 两条路：① 表现与状态分离 —— 状态（tag/GE）由服务器权威驱动，触发者本地另跑一个纯表现（NonReplicated）；② 接受服务器权威的半个 RTT 延迟 |
| 调试「到底跑了几次、谁先跑」 | 三个事件分开打前缀 + `FPlatformTime::Seconds()` 时间戳，或看 Output Log |
| 怀疑「预测与广播双份」 | 先确认 **cue 的 Target 是谁的 ASC**，再看 GA 的 `NetExecutionPolicy` |

---

### 57.9 一句话总结

> **预测只能预测「自己 ASC 上的状态」。**
>
> - **去重**：prediction key 在序列化时**只回原主**，其他端收到 0 → 只有预测者会跳过，其余人照播。
> - **回滚**：预测时在 key 上挂一张「欠条」（拒绝/追上共用回调），回调里靠 **tag 计数差**判断预测对不对，错了就补一个 `Removed`。
> - **送达分工**：多播 RPC 负责 `OnActive`，数组复制负责 `WhileActive` / `Removed`，`Remove` **没有** RPC。
> - **能不能预测，取决于 cue 加在谁的 ASC 上**：加在自己身上 → 客户端能预测（可能 double）；加在敌人身上 → 客户端进不了预测分支（每端各 1 次，服务器先播）。
>
> **教训：调 GameplayCue 的网络表现之前，先问一句「这个 cue 是加在谁身上的」，再问「这个 GA 的 NetExecutionPolicy 是什么」。这两个问题的答案基本就决定了你会看到几次、谁先。**
---



### 57.10 ★★ 速查：`To Owner` vs `On Actor` × 窗口内 / 窗口外

先记住两个节点族的**本质差别**：

| 节点族 | 出处 | 关键实现 | 客户端调用会怎样 |
|---|---|---|---|
| `Add / Execute / Remove GameplayCue ... **To Owner**` | `UGameplayAbility`（`K2_*`） | 直接 `GetAbilitySystemComponentFromActorInfo()->AddGameplayCue(...)` | **会执行** → 能预测 |
| `... **On Actor** (Looping / Burst)` | `UGameplayCueFunctionLibrary` | 先判断 `Target->GetLocalRole() == ROLE_Authority`；目标没有 ASC 时退化成 `*_NonReplicated`（纯本地） | **直接不执行**（自己的角色在客户端是 `AutonomousProxy`） |

⚠️ **`On Actor` 那道 `ROLE_Authority` 门槛就是分水岭**：客户端调用它等于没调用。

| 节点 | 放在**预测窗口内**（`ActivateAbility` 同步段 / TargetData 回调） | 放在**窗口外**（`WaitGameplayEvent` / Montage 回调） |
|---|---|---|
| **`To Owner`** | 你先播 → 广播被认领跳过 → **1 次、零延迟** ✅ | 你先播 + 广播再播 → **2 次** ❌ |
| **`On Actor`** | 服务器带**你的 key** → 广播被你跳过 → **你看不到** ❌ | key 为空 → 人人各播一次 → **1 次、都看得见** ✅ |

---



### 57.11 已经踩过的三个坑（都有实测日志）

#### 坑 1：`To Owner` + 窗口外 → 客户端双播

`Add GameplayCueWithParams To Owner` 放在 `Wait Gameplay Event` 的 `Event Received` 之后，
3 人 Listen Server、Client 1 施法，屏幕输出（**最下面一行是最早的**）：

```
Client 2: OnRemove
Server  : OnRemove
Client 1: OnRemove
Client 2: OnActivate
Client 1: OnActivate     ← 服务器之前 = 客户端本地播的那一次
Server  : OnActivate
Client 1: OnActivate     ← 服务器之后 = 收到 multicast 又播的那一次
```

**判定方法**：同一个客户端的两条 `OnActivate` 被 `Server` 那条**夹在中间** → 一条在服务器执行之前、一条在之后 → 只能是「本地那一次 + 广播那一次」。**这个判断与打印顺序怎么读无关。**

**根因**：两端 key 不对称 —— 客户端那一刻有 key（走了预测分支），而服务器加 cue 时手上是**空的 key** → 广播对所有人有效 → 客户端又播一次。

#### 坑 2：`On Actor` + 窗口内 → 施法者完全看不到

同样 3 人、cue 加在自己身上，放在 TargetData 的 `Valid Data` 回调里（窗口内）：

1. 客户端：`GetLocalRole()` 不是 `ROLE_Authority` → **节点直接不执行**
2. 服务器：在「接收 target data 的作用域」里执行（`ServerSetReplicatedTargetData` 会开窗，key = 客户端传来的那个）→ cue 带**客户端的 key**
3. 客户端收到广播 → `IsLocalClientKey()` 为真 → **跳过**
4. ⇒ 施法者**既没有 `OnActive` 也没有 `OnRemove`**（连 cue 实例都没生成过，`Removed` 到达时无实例可通知）

#### 坑 3：单参数 `FScopedPredictionWindow` 只在客户端开窗

```cpp
FScopedPredictionWindow ScopedPrediction(AbilitySystemComponent.Get());   // 单参数版本
```

源码里它**只在客户端生效**（服务器上 `IsNetSimulating() == false` 直接 return，注释原话：*"On the server, this will do nothing since it is authoritative"*）。
→ 如果 cue 的调用点落在这样一个「只有客户端开窗」的位置，就会出现**客户端有 key、服务器没有** → 预测播 1 次 + 广播播 1 次 = **双播**。
（对比：`WaitTargetData` / 自定义 target-data 任务会**两端都开窗**，那种位置是安全的。）

---

### 57.12 选型建议（以后照这个选）

| 需求 | 怎么做 |
|---|---|
| **循环/持续型特效，最省心**（推荐） | **窗口外 + `On Actor`**（`WaitGameplayEvent` / Montage 回调里加）：服务器权威驱动，每端 1 次、不重复、都能看到。代价：施法者也晚半个 RTT |
| **施法者零延迟** | **窗口内 + `To Owner`**：放在 `ActivateAbility` 的同步段（第一个异步节点之前）→ 你先播、广播被认领 → 1 次 |
| **连时机都不想管** | **GE 携带 cue**：`HasDuration` / `Infinite` 的 GE + 在 `GameplayCues` 里填 tag → 应用/持续/移除、复制、预测全由引擎管（注意 **Instant GE 只会给一次 `Executed`**，没有 WhileActive/Removed） |

**别用的组合**（就是上面两个坑）：

- ❌ `To Owner` + 窗口外 → 双播
- ❌ `On Actor` + 窗口内 → 施法者看不到

> **记忆句**：`To Owner` **能预测**（可能双播，也可能零延迟）；`On Actor` **不能预测**（永远只有服务器那一次）。
> 决定「几次 / 看不看得到」的，是**放在窗口内还是窗口外**。
---



### 57.13 ★★ `...On Actor` 那一族 = 服务器专属（客户端静默空操作）

`GameplayCueFunctionLibrary` 的三个函数（蓝图显示名 `... On Actor (Looping/Burst)`）内部是同一套逻辑：

```cpp
void UGameplayCueFunctionLibrary::AddGameplayCueOnActor(AActor* Target, FGameplayTag Tag, const FGameplayCueParameters& Params)
{
	if (!Target) return;

	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);
	if (ASC)
	{
		if (Target->GetLocalRole() == ROLE_Authority)      // ← 唯一的入口
		{
			ASC->AddGameplayCue(GameplayCueTag, Params);
		}
	}
	else
	{
		UGameplayCueManager::AddGameplayCue_NonReplicated(Target, GameplayCueTag, Params);   // 目标没有 ASC 时才走这里（纯本地）
	}
}
```
（`Remove` / `Execute` 同款门槛）

**两个关键结论：**

1. **客户端调用它 = 执行了，但函数内部什么都没做**（不报错、不警告、静默失效）→ 遇到"明明调了却没效果"，第一反应就是查"这行到底在哪一端跑的"
2. 它**不经过** `UGameplayAbility::K2_AddGameplayCue*` → **不会被 `TrackedGameplayCues` 记录** → **`Remove on Ability End` 对它完全无效** → 用了它就必须**自己在服务器上配对移除**

| 端 | Add | Remove | 特效从哪来 |
|---|---|---|---|
| **服务器** | ✅ 真的加 | ✅ 真的移除 → 本地播 `Removed` + 数组变化复制出去 | 服务器本地 spawn |
| **客户端** | ❌ 空操作 | ❌ 空操作 | 收到 multicast 后本地 spawn；靠数组删除 → `PreReplicatedRemove` → 本地播 `Removed` 销毁 |

> 补充：`Removed` **没有 multicast RPC**（源码注释原话：*"Don't need to multicast broadcast this, ActiveGameplayCues replication handles it"*）
> → **数组复制是客户端唯一能收到移除的通道** → **服务器不移除 = 客户端永远残留**。

---



### 57.14 ★★ 服务器必须做的事，不能排在"会被打断的异步链"后面

**事故现象**（3 人 Listen Server，客户端施法）：

| 操作 | 结果 |
|---|---|
| 长按（≥ MinSpellTime） | 正常，两端光束都消失 ✅ |
| 短按（走 `Delay` 补足最短施法时间） | **服务器和客户端的光束都永久残留** ❌ |

**根因链条：**

```
客户端：Wait Input Release → (TimeHeld < Min) → Delay(2.5s) → 【移除 cue + End Ability(复制版)】
服务器：也在跑自己的 Delay ……
        ↑ 客户端的 End Ability 复制到服务器 → 服务器技能被结束 → 服务器那条延迟链被取消
        ⇒ 服务器分支里的 RemoveGameplayCueOnActor 从没执行
客户端那边的 Remove 又是空操作（见 57.13）
⇒ 没有任何一端移除 → 两边光束都残留
```

**修复（教程写法）：用 `HasAuthority` 把责任拆开**

```
HasAuthority ?
 ├─ True （服务器）→ Delay(0.2) → 移除 cue + Commit + End Ability   ← 服务器自己走完，没人打断
 └─ False（客户端）→ 只做本地准备（鼠标光标 / 移动模式…），不调 End Ability
```

- 客户端**不再抢先结束** → 服务器的延迟链不会被取消 ✅
- 服务器是权威，它 `EndAbility` 后会**复制回客户端** → 客户端的能力跟着结束 ✅（**客户端不需要自己 End**）

**提炼成两条规矩：**

1. **服务器必须做的事**（移除 cue、Commit、End）→ 放在**服务器自己的分支**里，不要和客户端共用一条"延迟后执行"的链
2. **客户端只负责"时机"和"本地表现"**；延迟/输入判断都放客户端，**结束由服务器主导并复制回来**

> **记忆句：延迟里只放客户端的事；服务器的事放在 `HasAuthority → True` 那一条上。**

## 五十八、C++ 中文编码规矩（从 CLAUDE.md 迁入）

> 本章原文长期放在项目根的 `CLAUDE.md` 里，占了那份文件近一半篇幅。2026-10-10 迁到笔记，
> `CLAUDE.md` 只留一句话版和指针 —— 起因是会话与成本：`CLAUDE.md` 每轮都要进上下文。

**结论：C++ 源文件统一用 UTF-8 with BOM（带 BOM），不要用 GBK。**

### 58.1 为什么是 UTF-8+BOM 而不是 GBK

UE 会给 MSVC 传这两个开关（可在 `Intermediate/Build/.../*.obj.response` 里看到）：

```
/source-charset:utf-8
/execution-charset:utf-8
```

编译器被强制按 UTF-8 读源码。因此：

| 内容 | GBK 文件会发生什么 |
|------|--------------------|
| 中文**注释** | 不参与编译 → 程序能跑，但 IDE 里显示乱码 |
| 中文**字符串字面量** | 字节非法 → 编译期被替换成 U+FFFD（`���`）→ 运行时必然显示乱码 |

**关键区分：中文在注释里还是字面量里。**

- 中文只在注释 → GBK 也能跑（项目里 5 个 GBK 文件属于这类，所以一直"没事"）
- 中文进了字符串字面量（如 RichText 文本）→ **必须 UTF-8+BOM**，否则编译出来就是坏的

### 58.2 BOM 为什么必须带

编辑器（Rider/VS）对**不含 BOM** 的文件，在中文 Windows 上保存时可能回退到系统代码页 936(GBK)，
把 UTF-8 文件改写成 GBK。**BOM（文件头 `EF BB BF`）就是阻止这件事的路标。**

### 58.3 已踩过的真实坑（2026-09-13）

`My_AuraGameplayAbilityBase.cpp` 在 git 里两次提交都是 **UTF-8 无 BOM**（当时全是 ASCII）。
加中文时被编辑器存成 **GBK**，于是 RichText 描述里的中文显示异常。

诊断命令：

```python
d = open('file.cpp','rb').read()
print('BOM:', d[:3] == b'\xef\xbb\xbf')
for enc in ['utf-8','gbk']:
    try:
        d.decode(enc); print(enc, 'OK')
    except Exception as e:
        print(enc, 'FAIL', e)
```

### 58.4 正确的读写方式

⚠️ **必须用 `decode('gbk')` / `decode('utf-8-sig')` 显式读，`bytes` 直写，并保留 CRLF。**

```python
# 读：当前是 GBK 的文件
text = open(f, 'rb').read().decode('gbk')
# 读：已是 UTF-8+BOM 的文件
text = open(f, 'rb').read().decode('utf-8-sig')
# 写：UTF-8 + BOM（bytes 直写，不经文本模式，避免换行被改）
open(f, 'wb').write(b'\xef\xbb\xbf' + text.encode('utf-8'))
```

**禁止操作**：
- 不要用 `Edit` 工具直接改含中文的 `.h`/`.cpp`（工具输出的编码不可控，会把 GBK/UTF-8 混着写坏）
- 不要全局字符串替换 `L"` → `TEXT("`（会误伤作为**结束引号**的 `L"`，破坏语法）
- 不要用编辑器的"另存为 UTF-8"来处理 GBK 文件（编辑器可能猜错源编码）；用 Python 显式指定
- 写入必须 `bytes` 直写或用 `newline=''`，否则 Windows 上会变成 `\r\r\n`，编译报 C4335

### 58.5 ⚠️ `edit` 类工具会吞掉 UTF-8 BOM（2026-09-16 实证）

**用 `edit` 工具修改 UTF-8+BOM 的 C++ 文件后，BOM 会消失。**

实测：改前 `前3字节 = 239,187,191`（有 BOM），改后变成 `47,47,32`（即 `//`，BOM 没了）。

**影响**：内容不会坏（中文仍是合法 UTF-8，能编译），但**无 BOM 的 UTF-8 文件在中文
Windows 上被编辑器保存时可能回退成 GBK** → 又掉进编码坑。

> 注意「有时候会」：同样用 `edit` 改过的文件，有的 BOM 没丢。
> **所以不能靠运气，每次改完都要验证。**

**改完必须验证（只读命令）**：

```powershell
$b = [IO.File]::ReadAllBytes('文件路径')
if ($b[0] -eq 239 -and $b[1] -eq 187 -and $b[2] -eq 191) { '有 BOM' } else { '无 BOM' }
```

**补回 BOM（只加 3 字节，不动内容）**：

```powershell
$b = [IO.File]::ReadAllBytes($f)
[IO.File]::WriteAllBytes($f, [byte[]](239,187,191) + $b)
```



### 58.6 ⚠️ 中文字符串字面量必须写成一个引号，禁止跨行拼接（2026-09-14 实证）

**这是折腾最久的一个坑，结论是二进制层面验证过的。**

C++ 允许把相邻的字符串字面量自动拼接：

```cpp
// ❌ 这样写的，只有第一段是对的，后面全变成乱码
return FString::Printf(TEXT(
    "<Title>焰矢</>\n\n"
    "<Small>当前等级 </><Level>1</>\n\n"
    "<Small>消耗蓝量 </><ManaCost>%.1f</>\n\n"
    ...
), ManaCost, Cooldown, Damage);
```

```cpp
// ✅ 必须写成一对引号、一行到底
return FString::Printf(TEXT("<Title>焰矢</>\n\n<Small>当前等级 </><Level>1</>\n\n<Small>消耗蓝量 </><ManaCost>%.1f</>\n\n<Small>冷却时间 </><CoolDown>%.1f</>\n\n<Default>发射 </><Level>1</><Default> 枚焰矢，撞击目标时爆炸，造成 </><Damage>%d</><Default> 点火焰伤害，并有几率使目标灼烧。</>\n\n<Small>升级后可同时发射更多焰矢。</>"), ManaCost, Cooldown, Damage);
```

**现象**：多段拼接时，UI 里第一段中文正常显示，从第二段起变乱码
（`当前等级` → `褰撳墠绛夌骇`）。

**已验证的边界**：

| 写法 | 结果 |
|------|------|
| 一对外引号 · 单行写满 | ✅ 正常 |
| 多对外引号 · 跨行拼接 | ❌ 第二段起乱码 |
| `\uXXXX` 全转义（纯 ASCII 源码） | ✅ 正常（可用作兜底方案） |

**判定方法**（改完编译后直接查二进制，不靠肉眼看 UI）：

```python
data = open(r'Binaries/Win64/UnrealEditor-Aura-Win64-DebugGame.dll', 'rb').read()
print('正确:', data.count('当前等级'.encode('utf-16-le')))    # 期望 > 0
print('乱码:', data.count('褰撳墠绛夌骇'.encode('utf-16-le')))  # 期望 == 0
```

乱码字 = `正确中文.encode('utf-8').decode('gbk')`，例如
`焰矢`→`鐒扮煝`、`发射`→`鍙戝皠`、`冷却时间`→`鍐峰嵈鏃堕棿`。

**写中文 RichText 描述时的规矩**（`My_AuraFireBolt.cpp` 等）：
1. 一个 `TEXT("...")` 里放**全部**内容，`\n\n` 也写在里面
2. 绝不为了「看着整齐」把字符串拆成多行多对引号
3. 文件仍是 UTF-8 with BOM + CRLF

### 58.7 检查整个项目

```python
import os
for dp,_,fs in os.walk('Source'):
    for fn in fs:
        if fn.endswith(('.cpp','.h')):
            p=os.path.join(dp,fn); d=open(p,'rb').read()
            if d[:3]!=b'\xef\xbb\xbf':
                try: d.decode('utf-8')
                except Exception: print('非UTF8:', p)
                else:
                    if any(b>127 for b in d): print('UTF8无BOM(含非ASCII):', p)
```

### 58.8 澄清：「转成 GBK」的旧思路是误读（2026-09-13）

`CLAUDE.md` 早先的版本写着「C++ 源文件是 GBK 编码」，导致误以为「要把文件转成 GBK」。
**正确的理解是**：

- 项目里绝大多数文件本来就是 **UTF-8**（228 个 C++ 文件中 222 个是 UTF-8）
- 早期那条 "用 Python + GBK" 的规则，本意是「**保持文件原有编码**，别被 Edit 工具转坏」，
  而不是「把文件转成 GBK」
- **中文注释里的乱码**和**中文字符串的乱码**是两回事：
  - 注释乱码 → 只是看得难受，不影响程序
  - 字符串乱码 → 编译期就被破坏，运行时必然错
- 结论：**统一用 UTF-8 with BOM**，注释和字符串两种情况都是对的

### 58.9 修 C++ 中文文件的三条铁律（血泪）

1. **不要用全局字符串替换**
   `text.replace('L"', 'TEXT("')` 会误伤作为**结束引号**的 `L"`，破坏语法。
   要替换就替换**整行**，或用足够长的唯一锚点。
2. **改完必须做「剥掉字符串字面量后」的括号配对校验**
   字符串内部含 `<Default>%s, </><Level>%d</>` 这类内容，直接数括号必错。
3. **改完必须编译验证**
   脚本校验通过不等于能编译；UE 会明确报出括号/引号不匹配的行号。

### 58.10 `L""` 与 `TEXT("")` 的区别

- `L"..."` 是裸的宽字符串字面量（`wchar_t*`）
- `TEXT("...")` 是 UE 宏，按平台展开为 `L"..."` 或 `u8"..."`
- Windows 上两者都能喂给 `FString::Printf` 的 `%s`，但**UE 规范统一用 `TEXT()`**
- 同一个字面量的**前后引号必须风格一致**：`TEXT("...")` 或 `L"..."`，不能混成 `TEXT("...` + `"`

---

## 五十九、动态 GE 的致命缺陷：无法网络复制（★重要）

### 59.1 现象：服务器一切正常，客户端毫无反应

玩家被电击触发 Stun Debuff 后：
- **服务器**：Tag 挂上、`StunTagChanged` 触发、动画正常 ✅
- **客户端**：没有任何反应 ❌

PIE（Listen Server）日志暴露了真凶：

```
LogNetPackageMap: Warning: FNetGUIDCache::SupportsObject:
    GameplayEffect /Engine/Transient.DynamicDebuff_My_DamageType.Lighting NOT Supported.
LogAbilitySystem: Error: FActiveGameplayEffect::PostReplicatedAdd
    Received ReplicatedGameplayEffect with no UGameplayEffect def. (BP_Goblin_C_2)
```



### 59.2 根因：`NewObject` 出来的 GE 传不过去

`My_AuraAttributeSet::Debuff()` 里的写法（第 47 章实现）：

```cpp
const FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"), *DamageType.ToString());
UGameplayEffect* Effect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));
...
Effect->InheritableOwnedTagsContainer.AddTag(*DebuffTagPtr);   // ← 这行配的 Tag 传不过去
```

**硬性限制（URule，无法绕开）：**

| 对象所在位置 | 能否网络复制 |
|---|---|
| 资产包（`/Game/...`），有稳定路径 | ✅ 能（NetGUIDCache 找得到） |
| **TransientPackage**（`NewObject` 造的） | ❌ **不能** |

**关键澄清**：不是「`AddTag` 这行客户端没用」，
而是「**它所在的 GE 整个传不到客户端**」，所以：
- GE 的 **Modifier（数值修改）** 一定到不了客户端 → 客户端不会自己算这份改变
- `PostReplicatedAdd` 收到一个"没有 def"的 GE → 报错
- **但 GE 携带的 `Granted Tag` 能不能到客户端 —— 要看目标 ASC 的 `ReplicationMode`！**

> ⚠️ **（本节结论重要修正，实测推翻了原先的绝对化说法）**
> 原来这里写的是「动态 GE = 只在服务器有效，Tag 一定挂不上客户端」。
> **这是错的**。实测发现：**敌人**被火球打中，**客户端窗口能看到身上的火焰特效** ——
> 而特效靠的正是动态 GE 挂的 `Debuff.Burn` Tag。
> 真相是 `ReplicationMode` 分三种，**决定 Tag 能不能到客户端**：

#### ★★★ `EGameplayEffectReplicationMode` 三种模式（本项目最重大发现）

| 模式 | 用在哪（本项目） | 复制什么 | 动态 GE 的 **Granted Tag** 能到客户端吗 |
|---|---|---|---|
| `Full` | 单人 / 专用服务器 | GE + Tag + Attribute 全量 | ✅ 能 |
| `Mixed` | **玩家**（`My_AuraPlayerState.cpp:15`） | GE **只发给 Owner** | ❌ **不能**（要复制 GE 本体，动态 GE 无定义 → 失败） |
| `Minimal` | **敌人**（`Enemy_Characte.cpp:76`） | **只复制 GameplayTag + GameplayCue**，不复制 GE 本体 | ✅ **能**（压根不需要 GE 的定义！） |

**源码位置**：
```cpp
// 玩家 PlayerState —— My_AuraPlayerState.cpp:15
AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

// 敌人 Character —— Enemy_Characte.cpp:75-76
AbilitySystemComponent->SetIsReplicated(true);
AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
```

**为什么 `Minimal` 反而能行？**
`Minimal` 的设计初衷是「AI / 小怪这种不需要在客户端跑完整 GAS 逻辑的单位」，
它**只把 Tag 变化和 GameplayCue 广播出去**，**根本不打算把 GE 对象本身发过去**。
所以哪怕 GE 是 `TransientPackage` 里的动态对象、客户端找不到定义，
**Tag 照样会随着 ASC 的 `GameplayTagCountContainer` 复制过去** ✅。

而 `Mixed` 是给「要在客户端跑预测的玩家」用的，
它**真的会去复制 GE 本体**（因为要做预测回滚），
动态 GE 没有稳定路径 → `SupportsObject` 返回 NOT Supported → **复制失败，Tag 也一起没了** ❌。

**这就完美解释了之前的"矛盾现象"：**

| 现象 | 目标 | ASC 模式 | 结果 |
|---|---|---|---|
| 火球打敌人，**客户端能看到燃烧特效** | 敌人 | `Minimal` | Tag 复制成功 ✅ |
| 电击打玩家，**客户端 Stun 不触发** | 玩家 | `Mixed` | Tag 复制失败 ❌ |

> **一句话总结**：
> 「动态 GE 不复制」说的是 **GE 对象本身**（Modifier 一定到不了客户端）；
> **Tag 能不能到，是另一回事，取决于 `ReplicationMode`。**

> 📌 **现状（2026-10-13）**：项目决定**暂时不改**这个框架 ——
> 先跟着 Aura 教程把整体学完，动态 GE 就保持现状。
> 由此产生的 `PostReplicatedAdd / PreReplicatedRemove` 报错**已知且接受**（不影响功能，详见 59.5c）。
> **换资产 GE 属于"重构"，留到教程完成后再说。**



### 59.3 四种可选修法（按正统程度）

| 方案 | 改资产 | 客户端拿到 Tag | AnimBP 要改 | 适用 |
|---|---|---|---|---|
| ① **GE 资产 + `TSubclassOf`** | 是 | ✅ | 不用 | 一切（含 DOT）**工业标准** |
| ② `AddReplicatedLooseGameplayTag` + Timer | 否 | ✅ | 不用 | 纯状态型（Stun） |
| ③ **复制 bool + OnRep** | 否 | ❌ | 要改 | 单状态查询（本次采用） |
| ④ GameplayCue | 是 | — | — | 纯特效 |

工业界主流是 **①**：在 Content 里做 `GE_xx` 蓝图资产，代码用
`TSubclassOf<UGameplayEffect>` 引用。这样 Duration / Modifiers / Granted Tags
全配在资产里，**能复制、可编辑、改数值不用改代码**。
（Aura 教程用动态 GE 只是教学简化。）

> ⚠️ **补充（结合 59.2 的修正）**：
> 如果目标是 **`Minimal` 模式**（如敌人），方案 ③ 里的「客户端挂 Loose Tag」其实是**多余的** ——
> 因为动态 GE 的 Granted Tag 本来就会复制过去，客户端直接读 Tag 即可（敌人的燃烧特效就是这么工作的）。
> **但玩家是 `Mixed` 模式，Tag 到不了**，所以玩家这条路径**必须**用 ③（或改成 ①）。
>
> 顺带：**Modifier（掉血等数值）** 无论如何都不会复制到客户端 ——
> 客户端看到的「掉血」其实是 **`Health` 属性本身在复制**（`FOnAttributeChangeData`），
> 不是客户端自己算的伤害。**不要把这两件事混为一谈。**



### 59.4 采用的方案：复制 bool + OnRep（教程模式）

教程版 `AAuraCharacterBase` 的做法：

```cpp
UPROPERTY(ReplicatedUsing = OnRep_Stunned, BlueprintReadOnly)
bool bIsStunned = false;

UFUNCTION()
virtual void OnRep_Stunned();
```

```cpp
// .cpp
void AMyCharacter_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMyCharacter_Base, bIsStunned);
}

void AMyCharacter_Base::StunTagChanged(const FGameplayTag CallBackTag, int32 NewCount)
{
    bIsStunned = NewCount > 0;
    GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 0.f : BaseWalkSpeed;
}
```

**精髓**：
- **服务器**靠 Tag 判断 → 设 `bIsStunned = true`
- **bool 是普通 UPROPERTY，必定复制** → 客户端 `OnRep_Stunned` 被调用
- **客户端完全不依赖 Tag** → 绕开动态 GE 不复制的问题

`OnRep_Stunned()` 本身可以是空的（教程版就是空的），
它的作用是「**提供一个"值变了"的回调触发点**」，AnimBP 直接读 `bIsStunned` 变量。



### 59.5 为什么 Loose Tag 要挂在 OnRep 里（★★核心洞察）

玩家的 Stun 需要挂 4 个「输入屏蔽」Tag：
`Player_Block_CursorTrace / InputHeld / InputPressed / InputReleased`
（消费点：`My_Aura_Controller.cpp` 里 `HasMatchingGameplayTag` → 直接 return 吞掉输入）

教程的 `AAuraCharacter::OnRep_Stunned()`：

```cpp
void AAuraCharacter::OnRep_Stunned()
{
    if (UAuraAbilitySystemComponent* AuraASC = Cast<...>(AbilitySystemComponent))
    {
        FGameplayTagContainer BlockedTags;
        BlockedTags.AddTag(Player_Block_CursorTrace);
        BlockedTags.AddTag(Player_Block_InputHeld);
        BlockedTags.AddTag(Player_Block_InputPressed);
        BlockedTags.AddTag(Player_Block_InputReleased);

        if (bIsStunned) { AuraASC->AddLooseGameplayTags(BlockedTags); }
        else            { AuraASC->RemoveLooseGameplayTags(BlockedTags); }
    }
}
```

**三层递进理解：**

1. **为什么不能用 `StunTagChanged` 挂？**
   玩家是 **`Mixed` 模式**，动态 GE 的 Tag 到不了客户端
   → **客户端的 `StunTagChanged` 根本不触发**。
   （反例：敌人是 `Minimal` 模式，Tag 能到，所以敌人的 `StunTagChanged` 在客户端**是会触发的**。）

2. **为什么 `OnRep_Stunned` 能行？**
   它靠 **bool 复制**触发，必定能到客户端。
   → **服务器只发"你被晕了"这个信号，客户端自己动手挂 Tag。**
   而且 **`bIsStunned` 是 `AMyCharacter_Base` 上的 Actor `UPROPERTY`**，
   走的是 **Actor 属性复制通道**，**完全不受 ASC 的 `ReplicationMode` 影响** ——
   这是它比 Tag 更可靠的根本原因。

3. **为什么用 Loose Tag？**
   因为它是**本地开关**。`My_Aura_Controller` 检查的是**本地 ASC**，
   客户端挂了就本地生效，**根本不需要复制**。

**分工总结：**

| 角色 | 负责 |
|---|---|
| `bIsStunned`（bool UPROPERTY） | **同步**：「该开灯了」 |
| `AddLooseGameplayTag` | **本地生效**：「自己按开关」 |

> ⚠️ 因此**不要在服务器挂这几个 Block Tag**：
> 服务器不需要屏蔽玩家输入，且客户端会自己挂。
> **只在 OnRep 里挂**（OnRep 只在客户端跑）。



### 59.5b ★两个 Debuff 的完整流程对比（敌人 Burn vs 玩家 Stun）

这是本次排查最有价值的一张图 —— 同样是「 `Debuff()` 造动态 GE、挂 Tag 」，
**敌人 Burn 两端都正常、玩家 Stun 客户端失效**，差别只在 `ReplicationMode`。

**共同起点（都在服务器执行）：**
```
火球/电击命中 → ExecCalc 算伤害 → ApplyDamageEffect(资产 GE) → 触发 Debuff()
  → Debuff() 里 NewObject 造动态 GE → InheritableOwnedTagsContainer.AddTag(Burn/Stun)
  → TargetASC->ApplyGameplayEffectSpecToSelf(Spec)
```
（诊断日志铁证：`[Debuff诊断]` **全程只有「端=服务器」** → 客户端从未执行 `Debuff()`）

**分支 A —— 敌人 Burn（`Minimal`）：**
```
服务器 Apply 动态 GE → 挂上 Debuff.Burn
  → ASC(Minimal) 复制「GameplayTag」给客户端（不发 GE 本体）
  → 客户端 ASC 收到 Tag → RegisterGameplayTagEvent 触发
  → My_DebuffNiagaraComponent::DebuffTagChanged → 播火焰特效 ✅
```
- 掉血靠 **`Health` 属性复制** → 客户端 OnRep_Health → 血条变化 ✅
- **客户端不需要 GE 的定义**，所以动态 GE 也没关系

**分支 B —— 玩家 Stun（`Mixed`）：**
```
服务器 Apply 动态 GE → 挂上 Debuff.Stun + 4 个 Block Tag
  → ASC(Mixed) 尝试复制「GE 本体」→ TransientPackage 无路径 → NOT Supported ❌
  → Tag 跟着 GE 一起丢失 → 客户端 ASC 没有 Debuff.Stun
  → 客户端 StunTagChanged 不触发、AnimBP 读不到 Tag → 无反应 ❌
```
- **补救（教程方案）**：`StunTagChanged` 里设 `bIsStunned = true`
  → Actor 属性复制 → 客户端 `OnRep_Stunned`
  → 客户端本地 `AddLooseGameplayTags(4 个 Block Tag)` + 停蒙太奇 → ✅

**一句话对比：**

| | 敌人 Burn | 玩家 Stun |
|---|---|---|
| ASC 模式 | `Minimal` | `Mixed` |
| 动态 GE 的 Tag 到客户端？ | ✅ 到（只发 Tag） | ❌ 不到（要发 GE） |
| 客户端驱动源 | 复制的 **Tag** | 复制的 **bool** + 本地挂 Tag |
| 掉血/特效 | Tag→特效；Health 复制→掉血 | 不需要掉血，只要动画停 |

> **结论**：**别把「动态 GE 不复制」当成万能解释。**
> 真正决定行为的是 **ASC 的 `ReplicationMode`**：
> `Minimal` 只发 Tag → 动态 GE 的 Tag 照样到；`Mixed`/`Full` 要发 GE → 动态 GE 就废了。



### 59.5c 玩家 vs 玩家（2 个客户端）必现的三条报错（★不影响功能）

**场景**：两个客户端、Listen Server，玩家 A 用电击打玩家 B。

**日志**：
```
LogNetPackageMap: Warning: FNetGUIDCache::SupportsObject:
    GameplayEffect /Engine/Transient.DynamicDebuff_My_DamageType.Lighting NOT Supported.
LogAbilitySystem: Error: FActiveGameplayEffect::PostReplicatedAdd
    Received ReplicatedGameplayEffect with no UGameplayEffect def. (BP_My_AuraPlayerState_C_1)
LogAbilitySystem: Error: Received PreReplicatedRemove with no UGameplayEffect def.
```

**注意括号里的名字变成了 `BP_My_AuraPlayerState_C_1`** —— 因为这次受害者是**玩家**，
玩家的 ASC 在 `PlayerState` 上（敌人的 ASC 在 Character 上，所以以前日志显示 `BP_Goblin_C_2`）。

**三条日志 = 动态 GE 的三个生命周期：**

| 日志 | 发生时机 |
|---|---|
| `SupportsObject ... NOT Supported` | 服务器**打包**时发现 TransientPackage 对象没有稳定路径 |
| `PostReplicatedAdd ... no def` | 客户端**想挂上**这颗 GE 时，找不到定义 |
| `PreReplicatedRemove ... no def` | 5 秒后 GE 过期，客户端**想摘掉**时再次失败 |

**为什么打敌人时不会必现、打玩家反而明显：**
- 敌人 = `Minimal` → **根本不发 GE**，所以永远不会触发这条报错
- 玩家 = `Mixed` → **会尝试发 GE 给 Owner 客户端** → 每次都失败 → 每次必现

**★ 关键结论：这个 Error 不影响功能，可以无视。**

功能之所以正常，是因为**真正驱动表现的不是那颗 GE**：
- `bIsStunned` 是 Actor `UPROPERTY` → 走 **Actor 属性复制通道** → 不受 ASC 模式影响 → 照样到客户端
- 客户端 `OnRep_Stunned` 照样触发 → 本地挂 Block Tag、停移动、停蒙太奇 ✅

> **所以：报错是"复制失败的残骸"，不是"功能失败"。**
> 学习阶段（跟着教程走）**完全可以不处理**，只在日志里看着脏。
> 但**要记住它**：将来若想让 Burn 的 DOT / GE 的 Modifier 在客户端真实生效，
> 就必须换成**资产 GE**（`TSubclassOf<UGameplayEffect>`），那时这三条报错会一起消失。

**为什么玩家 ASC 要设 `Mixed` 而不能图省事改成 `Minimal`：**
`Mixed` 是给「要在客户端做预测（prediction）的玩家」用的 ——
技能按下瞬间本地就能响应，不用等服务器回包。
改成 `Minimal` 报错会消失，但**会破坏玩家的预测能力**（操作变卡顿），不划算。

### 59.6 Tag 体系总结：Granted Tag vs Loose Tag

| | **Granted Tags**（GE 给的） | **Loose Tags**（手工挂的） |
|---|---|---|
| 怎么加 | GE 资产配 `Granted Tags`，或 `Effect->InheritableOwnedTagsContainer.AddTag()` | `ASC->AddLooseGameplayTag()` |
| **生命周期** | **跟 GE 绑定**，GE 结束自动移除 | **手动管**，自己加自己删 |
| Duration | ✅ GE 有，自动过期 | ❌ 没有，要自己 Timer |
| 复制 | ✅ 随 GE 复制 | ⚠️ 看接口 |
| 适合 | 有持续时间的效果（Burn 5s、Stun 3s） | 持久状态、**本地开关** |

**一句话：**
> **Granted Tag = "由效果产生的状态"，效果没了 Tag 就没了。**
> **Loose Tag = "我手动挂的标记"，只有我自己手动摘。**

### 59.7 三个 Loose Tag 接口的区别

| 接口 | 会复制吗 | 要求 |
|---|---|---|
| `AddLooseGameplayTag(Tag)` | ⚠️ 取决于 ASC 的 `GameplayTagCountContainer` 复制配置 | 无 |
| `AddLooseGameplayTags(Container)` | 同上（**只是复数形式，一次加一组**） | 无 |
| `AddReplicatedLooseGameplayTag(Tag)` | ✅ **明确复制** | **必须在服务器调用** |

- `AddLooseGameplayTag` vs `AddLooseGameplayTags` → **只是参数形式不同**（单个 vs 容器）
- `AddLooseGameplayTag` vs `AddReplicatedLooseGameplayTag` → **复制行为不同**
  （后者把 Tag 额外记到 `ReplicatedLooseTags`，该容器有 `DOREPLIFETIME`）

> **客户端 `OnRep` 里必须用非复制版** —— 复制版要求 Authority，客户端调用会失败。



### 59.8 敌人的 Stun 动画打断：两端都要做

之前的问题：电击松手触发 Stun 后，敌人**先播 HitReact 再切 Stun**。

**根因回顾（第 51 章）**：`Activation Blocked Tags` 只在**激活那一刻**检查，
**无法打断已经在播的蒙太奇**（按住电击时循环伤害反复激活 HitReact，松手时它正在播）。

**本次实现（两端都停）：**

```cpp
// 服务器
void AEnemy_Characte::StunTagChanged(const FGameplayTag CallBackTag, int32 NewCount)
{
    Super::StunTagChanged(CallBackTag, NewCount);
    if (bIsStunned) { StopStunMontages(); }       // ← 服务器停一次
    ...Blackboard...
}

// 客户端
void AEnemy_Characte::OnRep_Stunned()
{
    if (bIsStunned) { StopStunMontages(); }       // ← 客户端也停一次
}

void AEnemy_Characte::StopStunMontages()
{
    if (USkeletalMeshComponent* MeshComp = GetMesh())
        if (UAnimInstance* AnimInst = MeshComp->GetAnimInstance())
            AnimInst->Montage_Stop(0.1f);
}
```

**为什么两端都要停：**
- **动画蒙太奇的表现只归客户端管**，服务器调 `Montage_Stop` **不会同步**给客户端
- 服务器侧停是为了逻辑干净；客户端侧停才是**真正能看到的效果**

**踩坑记录**：
- `UAbilitySystemComponent` **没有** `StopAllMontages()` —— 那是 `UAnimInstance` 的接口。
  ASC 侧叫 `CurrentMontageStop()`，或者直接操作 `GetMesh()->GetAnimInstance()->Montage_Stop(0.1f)`。
- 辅助函数命名避开引擎接口名（用 `StopStunMontages` 而不是 `StopAllMontages`），防止混淆。

### 59.9 AI 只应修改 `My_` 开头的文件（项目铁律）

项目里存在**两套代码**：
- **教程原版**：`AuraCharacterBase` / `AuraAttributeSet` / `AuraAbilitySystemComponent` 等
- **自己的实现**：`My` / `MY_` 前缀

**规矩：非 `My_`/`MY_` 开头的文件 = 教程源码，只读，禁止修改。**
要加逻辑就在 `My_` 子类里 override / 新增。

### 59.10 顺带清理：BTTask 里的刷屏日志

`My_BTTask_MoveTo::ExecuteTask()` 里曾有一句
`UE_LOG(... "AcceptableRadius from BB: %f" ...)`。
`ExecuteTask` **每次 BTTask 节点开始执行都会调用**（敌人追人时高频重复），
多个敌人一起就刷爆日志。**调试打印排查完要清掉。**

### 59.11 Stun 动画时长的调整

「眩晕动画太久」有两种含义，改的地方不同：

| 想达到 | 改哪里 |
|---|---|
| **眩晕状态持续短一点** | 技能蓝图 Class Defaults 里的 **`DebuffDuration`**（默认 5s） |
| 动画动作本身太慢 | AnimBP 的 Sequence Player **Play Rate** |
| 动画播完还在循环抽动 | 资产名带 `_Loop` 的是循环动画，需关 Loop 或换资产 |

**链路**（`DebuffDuration` 决定一切）：
```
DebuffDuration = 5s
  → 动态 GE 持续 5s
  → 5s 后 GE 结束 → Tag 移除 → StunTagChanged(NewCount=0)
  → bIsStunned = false → 动画切走
```
`DebuffDuration` 标了 `EditDefaultsOnly` → **可在 `My_GA_Electrocute` 蓝图里直接改，不用动 C++。**

---

## 六十、ASC 复制的两套过滤机制（★修正第 59 章）

### 60.1 起因：59 章的解释不够准确

59.2 / 59.5c 的结论是「玩家是 `Mixed` → 要复制 GE 本体 → 动态 GE 无路径 → 失败」。
方向对，但**没说到根子上**，也解释不了一个关键现象：

> **为什么「旁观者客户端」能看到 Debuff 特效，而「受害者本人的客户端」看不到？**

按 59 章的说法，玩家 ASC 是 `Mixed`，那"所有客户端"都应该拿不到 Tag 才对。
实测却是一半一半。说明真正的机制不是「Mixed 会复制 GE 本体」这么简单。



### 60.2 真正的原因：`MinimalReplicationTags` 带 `COND_SkipOwner`

ASC 上跟 GE 有关的复制属性**不止一个**，各自有各自的收件人规则
（`AbilitySystemComponent.cpp:1605-1636`）：

```cpp
FDoRepLifetimeParams Params;
Params.bIsPushBased = true;          // 默认 Condition = COND_None（谁都发）

DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, ActiveGameplayEffects, Params);
...
Params.Condition = COND_SkipOwner;   // ★ 写死，和 ReplicationMode 无关
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, MinimalReplicationGameplayCues, Params);
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, MinimalReplicationTags, Params);
```

| 复制属性 | 注册时的 Condition | 实际发给谁 |
|---|---|---|
| `ActiveGameplayEffects`（GE 列表，全量） | **`COND_None`**（默认，谁都发） | ← 靠序列化内部**再被 `ReplicationMode` 过滤一次** |
| `MinimalReplicationTags`（精简 Tag） | **`COND_SkipOwner`** | 除 owner 外所有人 |
| `MinimalReplicationGameplayCues`（精简 Cue） | `COND_SkipOwner` | 除 owner 外所有人 |
| `ReplicatedLooseTags` | `COND_None` | 所有人 |
| `SpawnedAttributes`（属性） | `COND_None` | 所有人 |
| `ActivatableAbilities`（技能列表） | `COND_ReplayOrOwner` | 只有 owner |
| `BlockedAbilityBindings` | `COND_OwnerOnly` | 只有 owner |

**注意 `ActiveGameplayEffects` 的 Condition 是 `COND_None`（谁都发）** ——
它之所以最终"只发给 owner"，**完全是靠 `ReplicationMode` 在序列化函数里二次过滤**。
而 `MinimalReplicationTags` 的 `COND_SkipOwner` 是**注册时写死的，`ReplicationMode` 碰不到它**。

### 60.3 ★ 两套过滤机制（理解整个问题的钥匙）

| | 机制 | 在哪执行 | 由谁决定 |
|---|---|---|---|
| ① | **`Condition`（复制条件）** | 注册 `DOREPLIFETIME` 时指定，**网络引擎**遍历属性时执行 | 代码里写死 |
| ② | **自定义序列化内部过滤** | 属性自己实现的 `NetDeltaSerialize` 里**再筛一遍** | 变量（如 `ReplicationMode`） |

- `ActiveGameplayEffects` 用 **②**（`GameplayEffect.cpp:4037` `NetDeltaSerialize`）→ 受 `ReplicationMode` 控制
- `MinimalReplicationTags` 用 **①**（写死 `COND_SkipOwner`）

**所以「改 `ReplicationMode`」永远动不了 Tag 通道 —— 它们走的是两套完全不同的机制。**



### 60.4 两条通道 + 谁走哪条

| 通道 | 内容 | 收件人由谁决定 |
|---|---|---|
| ① `MinimalReplicationTags` | **只有 Tag**（`{Tag: 计数}`） | `COND_SkipOwner` → 除 owner 外 |
| ② `ActiveGameplayEffects` | **完整 GE 列表** | `ReplicationMode` |

玩家 ASC = `Mixed`，于是：

| 收件人 | 通道 ①（SkipOwner） | 通道 ②（Mixed） | 最终收到 |
|---|---|---|---|
| **受害者本人（owner）** | 跳过 ❌ | 发 ✅ | **只有 GE 列表** |
| **旁观者客户端** | 发 ✅ | 跳过 ❌ | **只有 minimal Tag** |

**旁观者拿到 Tag → 特效正常 ✅；owner 只能走 GE 列表 → 动态 GE 无 Def → 整颗 GE 被丢弃 → Tag 挂不上 → 特效不显示 ❌**

旁观者收到 Tag 后是怎么"挂上"的（`GameplayEffectTypes.cpp`）：

```cpp
// FMinimalReplicationTagCountMap::NetSerialize（读分支）
while (Count-- > 0)
{
    FGameplayTag Tag;
    Tag.NetSerialize(Ar, Map, bOutSuccess);
    TagMap.FindOrAdd(Tag) = 1;      // ← Tag 写进本地 map
}
...
UpdateOwnerTagMap();                 // :1327-1334

// → Owner->SetTagMapCount(Tag, Count)  → 本地 ASC 的 Tag 计数真的变了
//   → RegisterGameplayTagEvent 回调触发 → DebuffTagChanged → Activate() → 特效 ✅
```



### 60.5 为什么「把玩家改成 `Minimal`」是死路

一个很容易想到的"修法"：既然 `Mixed` 让 owner 走坏掉的 GE 列表，
那改成 `Minimal`（谁都不发 GE 列表）不就好了？

**不行。** 因为：

- 通道 ② 的收件人由 `ReplicationMode` 决定
- 通道 ① 的收件人由**写死的 `COND_SkipOwner`** 决定
- **两者不联动** —— 关了 ②，① 依然跳过 owner

| 模式 | 通道 ② | 通道 ① | owner 实际拿到 |
|---|---|---|---|
| `Full` | 发给所有人 | 不启用 | ② → 动态 GE 无 Def → **丢弃** ❌ |
| `Mixed`（现状） | 只发给 owner | 跳过 owner | ② → 坏 ❌ |
| `Minimal` | 谁都不发 | 跳过 owner | **两条都没有** ❌ |

三种模式 owner 全是 ❌，只是坏法不同。

**而且 `Full` 也救不了** —— 有通道 ≠ 有货：

```cpp
// GameplayEffect.cpp:1825-1829  FActiveGameplayEffect::PostReplicatedAdd
if (Spec.Def == nullptr)
{
    ABILITY_LOG(Error, TEXT("...Received ReplicatedGameplayEffect with no UGameplayEffect def."));
    return;                          // ← 直接返回
}
...
// GameplayEffect.cpp:1888 —— 加 Tag / 加 Modifier 在这一行，永远执行不到
InternalOnActiveGameplayEffectAdded(*this);
```

**引擎自己也劝退**（`AbilitySystemComponent.h:81-89`）：

> `Minimal` —— *Note: this does not work for Owned AbilitySystemComponents (Use Mixed instead).*
> `Mixed` —— *Only replicate minimal gameplay effect info to simulated proxies but full info to owners and autonomous proxies*

> **修正 59.5c**：那里写的「改成 Minimal 会破坏玩家的预测能力」方向对，
> 但更准确的原因是 —— **`COND_SkipOwner` 与 `ReplicationMode` 无关，
> 改 Minimal 后 owner 两条通道都没有**。
> 报错消失只是因为"不再尝试发 GE"，不是修好了。



### 60.6 `ReplicationMode` 是「服务器端的逐连接发送策略」

它**不是客户端的属性，也不是"角色"的属性**。

**证据一：它不复制。**
```cpp
// AbilitySystemComponent.h:245-246
/** How gameplay effects are replicated */
EGameplayEffectReplicationMode ReplicationMode;   // ← 没有 UPROPERTY(Replicated)
```
只存在于**拥有权威的那一份 ASC（服务器）**上。

**证据二：判断只在发包时、且针对当前连接执行。**
```cpp
// GameplayEffect.cpp:4039-4041
// these tests are only necessary when sending     ← 只在发送时
if (DeltaParms.Writer != nullptr && Owner != nullptr)
{
    ...
    // 判定「当前这一条连接」是不是 owner 的
    if (!ParentOwner->IsOwnedBy(Connection->OwningActor) && (ParentOwnerNetConnection != Connection))
        return false;
}
```

服务器上只有**一份** B 的 ASC（`Mixed`），给 N 个客户端发 B 的数据时，**对每条连接各跑一遍**：

| 服务器正在往谁发 | 判定 | 结果 |
|---|---|---|
| B 自己的连接 | 是 owner | 发 ②；① 跳过它 |
| A 的连接 | 不是 owner | 不发 ②；① 发给它 |

**「Mixed」这个名字的意思就是「两种发法混合使用」**：对 owner 发全量，对其他人发精简。
旁观者客户端（B 在它机器上只是 simulated proxy）**没有任何选择权**，只是被动收到服务器挑给它的那一份。

**设在哪**：它是 ASC 的成员，所以在"能拿到 ASC 的地方"设 ——
玩家 ASC 在 PlayerState 上 → `My_AuraPlayerState.cpp:15`；
敌人 ASC 在 Character 上 → `Enemy_Characte.cpp:76`。

**区分标准不是「角色 vs 敌人」，而是「这个 ASC 有没有 owner」**：

| 情况 | 该用 | 理由 |
|---|---|---|
| 有 owner（玩家） | `Mixed` | owner 要完整信息做预测/UI；其他人只看状态 |
| 无 owner（AI/敌人） | `Minimal` | 没有"本人"概念，所有人都只看状态 |
| 不差带宽（单人/开发期） | `Full` | 全发最简单（引擎默认值，`AbilitySystemComponent.cpp:62`） |

> 顺带：对**无 owner** 的 ASC，`Minimal` 和 `Mixed` 在两条通道上效果**一致**
> （GE 列表对谁都不发、minimal 对谁都发）。差别只在 GameplayCue 预测键的细节
> （`AbilitySystemComponent.cpp:1326`），而那是给"有 owner 的客户端"防重复播放用的，对 NPC 无意义。
> 所以敌人用 `Minimal` 主要是**语义正确**。

**★ `ReplicationMode` 只在「复制/发包阶段」起作用**：
GE 的**应用阶段**（`ApplyGameplayEffectSpecToSelf` → 进容器 / 改属性 / 挂 Tag）**完全不看它**。



### 60.7 本次修复：特效改由复制 bool 驱动

**问题**：`OnRep_Stunned()` 里漏了 `StunDebuffComponent->Activate()/Deactivate()`；
`AMyCharacter_Base` 里**只有 `bIsStunned`，没有 `bIsBurned`** → 玩家自己的燃烧特效也看不到。

**思路**：把特效挂到「一定送得到」的信道上 —— **角色自身的属性复制**，与 ASC 的 `ReplicationMode` 完全无关。

| 文件 | 改动 |
|---|---|
| `My_Character/MyCharacter_Base.h` | 新增 `bIsBurned`（`ReplicatedUsing = OnRep_Burned`）、`OnRep_Burned()`、`BurnTagChanged()` |
| `My_Character/MyCharacter_Base.cpp` | `DOREPLIFETIME(..., bIsBurned)`；`BurnTagChanged()` 里 `bIsBurned = NewCount > 0`；空 `OnRep_Burned()` |
| `My_Character/Aura_Character.h` | `virtual void OnRep_Burned() override;` |
| `My_Character/Aura_Character.cpp` | ① `My_InitAbilityActorInfo` 注册 `My_Debuff_Burn` 监听；② `OnRep_Stunned` 补 `StunDebuffComponent->Activate()/Deactivate()`；③ 新增 `OnRep_Burned()` → `BurnDebuffComponent->Activate()/Deactivate()` |

```cpp
void AAura_Character::OnRep_Stunned()
{
    ...
    if (bIsStunned) { AuraASC->AddLooseGameplayTags(BlockedTags); StunDebuffComponent->Activate(); }
    else            { AuraASC->RemoveLooseGameplayTags(BlockedTags); StunDebuffComponent->Deactivate(); }
}

void AAura_Character::OnRep_Burned()
{
    if (bIsBurned) { BurnDebuffComponent->Activate(); }
    else           { BurnDebuffComponent->Deactivate(); }
}
```

**分工**：服务器 + 其他客户端继续走 `DebuffTagChanged`（Tag 通道本来是好的），
owner 走 `bIsStunned` / `bIsBurned`。两边都调 `Activate()`，幂等，不叠加。

> ⚠️ **两条 `no UGameplayEffect def` 报错仍然会出现** —— 本次没动 GE，
> 只是让特效改走另一条信道。想消掉必须换**资产 GE**（见 59.3 方案 ①）。

### 60.8 项目约定更新：`My_` 目录下的文件也可改

原规矩：「只改文件名以 `My_` / `MY_` 开头的文件」。
本次放宽为：**文件名前缀 或 所在目录前缀**满足其一即可。

- ✅ `My_Character/Aura_Character.cpp`（目录带 `My_`，文件名不带）
- ❌ `Source/Aura/Private/Character/AuraCharacterBase.cpp`（两者都不满足 = 教程源码，只读）

---

## 六十一、投射物追踪的复制方案简化（SetReplicateMovement）

### 61.1 原来的复杂设计

为了修「客户端火球不追踪」，`My_ProjectileActor` 上做了一整套**复制属性**：
`HomingTargetActor` / `HomingTargetLocation` / `bHomingEnabled` / `HomingAcceleration`
+ `OnRep_HomingSetup` + `ApplyHomingSetup`。



### 61.2 其实一行就够

```cpp
// My_ProjectileActor::BeginPlay()
SetReplicateMovement(true);
```

**原理**：`UProjectileMovementComponent` 的属性**一个都不复制**
（`bIsHomingProjectile` / `HomingTargetComponent` / `HomingAccelerationMagnitude` 全是纯本地的）。
而追踪只在服务器的 `SpawnProjectiles` 里设置。
打开「移动复制」后，**服务器算出来的位置**会随 `FRepMovement` 复制到客户端，客户端跟着走即可。

```cpp
// Actor.cpp —— 位置复制由 bReplicateMovement 开关控制
DOREPLIFETIME_ACTIVE_OVERRIDE_FAST(AActor, ReplicatedMovement, IsReplicatingMovement())
```

**踩坑**：`bReplicateMovement` **默认是 `false`**
（`AActor::InitializeDefaults()` 里没赋初值，`Actor.h` 里也没有类内初始化器）。
旁证：`APawn` 构造函数里显式写 `true`，`AInfo` / `AGameStateBase` 显式写 `false`。
所以**必须自己打开**，否则位置不会复制。

客户端侧的跟随方式：`OnRep_ReplicatedMovement()` → `PostNetReceiveVelocity()`（空实现）
+ `PostNetReceiveLocationAndRotation()` → `SetActorLocationAndRotation(..., bSweep=false)` ——
**硬拽**到服务器位置。客户端本地 `ProjectileMovement` 照样 tick，只是每帧被拽回去。

### 61.3 改动清单

| 文件 | 改动 |
|---|---|
| `My_AbilityActor/My_ProjectileActor.h` | 删掉 4 个复制属性、`GetLifetimeReplicatedProps`、`OnRep_HomingSetup`、`ApplyHomingSetup`；**保留** `HomingTargetSceneComponent` |
| `My_AbilityActor/My_ProjectileActor.cpp` | 删掉整个 homing 复制段；`BeginPlay` 里加 `SetReplicateMovement(true)` |
| `MY_AbilitySystem/Ability/My_AuraFireBolt.cpp` | `SpawnProjectiles` 改回「服务器直接设组件」（教程同款） |

**为什么 `HomingTargetSceneComponent` 要保留**：
`ProjectileMovement->HomingTargetComponent` 是 `TWeakObjectPtr`，**不构成强引用**。
追踪地面点时临时造的那个虚拟组件，不自己持有就会被 GC 回收 ——
表现为"飞一会儿突然不追踪了"。所以用 `UPROPERTY() TObjectPtr<USceneComponent>` 强引用住它。

---

## 六十二、长按电击蓝量耗尽 → `TargetASC == nullptr`：弱指针 + PendingKill

### 62.1 现象

长按电击打一个高血量敌人，蓝量耗尽时报访问违例。调试器停在 `My_ExeCalc_Damage.cpp`：
`TargetASC: NULL`、`TargetAvatar: NULL`，而 `SourceASC` / `SourceAvatar` 正常。



### 62.2 根因：`TargetASC` 是弱指针，目标一进 PendingKill 就变 null

`GetTargetAbilitySystemComponent()` 拿到的**不是裸指针**：

```cpp
// GameplayEffectExecutionCalculation.h:187
TWeakObjectPtr<UAbilitySystemComponent> TargetAbilitySystemComponent;
```

赋值链：

1. 构造函数从 `InTargetAbilityComponent` 取（`GameplayEffectExecutionCalculation.cpp:18`）
2. 调用点在 `GameplayEffect.cpp:2048 / 2167`，传的是 `FActiveGameplayEffectsContainer::Owner`
3. `Owner` 由 `RegisterWithOwner` 设置（`GameplayEffect.cpp:1974`），
   在 `AbilitySystemComponent.cpp:204` 的 `InitializeComponent` 里
   `ActiveGameplayEffects.RegisterWithOwner(this)`

→ `TWeakObjectPtr::Get()` 对**不可达对象（PendingKill / Garbage）返回 nullptr**
→ `TargetASC == NULL` 只有一种解释：**目标 ASC 已经被标记销毁**

`TargetAvatar` 同理：`GetAvatarActor()` 读的 `AbilityActorInfo->AvatarActor` 也是弱指针，
一起变空 → 三元表达式落到 `nullptr` 分支 → 空指针上 `->Implements<UMy_CombatInterface>()`
（UObject 成员函数）= 访问违例。

### 62.3 为什么没炸在 `ApplyDamageEffect`

```cpp
// AbilitySystemGlobals.cpp:191  GetAbilitySystemComponentFromActor
// 只 Cast<IAbilitySystemInterface> 就返回裸指针，【不做 IsValid 检查】
```

→ 目标 PendingKill 但内存还在时，`Params.TargetASC` 仍是**非空**，
`ApplyGameplayEffectSpecToSelf`（虚函数）照样能调进去 → 到 ExecCalc 里弱指针才解析成 null。

**这就是"报错位置和真正原因隔了两层"的原因。**

### 62.4 目标什么时候会进 PendingKill

- `AEnemy_Characte::Die()` → `SetLifeSpan(LifeSpan)`（`Enemy_Characte.cpp:44-50`）
- `LifeSpan = 5.f`（`Enemy_Characte.h:58`）→ **敌人死后 5 秒被 `Destroy()`**
- 电击在激活时把目标缓存进 `AddtionTarget` 数组，`DamageAndCostTimer` 每 tick 重新 `ApplyDamageEffect`
- BP 里没有把死亡 Actor 移出数组的逻辑 → 死掉的目标还留在数组里
- → 目标死亡 → 5 秒后销毁 → 下一 tick 命中 PendingKill 目标 → 崩

### 62.5 两层防护

| 层 | 挡什么 | 实现 |
|---|---|---|
| BP `Is Valid` | 目标 ASC 已变成 PendingKill / Garbage | `Get Ability System Component(Actor)` → `Is Valid` → `Branch` |
| C++ 空判 | ASC 还在，但 `AvatarActor` 已被 `ClearActorInfo` 清空 | `My_ExeCalc_Damage.cpp` 开头 4 指针空判 + `My_AuraAbilitySystemLibrary.cpp` 的 ASC 空判 |

`::IsValid` 的定义（`Object.h:1731-1738 / 1762-1765`）：

```cpp
FORCEINLINE bool IsValid(const UObject* Test)
{
    return Test && FInternalUObjectBaseUtilityIsValidFlagsChecker::CheckObjectValidBasedOnItsFlags(Test);
}
// → return !Test->HasAnyFlags(RF_InternalPendingKill | RF_InternalGarbage);
```

**为什么判 ASC 而不是判 Actor**：变成 PendingKill 的正是 **ASC 组件**，
而 `GetAbilitySystemComponentFromActor` 恰好不做这个检查 —— `IsValid(ASC)` 刚好卡在这个缺口上。

### 62.6 ⚠️ 一个容易想歪的点

「`Instancing Policy = Instanced Per Execution`，所以数组里是空的，不用清」——
**结论对，理由差一步**。

脏数据是**同一次激活内**产生的：一直按着 → 额外目标死 → 5 秒后销毁 → 同一实例的下一 tick 就命中。
跟实例策略没关系。真正让它安全的是新加的 `IsValid` 守卫。

---

## 六十三、电击连锁只打敌人：多目标筛选与阵营判定

### 63.1 问题

2 人联机时，电击的连锁会**连到队友身上**，三个后果：

1. 给队友挂 `My_Enemy.Status.ShockLoop` + `GameplayCue.My_ShockLoop` —— 对玩家没有意义
2. **对队友打 Lightning 伤害**
3. 而 `DamageToDebuff` 里 **`My_DamageType_Lighting` → `My_Debuff_Stun`**（`Singleton.cpp:332`）
   → 等于顺手把队友**控住**，多人下就是实打实的友伤

### 63.2 为什么会被收进来

`GetLivePlayersWithRadius`（`My_AuraAbilitySystemLibrary.cpp:321`）是按 `IMy_CombatInterface` 收人的，
**附近的其他玩家同样会被收进来**（它只排除了施法者和主目标）。

### 63.3 修法：用现成的 `IsNotFriend` 过滤

```cpp
// My_AuraBeamSpell.cpp StoreAdditionalTargets
if (AActor* SourceAvatar = GetAvatarActorFromActorInfo())
{
    OverlappingActors.RemoveAll([SourceAvatar](AActor* Candidate)
    {
        return !IsValid(Candidate) || !UMy_AuraAbilitySystemLibrary::IsNotFriend(SourceAvatar, Candidate);
    });
}
```

`IsNotFriend`（`My_AuraAbilitySystemLibrary.cpp:396`）靠 **Actor Tag `Player` / `Enemy`** 判阵营，
`My_ProjectileActor.cpp:79` 已经在用同一套。

### 63.4 ⚠️ 排查提示

Source 里**没有任何一处写 `Player` / `Enemy` Actor Tag，只在读** ——
标签是**蓝图里配的**（玩家 BP 有 `Player`、敌人 BP 有 `Enemy`，字符串取证过）。
如果哪天过滤静默失效，先回 BP 里确认这两个 Actor Tag 还在。

---

## 六十四、能力结束时的清理：位置决定一切（★ 本章最有价值）

这一个 bug 前后磨了六轮，每一轮排除一个错误假设。
**把六轮串起来看，才能看清"清理逻辑该放哪"这件事的本质。**

### 64.1 六轮演进

| 轮次 | 现象 | 定位到的原因 |
|---|---|---|
| 1 | 蓝量耗尽后 Block Tag / ShockLoop Tag / Cue 全残留 | **清理没挂在蓝量耗尽会走的链上** |
| 2 | 加了清理，客户端敌人还是 idle | **Loose Tag 的 Add 侧没勾 `Should Replicate`** |
| 3 | 两边都进清理了，客户端特效还是不消失 | **Cue 容器「不去重 + 只删一条」** |
| 4 | 松手能清、蓝量耗尽清不掉 | **客户端预测结束 → 服务器被远程结束（不对称）** |
| 5 | 搬进 `OnEndAbility` 后仍有残留 | **客户端删 Cue 需要"预测窗口"，而蓝量耗尽路径没有** |
| 6 | 定稿 | `OnEndAbility` + 按类型分工 |

### 64.2 根因 ①：清理挂的位置 = 它只在谁身上跑

蓝量耗尽时的蓝图分支：

```
CommitAbilityCost → Branch(Return Value)
    True  → Apply Damage
    False → Print String("no mana") → Clear Timer and End Ability and Commit Cool Down
```

`ClearTImerAndEndAbilityAndCommitCoolDown` 是**普通 BP 函数，谁调用谁执行**。

1. 蓝量是**客户端预测**先见底 → **客户端**走 False 分支
2. 客户端 `EndAbility` 通过 `ServerEndAbility` RPC（`AbilitySystemComponent_Abilities.cpp:1919`）
   把服务器上的能力**远程结束**
3. **服务器是被远程结束的，它自己从来没执行过那个函数** → 服务器上的 Cue 一次都没清

**而松手那条路两边都跑**，因为 `WaitInputRelease` 是**对称**的：
`OnReleaseCallback`（`AbilityTask_WaitInputRelease.cpp:18-49`）在预测客户端上
`ASC->ServerSetReplicatedEvent(InputReleased, ...)` → 服务器也触发。

### 64.3 ★★ 正解：`OnEndAbility`

```cpp
// GameplayAbility.cpp:635   UGameplayAbility::EndAbility 里第一件事
K2_OnEndAbility(bWasCancelled);      // 同步立即，两边都跑
```

声明：`GameplayAbility.h:593-594`

```cpp
UFUNCTION(BlueprintImplementableEvent, DisplayName="OnEndAbility")
void K2_OnEndAbility(bool bWasCancelled);
```

- 客户端本地结束 → 客户端跑 ✓
- 服务器被 `ServerEndAbility` 远程结束 → 服务器跑 ✓（晚约 1 RTT）
- 松手 / 蓝量耗尽 / 被打断 / 死亡 → **全路径覆盖** ✓



### 64.4 ★★ 根因 ②：客户端删 Cue 需要"预测窗口"

```cpp
// AbilitySystemComponent.cpp:1378
void UAbilitySystemComponent::RemoveGameplayCue_Internal(Tag, Container)
{
    if (IsOwnerActorAuthoritative()) { ...Container.RemoveCue(Tag); ... }  // 服务器：真删 + 复制
    else if (ScopedPredictionKey.IsLocalClientKey())                       // ← 客户端唯一通路
    { Container.PredictiveRemove(Tag); }
    // 否则：连 InvokeGameplayCueEvent 都没有，纯空操作
}
```

**这解释了"同一个函数，松手能清、蓝量耗尽清不掉"**：

| 路径 | 有没有预测窗口 | 客户端那句 Remove |
|---|---|---|
| 松手 | `AbilityTask_WaitInputRelease.cpp:31` 开了 `FScopedPredictionWindow`，而 `OnRelease.Broadcast()` 在**窗口内** | **真的执行了** `PredictiveRemove` → 特效立刻消失 |
| 蓝量耗尽 | 走 `DamageAndCostTimer` 定时器回调，**不在任何窗口** | `ScopedPredictionKey` 无效 → **什么都没干** |

预测键机制备查：

- `FScopedPredictionWindow(ASC, bCanGenerateNewKey=true)`（`GameplayPrediction.cpp:263`）
- `GenerateDependentPredictionKey`（`:74`）**不 check 有效性** → 从无效键出发也能拿到有效键
- `IsLocalClientKey()` = `Current > 0 && !bIsServerInitiated`（`GameplayPrediction.h:351`）
- 析构 `:313` `ScopedPredictionKey = RestoreKey` → 窗口结束后键被还原（通常还原成无效）

### 64.5 ★★ 根因 ③：Cue 容器的两个致命特性

`FActiveGameplayCueContainer`（`GameplayCueInterface.cpp`）：

1. **`AddCue`（:220-235）不去重**：`GameplayCues[GameplayCues.AddDefaulted()]` 直接追加
   → 客户端「本地预测加一次 + 服务器复制一次」= **两条同 Tag 的 Cue**
2. **`RemoveCue`（:239-257）只删第一条就 `return`**，且**客户端也会 `MarkArrayDirty()`**

```cpp
GameplayCues.RemoveAt(idx);
MarkArrayDirty();            // 客户端也会标脏 → 与服务器的 ArrayReplicationKey 对不上
Owner->UpdateTagMap(Tag, -1);
return;                      // 只删一条
```

→ 删一条剩一条（特效不消失）+ FastArray 失步 → 服务器下次全量重传把删掉的又送回来。

**服务器为什么没问题**：它是权威，不吃自己的复制 → 只有一条 → 删掉就是真删掉。



### 64.6 ★ 复制通道：这两个都是**无条件复制**

```cpp
// AbilitySystemComponent.cpp:1605-1636  GetLifetimeReplicatedProps
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, ActiveGameplayCues, Params);   // :1614 无 Condition
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, ReplicatedLooseTags, Params);  // :1618 无 Condition
```

→ 服务器一改，客户端必到。**所以"全部只在服务器做"是可行且最稳的。**

Loose Tag 蓝图节点（`AbilitySystemBlueprintLibrary.cpp:1067/1084`）：

```cpp
AddLooseGameplayTags(Actor, Tags, bShouldReplicate):
    ASC->AddLooseGameplayTags(Tags);                                    // → UpdateTagMap(+1)，只影响本端
    if (bShouldReplicate) ASC->AddReplicatedLooseGameplayTags(Tags);    // → 写 ReplicatedLooseTags，复制给客户端
```

`Should Replicate` 组合表：

| add 勾 | remove 勾 | 客户端结果 |
|---|---|---|
| ❌ | ❌ | 客户端从来没这个 Tag |
| ✅ | ✅ | 正确 |
| ✅ | ❌ | **客户端摘不掉**（Block Tag 卡住 = 不能移动） |
| ❌ | ✅ | 无所谓 |

### 64.7 ★ 为什么"只改 Remove 侧"会失败

客户端若在预测窗口内跑了 Add → `PredictiveAdd`（`GameplayCueInterface.cpp:301`）：

```cpp
void FActiveGameplayCueContainer::PredictiveAdd(const FGameplayTag& Tag, FPredictionKey& PredictionKey)
{
    Owner->UpdateTagMap(Tag, 1);     // ← 只加计数，不往 GameplayCues 数组塞条目
    PredictionKey.NewRejectOrCaughtUpDelegate(...OnPredictiveGameplayCueCatchup...);
}
```

之后服务器 `AddCue` 复制下来 → `PostReplicatedAdd` → 再 `+1` → **计数 = 2**；
服务器删时只 `-1` → **永久留 1**。

### 64.8 ★ `EndAbility` 尾部有引擎自动清理

```cpp
AbilitySystemComponent->RemoveLooseGameplayTags(ActivationOwnedTags);
if (UAbilitySystemGlobals::Get().ShouldReplicateActivationOwnedTags())
{ AbilitySystemComponent->RemoveReplicatedLooseGameplayTags(ActivationOwnedTags); }
for (FGameplayTag& CueTag : TrackedGameplayCues) { AbilitySystemComponent->RemoveGameplayCue(CueTag); }
TrackedGameplayCues.Empty();
```

- **施法者自己的 Tag 改配 `ActivationOwnedTags`** → 每条结束路径两边自动摘，不用再手写 Add/Remove
  （默认 `ShouldReplicateActivationOwnedTags() = false` → 各机器加各机器删，天然对称）
- ⚠️ `TrackedGameplayCues` **只覆盖能力自己 `AddGameplayCueToOwner` 加的 Cue**；
  `Add Gameplay Cue On Actor`（`UGameplayCueFunctionLibrary`）不在名单
  → **目标身上的 Cue 还是得手清**



### 64.9 `EndAbility` 完整时序

```
K2_EndAbility()  (BP 调用)
 └─ EndAbility(...)
      ├─ ScopeLockCount > 0 ? → 塞进 WaitingToExecute，延后
      ├─ bIsAbilityEnding = true
      ├─ ★ K2_OnEndAbility(bWasCancelled)          // :635，同步立即，两边都跑
      ├─ if (bIsActive == false) return;            // ★ 在 OnEndAbility 里再调 K2_EndAbility 会踩这里，
      │                                             //   引擎后续清理（含 ServerEndAbility RPC）全被跳过
      ├─ RemoveActionsForObject + ClearAllTimersForObject(this)   // :648 引擎自动清 timer
      ├─ OnGameplayAbilityEnded / WithData 广播
      ├─ bIsActive = false
      ├─ 所有 Task->TaskOwnerEnded(); ActiveTasks.Reset()
      └─ ASC:
           ├─ ReplicateEndOrCancelAbility()   // 客户端在这里才发 ServerEndAbility RPC
           ├─ RemoveLooseGameplayTags(ActivationOwnedTags)
           ├─ RemoveReplicatedLooseGameplayTags(...)（看 ShouldReplicateActivationOwnedTags）
           └─ RemoveGameplayCue(TrackedGameplayCues...)
```

`FAbilitySystemTweaks::ClearAbilityTimers` **默认 = 1**（`GameplayAbility.cpp:36`）
→ 能力的 timer 引擎自己清。

### 64.10 定稿分工

| 清什么 | 放哪 |
|---|---|
| `GameplayCue.My_ShockLoop`（主 + 额外目标） | **只服务器**（包 `HasAuthority` True） |
| `My_Enemy.Status.ShockLoop` Loose Tag | **只服务器 + 勾 Should Replicate** |
| 施法者自己的 `My_Player.Block.*` / `My_Player.Status.ShockLoop` | 能力资产 `Activation Owned Tags`（引擎自动摘） |
| **Add 侧（Cue + Loose Tag）** | **也必须只在服务器** ← 前几版漏掉的关键 |

> ★ **硬规则**：同一个东西的「加」和「删」必须在同一侧执行，`Should Replicate` 必须一致。
> 最稳的形态是「全部只在服务器做，客户端零本地状态，全靠复制」—— 天生对称，不可能失配。

验证：蓝量耗尽时日志应出现 `Server: Go Clear`，**不再有** `Client 1: Go Clear`；
客户端特效晚约 1 RTT 消失。

顺带：`Print String` 是 Development Only，正式版会被剔除，调试完记得删。

---

## 六十五、`0x80000003`：GameplayCue 参数里的等级只有 5 bit（★）

### 65.1 现象

给某个敌人把 `Level` 设成 1000

```cpp
// Enemy_Characte.h:72-74
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Class Default")
int32 Level = 1;
```

敌人**近战攻击**命中时崩：异常 `0x80000003`，调试器停在 `FArchive::IsLoading()` 的
`return ArIsLoading;`。



### 65.2 ⚠️ 先纠正一个误导：那一行不是崩溃点

**`0x80000003` 是断点指令（`EXCEPTION_BREAKPOINT`）**，在 UE 里等于
`check` / `checkf` / `ensure` / `ensureMsgf` 被触发。
**`0xC0000005` 才是空指针访问违例** —— 先按异常码分类，能省一半时间。

`FArchive::IsLoading()` 是个一行的内联 getter（`return ArIsLoading;`），
**它本身不可能崩**。调试器之所以显示这一行，是因为断言的 `ensureMsgf` 正好在它**相邻行**，
内联展开后 IP 被归到了那一行：

```cpp
// GameplayEffectTypes.cpp:1064-1072
if (RepBits & (1 << REP_GELevel))
{
    ensureMsgf(GameplayEffectLevel <= MAX_LEVEL, TEXT("...GameplayEffectLevel of %d"), GameplayEffectLevel);  // :1066
    if (Ar.IsLoading())        // ★ :1067 —— 紧贴 ensureMsgf 的下一行
    { GameplayEffectLevel = 0; }
    Ar.SerializeBits(&GameplayEffectLevel, NUM_LEVEL_BITS);
}
if (RepBits & (1 << REP_AbilityLevel))
{
    ensureMsgf(AbilityLevel <= MAX_LEVEL, TEXT("...AbilityLevel of %d"), AbilityLevel);                        // :1076
    if (Ar.IsLoading())        // ★ :1077
    { AbilityLevel = 0; }
    Ar.SerializeBits(&AbilityLevel, NUM_LEVEL_BITS);
}
```

> 经验：**调试器停在某个「一行内联 getter」上时，别信那一行** ——
> 去看「调用堆栈」和「输出」窗口（`Ensure condition failed: ...` 那行会带上实际数值）。

### 65.3 为什么是 31

```cpp
// GameplayEffectTypes.cpp:944-945
static const uint8 NUM_LEVEL_BITS = 5; // need to bump this up to support 20 levels for AbilityLevel
static const uint8 MAX_LEVEL = (1 << NUM_LEVEL_BITS) - 1;   // ★ 31
```

`FGameplayCueParameters` 是要**复制到所有客户端**的。
等级字段如果按 int32 传就是 32 bit，用 `SerializeBits(..., 5)` 只要 **5 bit** —— **纯粹为了省带宽**。
注释写得很直白：设计时只打算支持到 **~20 级**。

|  |  |
| --- | --- |
而且 `:1012` 是 `if (AbilityLevel != 1) RepBits |= (1 << REP_AbilityLevel);`
—— **值等于 1 时这个字段根本不进复制流**，那个 ensure 也就不会跑。

**这是引擎硬限制，绕不过去**（除非改引擎源码）。



### 65.4 ★★ 关键：Cue 里的 `AbilityLevel` 不是你手填的

`Make Gameplay Cue Parameters` 节点上明明写着 `Ability Level = 1`，崩溃依然发生 ——
因为**等级有两个来源**：

```cpp
// GameplayEffectTypes.cpp:176-182  值在这里被写进 context
void FGameplayEffectContext::SetAbility(const UGameplayAbility* InGameplayAbility)
{
    ...
    AbilityLevel = InGameplayAbility->GetAbilityLevel();          // ★ = 技能 spec 等级
}
```

```cpp
// GameplayEffect.cpp:794-802  再从这里"抄"进 RPC Spec
FGameplayEffectSpecForRPC::FGameplayEffectSpecForRPC(const FGameplayEffectSpec& InSpec)
    : Level(InSpec.GetLevel())
    , AbilityLevel(InSpec.GetEffectContext().GetAbilityLevel())   // ★ 从 context 抄
```

```cpp
// AbilitySystemGlobals.cpp:279-280  最后进 Cue 参数
CueParameters.GameplayEffectLevel = Spec.GetLevel();
CueParameters.AbilityLevel        = Spec.GetAbilityLevel();
```

完整链路：

```
敌人 Level = 1000
 → 技能 spec 等级 = 1000             (GiveStartupAbilities)
 → EffectContext.AbilityLevel = 1000 (MakeEffectContext → SetAbility)
 → SpecForRPC.AbilityLevel = 1000    (GameplayEffect.cpp:802)
 → CueParameters.AbilityLevel = 1000 (AbilitySystemGlobals.cpp:280)
 → ensureMsgf(<= 31) → 0x80000003    (GameplayEffectTypes.cpp:1076)
```

**所以节点上填 1 完全没问题；崩的是"从技能 EffectContext 带过来"的那条链。**

### 65.5 为什么"之前设 1000 没崩"

这个断言是**路径依赖**的，要三个条件同时成立：

| # | 条件 | 说明 |
|---|---|---|
| 1 | **有客户端在接收复制** | 断言只在 `NetSerialize` 的 **loading 侧**跑；服务器是权威，不吃自己的复制 → **单机 / 纯 Server 永远不崩** |
| 2 | **参数里的等级 ≠ 1** | 等于 1 时该字段压根不进复制流（`:1012`） |
| 3 | **那条带 Cue 的路径真的被走到** | 敌人得真的用近战技能命中，且 cue 真的激活复制出去 |

旁证：扫 `Saved/Logs/` 全部历史日志，**一条 `Ensure condition failed` 都没有**
—— 每次都是 VS 抢先把进程停住，UE 来不及写日志。

### 65.6 修法

在**技能等级的入口**夹住（`My_AuraAbilitySystemLibrary.cpp` 的 `GiveStartupAbilities`）：

```cpp
const int32 AbilityLevel = FMath::Clamp(IMy_CombatInterface::Execute_GetPlayerLevel(ASC->GetAvatarActor()), 1, 31);
FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, AbilityLevel);
```

夹在"角色等级 → 技能 spec 等级"这一步，后面整条链（context → spec → cue 参数）全都 ≤ 31。

**副作用：无。**

- **属性强度不受影响** —— 属性走 `GiveDefaultAttributes(Level)` 那条独立路径，仍用真实等级取曲线
- 技能等级 1000→31，但 `GetValueAtLevel` 对超范围等级本来就 clamp 到曲线端点，实际取值不变

### 65.7 ⚠️ 遗留风险

`GiveDefaultAttributes` 里 `MakeOutgoingSpec(PrimaryAttributes/Secondary/Vital, level, ...)`
—— 这三个 GE 的 `Spec.Level` 仍是真实等级。
目前不崩（它们没挂 GameplayCue），但**如果以后给它们加了 Cue**，会从
`GameplayEffectTypes.cpp:1066` 的 `GameplayEffectLevel` 那条断言崩。
届时不能靠改代码夹（夹了属性会变弱），得改曲线表数据。

---

## 六十六、主动能力 vs 被动能力：两条生命周期（★ 实现被动能力前的必读）

### 66.1 一句话区分

| | 主动能力 | 被动能力 |
|---|---|---|
| 模型 | **请求式**：玩家发起，能力自己收尾 | **托管式**：ASC 发起，ASC 通知收尾 |
| 生命周期 | 秒级（按键 → 播完 → 结束） | 常驻（装备 → 一直活着 → 被换下才结束） |
| 需要委托吗 | **不需要** | **需要**（`DeactivatePassiveAbility`） |

根源：主动能力的"结束条件"写在能力自己内部（蒙太奇播完 / 事件到达 / 松手），所以它既是发起者也是终结者；被动能力装备后常驻，**没有自然结束点**，"该结束了"这个信息只存在于 ASC 那一侧（玩家在技能树里换槽），能力自己感知不到。



### 66.2 主动能力的五步

**① 授予** —— `AddCharacterAbilities`（`AuraAbilitySystemComponent.cpp:52-66`）

```cpp
FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);   // ★ 绑键位（被动没有）
AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
GiveAbility(AbilitySpec);                                              // ★ 只给，不激活
```

**② 装槽** —— `ServerEquipAbility`（:336-387）

`if (IsPassiveAbility(*AbilitySpec))` 是分水岭，主动能力跳过整块，只拿槽位 Tag。**装上 ≠ 激活**。

**③ 激活** —— 玩家按键，三个输入函数分工

| 函数 | 时机 | 做什么 |
|---|---|---|
| `AbilityInputTagPressed`（:78-93） | 按下瞬间，1 次 | 只标 `AbilitySpecInputPressed`，**不激活** |
| `AbilityInputTagHeld`（:95-110） | 按住期间，**每帧** | **`TryActivateAbility(Handle)`** ← 激活点 |
| `AbilityInputTagReleased`（:112-124） | 松开瞬间，1 次 | 标 `InputReleased` + `InvokeReplicatedEvent(InputReleased)` |

为什么激活写在 Held 而不是 Pressed：Pressed 一辈子只有一次机会，而激活可能因为冷却没好 / 蓝不够 / 被 `BlockedTags` 挡住而失败。写在 Held = 每帧重试 → "按住不放，冷却一结束就自动放出来"。`if (!AbilitySpec.IsActive())` 防止激活后重复触发。

**④ 执行** —— 能力内部（主要搭在蓝图里）

```
ActivateAbility
  ├─ CommitAbility()              ← 扣蓝 + 上冷却，提交后不可退
  ├─ PlayMontageAndWait(Montage)  ← 等蒙太奇
  └─ WaitGameplayEvent(EventTag)  ← 等事件（投射物命中之类）
```

注意：`GetManaCost` / `GetCooldown`（`AuraGameplayAbility.cpp:23-48`）只是**查询**（给技能球 UI 显示数值），它们不扣蓝、不上冷却。真正生效的是 `CommitAbility`。

**⑤ 结束** —— 自己调，四个出口全落在 `EndAbility`

- 蒙太奇播完 → `EndAbility`
- `WaitGameplayEvent` 处理完 → `EndAbility`
- 松手（`WaitInputRelease` 回调）→ `EndAbility`
- 中途放弃 → `CancelAbility`（例：`My_AuraBeamSpell.cpp:21` 鼠标没打中地形）



### 66.3 被动能力的五步

**① 授予** —— 两条路

- 技能树路线：`UpdateAbilityStatuses`（:292-308）等级达标 → `GiveAbility` + 标 `Abilities_Status_Eligible`（**不激活**）
- 开局直授：`AddCharacterPassiveAbilities`（:68-76）

```cpp
AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
GiveAbilityAndActivateOnce(AbilitySpec);      // ★ 给完立即激活（主动用的是 GiveAbility）
```

调用点 `AuraCharacterBase.cpp:258-259`（主动 / 被动一起调）

**② 解锁** —— `ServerSpendSpellPoint`（:310-334）

`Eligible → Unlocked`（第一次花点）；之后再花点 `Level += 1`

**③ 装备** —— `ServerEquipAbility`（:336-387），两个分支都要处理

```cpp
if (!SlotIsEmpty(Slot))                        // 目标槽有旧主
{
    if (IsPassiveAbility(*SpecWithSlot))       // :362
    {
        MulticastActivatePassiveEffect(..., false);   // :364 关特效
        DeactivatePassiveAbility.Broadcast(...);      // :365 ★ 通知它结束
    }
    ClearSlot(SpecWithSlot);                          // :368 腾槽（在 Broadcast 之后！）
}
if (!AbilityHasAnySlot(*AbilitySpec))          // 新技能还没槽
{
    if (IsPassiveAbility(*AbilitySpec))        // :374
    {
        TryActivateAbility(AbilitySpec->Handle);      // :376 ★ ASC 代劳激活
        MulticastActivatePassiveEffect(AbilityTag, true);  // :377 开特效
    }
    ... AddTag(Abilities_Status_Equipped);
}
```

**顺序是"先关旧的、再开新的"**，且 `ClearSlot` 排在 `Broadcast` 后面 —— 广播那一刻能力还得活着才能响应。

**④ 常驻** —— `UAuraPassiveAbility::ActivateAbility`

```cpp
Super::ActivateAbility(...);
AuraASC->DeactivatePassiveAbility.AddUObject(this, &UAuraPassiveAbility::ReceiveDeactivate);
```

绑完就一直活着不结束。真正干活的是子类蓝图（`ApplyGameplayEffect` 施加持续 GE）。

**⑤ 卸载** —— `ReceiveDeactivate`（`AuraPassiveAbility.cpp:21-27`）

```cpp
if (AbilityTags.HasTagExact(AbilityTag))       // 广播的是我吗
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
```

### 66.4 表现链是独立的一条（不在能力链上）

`MulticastActivatePassiveEffect_Implementation`（:246-249，NetMulticast）
→ `ActivatePassiveEffect.Broadcast(tag, bActivate)`
→ `UPassiveNiagaraComponent::OnPassiveActivate`（`PassiveNiagaraComponent.cpp:50-63`）
→ `Activate()` / `Deactivate()`

为什么独立：

1. 特效要在**所有客户端**同时开 / 关，NetMulticast 天然就是广播
2. `UPassiveNiagaraComponent` 只需听懂 `(tag, bool)` 这一对参数，不需要认识能力系统的任何细节
3. 读档恢复时要单独补调一次（`AddCharacterAbilitiesFromSaveData` :21-50）

### 66.5 为什么主动能力不需要委托

主动能力从激活到结束**全在自己内部闭环**：

- 激活：`TryActivateAbility` 由玩家输入触发
- 结束：`EndAbility` 由自己的任务回调触发

没有任何一步需要"外面的人告诉我该结束了"。被动能力缺的恰好就是这一环 —— 它没有输入、没有蒙太奇、没有事件，所以必须有外部通道。

### 66.6 状态机四态（两者共用）

`Locked`（未达等级）→ `Eligible`（可达，能加点）→ `Unlocked`（已解锁）→ `Equipped`（已装备）

被动技能只有走到 `Equipped` 才会被激活；这套状态同时驱动技能树 UI 的显示。



### 66.7 实现被动能力的工作清单（按依赖顺序）

**第 0 步 · 先修一个手误**
`My_AuraGamePlayTags_Singleton.cpp:213-224` 把 `My_Abilities_Passive_HaloOfProtection` 写了**三遍**，而 `.h:95-97` 声明的 `LifeSiphon` / `ManaSiphon` 一次都没初始化（编译能过，运行时是空 tag）。三遍应改成三个不同 tag。

**A. 数据层（先决条件）**

1. `My_AbilityInfo.h` 确认有 `AbilityType` 字段（对标 `FAuraAbilityInfo::AbilityType`）
2. DataAsset 里给被动技能填 `My_Abilities.Type.Passive`
3. 被动技能蓝图的 `AbilityTags` 填 `My_Abilities.Passive.XXX`

**B. ASC 侧（核心，对标 `AuraAbilitySystemComponent.cpp` 的四处）**

4. `IsPassiveAbility(const FGameplayAbilitySpec&)` —— 走 `My_AbilityInfo` 查 `AbilityType`（教程 :231-238）
5. `ServerEquipAbility` 补"换下旧被动"：`IsPassiveAbility(旧)` → `OnDeactivatePassiveAbility.Broadcast(旧Tag)`（教程 :362-365）
6. `ServerEquipAbility` 补"装上被动就激活"：`IsPassiveAbility(新)` → `TryActivateAbility(Handle)`（教程 :374-376）
7. 特效广播：`MulticastActivatePassiveEffect(tag, bool)`（NetMulticast）+ `OnActivatePassiveEffect` 委托（教程 :246-249）

**C. 授予路径**

8. `AddCharacterPassiveAbilitiesFromASC` 补 `DynamicAbilityTags.AddTag(My_Abilities_Status_Equipped)`（当前漏了，教程 :73 有）—— 漏了会导致 `ActivateIfEquipped` 永远不成立

**D. 表现层**

9. `UPassiveNiagaraComponent` 的 My_ 版（教程版硬编码了 `UAuraAbilitySystemComponent` 和 `Abilities_Status_Equipped`，直接复用接不上 My_ 体系）
10. `MyCharacter_Base` 里加 `HaloOfProtectionNiagaraComponent` 等组件（教程在 `AuraCharacterBase.cpp:41-46`）

**E. 验证**

11. 装备被动 → 光环亮 + 持续 GE 生效
12. 换槽 → 光环灭 + 能力 `EndAbility`（可在 `ReceiveDeactivate` 里临时加断点确认）
13. 读档 → 光环恢复

## 六十七、技能槽位系统：InputTag 驱动的 UI 与装备链（★）

本章把「技能装到哪个键」这条链从头串到尾：AbilityInfo 怎么喂给 UI、换键位时数据怎么改、UI 怎么知道自己该显示谁。

### 67.1 一句话总纲

**技能绑在哪个键，唯一存在的地方是 `AbilitySpec.DynamicAbilityTags` 里有没有那个 `My_InputTag.*` 标签。**

没有"技能 → 键位"的映射表，Spec 上也没有 `KeyIndex` 这类字段。键位就是一个标签：贴上就是装上，撕掉就是卸下。所以输入侧的匹配代码**永远不用改**。



### 67.2 AbilityInfo 到 UI：两个数据源 + 一条拼装规则

**静态源** —— `UMy_AbilityInfo : UDataAsset`（`MY_AbilitySystem/Data/My_AbilityInfo.h`），资产 `Content/MyBlueprints/AbilitySystem/Data/My_DA_AbilityInfo.uasset`，挂在 `AMyGameModeBase::AbilityInfo`（`MyGameModeBase.h:24`），经 `UMy_AuraAbilitySystemLibrary::GetAbilityInfo(WorldContext)`（`My_AuraAbilitySystemLibrary.cpp:174`）取。

`FMy_AuraAbilityInfo` 的字段被 UPROPERTY 修饰符**刻意分成两类**：

| 类型 | 字段 | 谁填 |
|---|---|---|
| 设计时（`EditDefaultsOnly`） | `AbilityTag` / `AbilityType` / `Icon` / `Background` / `LevelUpRequirement` / `AbilityClass` / `CoolDownTag` | 在 DA 资产里手填 |
| 运行时（只有 `BlueprintReadOnly`） | `InputTag` / `StatusTag` | 代码从 AbilitySpec 现读覆盖 |

这个区分是整个设计的钥匙：图标、解锁等级永远不变（配置）；槽位和状态会变（运行时数据）。同一个结构体装两种东西，靠修饰符把责任划清。

**动态源** —— ASC 里的 `FGameplayAbilitySpec`。三个取值函数**都是"按前缀扫标签"**（`My_AuraAbilitySystemComponent.cpp`），不是读字段：

```cpp
GetAbilityTagFromAbilitySpec   // :243  扫 AbilityTags，找 My_Abilities.* 前缀
GetInputTagFromAbilitySpec     // :258  扫 DynamicAbilityTags，找 My_InputTag.* 前缀
GetStatusTagFromAbilitySpec    // :273  扫 DynamicAbilityTags，找 My_Abilities.Status.* 前缀
```

**拼装规则（全链唯一核心）**：

```cpp
FMy_AuraAbilityInfo info = AbilityDA->FindAbilityInfoFromTag(AbilityTag);  // ① 取静态
info.InputTag  = GetAuraASC()->GetInputTagFromAbilitySpec(Spec);           // ② 覆盖动态
info.StatusTag = GetAuraASC()->GetStatusTagFromAbilitySpec(Spec);          // ③
OnAbilityInfo.Broadcast(info);                                             // ④ 发出去
```

⚠️ **UI 侧也有一份 DA 引用** —— `UMy_AuraWidgetController::AbilityDA`（`My_AuraWidgetController.h:99`，`EditDefaultsOnly`），在 `My_BP_SpellMenuController` / `My_BP_OverlayWidgetController` 的 Class Defaults 里指定。它和 GameMode 那份是**两个独立引用**，必须指向同一个资产。

### 67.3 三条广播路径

**A · 初始全量** —— `BroadcastInitiaValues()` → `BroadcastAbilityInfo()`（`My_AuraWidgetController.cpp:22-45`）

首行守卫 `if (!GetAuraASC()->bStartupAbilityGiven) return;` —— 技能没发完不播，否则 UI 会收到一堆不完整的技能。然后 `ForEachAbility(OnEachAbility)` 遍历全部 Spec，跳过 `AbilityTag` 非法的（被动技能没配 `My_Abilities.*`，查不到会刷 Error）。

**B · 状态增量** —— `ClientUpdateAbilityStatus`（Server RPC，`My_AuraAbilitySystemComponent.cpp:368`）→ `OnAbilityStatusChanged.Broadcast` → SpellMenu 的 lambda（`My_SpellMenuWidgetController.cpp:26-54`）。同时干两件事：对**选中的**技能重算按钮可用性；对**任何**技能都重播一次 `OnAbilityInfo`。

**C · 装备精确** —— `ClientEquipAbility` RPC → `OnAbilityEquipped` 回调（`My_SpellMenuWidgetController.cpp:263-288`），广播**两条**：旧槽（`AbilityTag = None` + `InputTag = PreSlot`）+ 新槽（真实技能 + `Slot`）。



### 67.4 换键位（键1 → 键2）的完整流程

**输入侧（读）**

1. `UMy_AuraInputConfig`（`My_AuraInputConfig.h`）：`InputActionToTags` 数组，每条 = `InputAction`（`IA_1`/`IA_2`）+ `InputTag`（`My_InputTag.1`/`.2`）。**静态映射，配一次永不变。**
2. `UMy_AuraEnhancedInputComponent::BindAbilityAction`（`My_AuraEnhancedInputComponent.h:26-49`）：把每个 InputAction 的 `Started`/`Triggered`/`Completed` 分别绑到 Pressed/Held/Released，**并把 `Temp.InputTag` 作为参数预绑定进去** → 回调一进 ASC 就自带 Tag。
3. `My_Aura_Controller.cpp:157/172/206` 转发 → ASC 三个输入函数。
4. ASC 匹配（`:142/178/207`）：

```cpp
for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
{
    if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))   // ★ 就这一句
    {
        if (!AbilitySpec.IsActive()) TryActivateAbility(AbilitySpec.Handle);
    }
}
```

**这里不查 DA、不查 InputConfig、不查任何映射表** —— 只拿按键带来的 Tag 和每个 Spec 的标签做精确比对。

**装备侧（写）** —— `ServerEquipAbility_Implementation`（`:417-460`）七步：

| 步 | 代码 | 作用 |
|---|---|---|
| ① | `PreSlot = GetInputTagFromAbilitySpec(Spec)` | 读出旧槽，留着做回执 |
| ② | 校验 `StatusTag` 是 Unlocked/Equipped | Locked/Eligible 不给装 |
| ③ | `ClearAbilitiesOfSlot(Slot)` | 清掉目标槽原占用者 |
| ④ | `ClearSlot(Spec)` | 删掉自己的旧 InputTag |
| ⑤ | **`Spec->DynamicAbilityTags.AddTag(Slot)`** | ★ **换键本体** |
| ⑥ | Unlocked → Equipped | 纯换键时状态不变 |
| ⑦ | `MarkAbilitySpecDirty(*Spec)` | 标脏，进增量复制 |

**换完不需要任何"重新注册"或"重绑输入"** —— 因为匹配本来就是 Tag 对 Tag。按 1 时 `My_InputTag.1` 已经不在任何 Spec 上，循环一轮谁都不匹配，什么都不发生。



### 67.5 PreSlot：服务器逻辑一次都没用过它

`PreSlot` 从第①步抓下来、第⑧步传出去，**中间五步全是闲置的**。它唯一的作用是让客户端知道"哪个槽空了"。

UI 本质上是张「槽位 Tag → 技能球」的表。服务器把技能从键1挪到键2后，若只告诉 UI "新技能在键2"，键1上那个旧球会赖着不走。所以旧槽那条广播长这样（`My_OverlayWidgetController.cpp:122-134`）：

```cpp
FMy_AuraAbilityInfo LastSlotInfo;
LastSlotInfo.StatusTag  = My_Abilities_Status_Unlocked;   // 技能还是解锁的，只是不在这个槽
LastSlotInfo.InputTag   = PreSlot;                        // ★ 旧槽位
LastSlotInfo.AbilityTag = My_Abilities_None;              // ★ None = "这里没技能了"
OnAbilityInfo.Broadcast(LastSlotInfo);
```

**为什么不能用属性复制代替**：

| 方案 | 为什么不行 |
|---|---|
| 属性复制（`MarkAbilitySpecDirty`） | 只表达"**现在是什么**"，表达不了"**从什么变成什么**" |
| 全量重播 `BroadcastAbilityInfo()` | 同样拿不到旧槽 —— 第④步 `ClearSlot` 已经把它从 Spec 删了 |
| 客户端自己记住"上次它在哪" | 多存一份状态，断线重连 / 多端同步全会错 |

**抓拍时机是硬性的**：第①步必须排在 `ClearSlot` 之前，晚一步读到的就是空 tag。

**边界情况**：纯换键时 `PreSlot` = 旧 InputTag；首次装备（Unlocked 无槽）时 `PreSlot` = 空 tag → 广播出去的"空 info"里 `AbilityTag = None` + `InputTag` 非法 → UI 找不到槽位 → 自然忽略（前提是 UI 里没写 `check` 或直接索引）。

**C++ 细节**：`:425` 是 `const FGameplayTag& PreSlot = GetInputTagFromAbilitySpec(*AbilitySpec);`。该函数**按值返回**，用 const 引用接住会触发**生命周期延长**，作用域结束才析构 —— 安全，不是悬垂引用。



### 67.6 UI 侧：一份 info，两个匹配键，两类球

| 球的位置 | 球的变量 | 拿什么匹配 | 匹配上做什么 |
|---|---|---|---|
| **技能树里的球** | `AbilityTag` | `info.AbilityTag` | 更新图标 / 背景 / 状态环 |
| **装备行里的槽位球** | `InputTag` | `info.InputTag` | 决定这个槽显示哪个技能 |

于是三条广播的分工就清楚了：

| 广播 | `AbilityTag` | `InputTag` | 命中 |
|---|---|---|---|
| 状态变化 | 有 | **空** | 只有技能树球 |
| 装备 · 新槽 | 有 | `Slot` | **两类都命中** |
| 装备 · 旧槽 | `None` | `PreSlot` | 只有旧槽那个槽位球 → 读到 `None` → 清空自己 |

**这就是 PreSlot 的闭环**：旧槽广播的 `InputTag = PreSlot` 正好等于旧槽球的 `InputTag`，那个球被精确点名。

球里的正确写法（BP 等价逻辑）：

```
if (info.InputTag.IsValid() && info.InputTag == MyInputTag)   // ★ IsValid 不能省
{
    // 用 info.AbilityTag 决定显示什么：None = 清空，否则显示该技能
}
```

`IsValid` 不能省：状态广播的 `InputTag` 是空的，若某个球的 `InputTag` 变量在设计器里忘了填（也是空的），会意外相等。

比对要用**精确相等**（BP 的 `Equal (GameplayAbilityTag)` 节点），**不要用层级匹配** —— `My_InputTag` 是 `My_InputTag.1` 的父级，层级匹配会让一个 `My_InputTag` 命中所有槽位。



### 67.7 被动槽位的 InputTag 从哪来

tag 在项目里出现**两次**，是同一条字符串的两个副本，靠"点击槽位"建立联系：

| 副本 | 位置 | 谁写 |
|---|---|---|
| A | WBP 球控件的 `InputTag` 变量默认值 | **手填**（Class Defaults，如 `My_WBP_PassiveSpellTree` 里的球，值为 `My_InputTag.Passive.1`） |
| B | `AbilitySpec.DynamicAbilityTags` 里的同名 tag | `ServerEquipAbility` 第⑤步 `AddTag(Slot)` |

**桥梁**：

```
点击槽位球
  → EquipSpellRowGlobePressed(SlotTag = A 的值, AbilityType)
  → ServerEquipAbility(AbilityTag, SlotTag)
  → AddTag(SlotTag) 写进 B
```

**`AbilityInfo.InputTag` 从来不被"设置"** —— 它只有 `BlueprintReadOnly`（没有 `EditDefaultsOnly`），设计上就不打算在 DA 里填。每次广播前由 `GetInputTagFromAbilitySpec(Spec)` 从 B 处现读覆盖。**DA 里那条记录的 `InputTag` 永远是空的。**

Tag 已注册 ✓：`My_InputTag.Passive.1` / `.2` 在 `My_AuraGamePlayTags_Singleton.cpp:78-79`，`.h:53-54` 有对应字段。

⚠️ 两个副本**没有任何自动同步**。如果 WBP 里写 `My_InputTag.Passive.1` 但点槽时传出去的是别的值，两边永远对不上、球不亮。

另外：`My_InputTag.Passive.*` **不会**被用来按键激活 —— `UMy_AuraInputConfig` 里只配了 LMB/RMB/1~5，没有被动那两个。它是纯标识 tag。



### 67.8 ★ 顺链查出的两个缺陷（尚未修）

**缺陷一：被动技能装不进槽**

`AddCharacterPassiveAbilitiesFromASC`（`My_AuraAbilitySystemComponent.cpp:62-69`）漏了状态 tag：

```cpp
FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability, 1);
GiveAbilityAndActivateOnce(AbilitySpec);      // ← 缺 AddTag(My_Abilities_Status_Equipped)
```

教程版 `AuraAbilitySystemComponent.cpp:73` 有这一行。连锁后果：

1. 被动技能 Spec 上没有任何 Status tag → `GetStatusTagFromAbilitySpec` 返回空 tag
|  |  |  |
| --- | --- | --- |
2. `ServerEquipAbility` 第②步 `bStatusValid = (StatusTag == Equipped || Unlocked)` → **false**
3. → 第③④⑤⑥⑦ 全跳过 → **`AddTag(Slot)` 没执行，InputTag 没写进 Spec**
4. 但第⑧步 `ClientEquipAbility(...)` **写在 `if` 外面，无条件执行** → UI 收到"已装备"广播 → **球亮起来（假象）**
5. 重开 SpellMenu 走全量广播 → `GetInputTagFromAbilitySpec` 找不到 `My_InputTag.*` → `info.InputTag` 空 → 球不匹配 → **球消失**

**症状：被动技能"装上能看见，重开就没了"。**

（若被动技能也配进了 DA 且等级达标，`UpdateAbilityStatuses` 会给它 `Eligible` —— 同样不在第②步的允许集合里，结果一样。）

**缺陷二：被顶掉的旧技能没有广播**

`ClearSlot`（`:475-480`）**只删 InputTag，不改 StatusTag**：

```cpp
void UMy_AuraAbilitySystemComponent::ClearSlot(FGameplayAbilitySpec* AbilitySpec)
{
    const FGameplayTag& SlotTag = GetInputTagFromAbilitySpec(*AbilitySpec);
    AbilitySpec->DynamicAbilityTags.RemoveTag(SlotTag);   // ← 只删槽位标签
    MarkAbilitySpecDirty(*AbilitySpec);
}
```

若键2原本装着技能 B，`ClearAbilitiesOfSlot` 会删掉 B 的 InputTag，但 B 的状态仍是 `Equipped` → 变成"状态说已装备、实际没槽位"的矛盾体。而且回执 RPC 只带**新技能**的 `PreSlot`，**没有任何东西通知 UI"键2上的 B 被腾走了"** → B 的球留在键2位置，直到某次全量刷新（比如重开 SpellMenu）。

教程是用 `IsPassiveAbility(旧) → DeactivatePassiveAbility.Broadcast + MulticastActivatePassiveEffect(false)` 处理旧占用者的，My_ 侧还没补（见第六十六章的被动能力清单）。

### 67.9 修法（待实施）

```cpp
// ① AddCharacterPassiveAbilitiesFromASC：补状态 tag
AbilitySpec.DynamicAbilityTags.AddTag(
    FMy_AuraGameplayTags::GetInstance().My_Abilities_Status_Equipped);
GiveAbilityAndActivateOnce(AbilitySpec);

// ② ServerEquipAbility：把回执挪进 if (bStatusValid) 里，避免"假成功"
if (bStatusValid)
{
    ...
    ClientEquipAbility(AbilityTag, GameplayTags.My_Abilities_Status_Equipped, Slot, PreSlot);
}

// ③ ClearAbilitiesOfSlot：把被清掉的技能也报给客户端（供 UI 清球）
//    教程口径：IsPassiveAbility(旧) → Broadcast 结束 + MulticastActivatePassiveEffect(false)
```

### 67.10 设计思路小结

1. **加了一层间接。** 键位是标签不是指针 —— 换键 = 撕标签贴新标签，输入侧匹配代码一行不改。若设计成 Spec 里存 `int32 KeyIndex`，换键就得改结构 + 改匹配 + 处理复制。
2. **静态 / 动态分离在一个结构体里。** 用 UPROPERTY 修饰符表达"谁负责填"，比拆成两个结构体省事，也比注释更硬。
3. **ASC 是唯一真相源。** UI 不缓存、不推断状态，从 Spec 现读 → 广播。所以不会有"UI 显示与实际不一致"的经典 bug。
4. **一条委托、多处消费。** `OnAbilityInfo` 是通用的"技能信息变了"信号，Overlay 和 SpellMenu 都听同一个，各取所需。ASC 完全不认识 UI。
5. **"变化过程"必须由 RPC 携带。** 属性复制只表达终态；`PreSlot` 这类过程信息只能靠参数传。

---

## 六十八、`ServerEquipAbility` 重写 + FastArray 标脏机制（★）

> 本章两件事：① 按"能看懂"的标准重写 `ServerEquipAbility`，把 67.8 / 67.9 列的问题一次修掉；
> ② 补上一直含糊的两块底层机制 —— `FScopedAbilityListLock` 到底锁什么、`MarkAbilitySpecDirty` 到底为什么必须调。



### 68.1 教程版为什么"看起来乱"

教程 `AuraAbilitySystemComponent.cpp:338-387` 的结构：

```cpp
if (bStatusValid)
{
    if (!SlotIsEmpty(Slot)) { ... ClearSlot(SpecWithSlot); }

    if (!AbilityHasAnySlot(*AbilitySpec))      // ← 只有"从没装过槽"才进来
    {
        if (IsPassiveAbility(*AbilitySpec)) { TryActivateAbility(...); MulticastActivatePassiveEffect(..., true); }
        AbilitySpec->DynamicAbilityTags.RemoveTag(GetStatusFromSpec(*AbilitySpec));
        AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.Abilities_Status_Equipped);
    }
    AssignSlotToAbility(*AbilitySpec, Slot);
}
ClientEquipAbility(...);                        // ← 在 if 外面，无条件发
```

四个问题：

| # | 问题 | 后果 |
|---|---|---|
| ① | "改状态 + 激活被动"锁在 `if (!AbilityHasAnySlot(...))` 里 | 已装槽的技能换到另一个槽时整块跳过 → 被动不会重新挂载特效 |
| ② | `ClientEquipAbility` 写在 `if (bStatusValid)` 外面 | 状态不合法（Locked / Eligible）也发"装备成功" → 骗 UI |
| ③ | `ClearSlot`（`:418-422`）没有 `MarkAbilitySpecDirty` | 清槽不复制到客户端 → UI 认为旧技能还占着那个槽 |
| ④ | `SlotIsEmpty(Slot)` 与 `GetSpecWithSlot(Slot)` 各遍历一次 | 两次遍历之间锁已释放，指针悬垂 |

**主动技能在教程里是"隐式正确"**：它走不进 `if (IsPassiveAbility)` 的内层，只靠 `AssignSlotToAbility` 生效。逻辑没错，但没有一行注释说明，所以读起来像"主动技能没处理"。



### 68.2 重写后的七步（`My_AuraAbilitySystemComponent.cpp:481-536`）

```cpp
void UMy_AuraAbilitySystemComponent::ServerEquipAbility_Implementation(const FGameplayTag& AbilityTag, const FGameplayTag& Slot)
{
    const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();

    // ① 找到技能，校验状态：只有 Unlocked（已解锁）/ Equipped（已装备）能装
    FGameplayAbilitySpec* AbilitySpec = GetSpecFromAbilityTag(AbilityTag);
    if (AbilitySpec == nullptr) return;

    const FGameplayTag StatusTag = GetStatusTagFromAbilitySpec(*AbilitySpec);
    const bool bCanEquip = StatusTag.MatchesTagExact(GameplayTags.My_Abilities_Status_Unlocked)
        || StatusTag.MatchesTagExact(GameplayTags.My_Abilities_Status_Equipped);
    if (!bCanEquip) return;

    // 先把后面要用的信息取出来：激活能力可能改动能力列表，之后指针不保证有效
    const FGameplayAbilitySpecHandle Handle = AbilitySpec->Handle;
    const bool bPassive = IsPassiveAbility(*AbilitySpec);
    const FGameplayTag PreSlot = GetInputTagFromAbilitySpec(*AbilitySpec);

    // ② 点的就是它现在待的槽 → 数据不用改，回执让 UI 收尾
    if (PreSlot.MatchesTagExact(Slot))
    {
        ClientEquipAbility(AbilityTag, StatusTag, Slot, PreSlot);
        return;
    }

    // ③ 腾空目标槽：原来占着的不论主动被动，一律卸下
    //    旧被动还要额外通知它 EndAbility，否则光环特效 / 持续 GE 会一直挂着
    if (FGameplayAbilitySpec* Occupant = GetSpecWithSlot(Slot))
    {
        if (IsPassiveAbility(*Occupant))
        {
            OnDeactivatePassiveAbility.Broadcast(GetAbilityTagFromAbilitySpec(*Occupant));
        }
        ClearSlot(Occupant);
    }

    // ④ 写新槽位（内部先清旧槽再 AddTag，并标脏复制）
    AssignSlotToAbility(*AbilitySpec, Slot);

    // ⑤ 状态推进：Unlocked → Equipped（纯换键时状态不变）
    if (StatusTag.MatchesTagExact(GameplayTags.My_Abilities_Status_Unlocked))
    {
        AbilitySpec->DynamicAbilityTags.RemoveTag(GameplayTags.My_Abilities_Status_Unlocked);
        AbilitySpec->DynamicAbilityTags.AddTag(GameplayTags.My_Abilities_Status_Equipped);
        MarkAbilitySpecDirty(*AbilitySpec);
    }

    // ⑥ 被动技能装上就激活；主动技能等玩家按键，这里不碰
    if (bPassive && !AbilitySpec->IsActive())
    {
        TryActivateAbility(Handle);
    }

    // ⑦ 回执：带 PreSlot，UI 才能精确地"清旧槽 + 填新槽"
    ClientEquipAbility(AbilityTag, GameplayTags.My_Abilities_Status_Equipped, Slot, PreSlot);
}
```

核心变化：**"换槽"和"首次装槽"合并成同一条路径**。不再用 `if (!AbilityHasAnySlot(...))` 把逻辑劈成两半 —— ③④⑤⑥ 每一步都无条件、幂等，装过没装过走一样的流程。主动技能为什么在 ⑥ 被跳过，注释直接写在代码里。

配套的辅助函数也重排过（`:304-365`），按「查询 / 修改」两组分开：

```cpp
// 查询
static bool AbilityHasSlot(const FGameplayAbilitySpec&, const FGameplayTag&);   // HasTagExact
static bool AbilityHasAnySlot(const FGameplayAbilitySpec&);                    // GetInputTagFromAbilitySpec().IsValid()
FGameplayAbilitySpec* GetSpecWithSlot(const FGameplayTag&);
bool SlotIsEmpty(const FGameplayTag&);                                         // 复用 GetSpecWithSlot == nullptr
bool IsPassiveAbility(const FGameplayAbilitySpec&) const;                      // 查 AbilityInfo 的 AbilityType

// 修改（内部标脏）
void ClearSlot(FGameplayAbilitySpec*);
void AssignSlotToAbility(FGameplayAbilitySpec&, const FGameplayTag&);
```

`ClearSlot` 和 `AssignSlotToAbility` **都必须各自标脏**：`ClearSlot` 会被 `ServerEquipAbility` 第③步直接调用（清掉旧占用者），那条路径不经过 `AssignSlotToAbility`。

### 68.3 顺带补的遗漏：被动技能的状态 tag

`AddCharacterPassiveAbilitiesFromASC`（`:62-74`）对照教程 `:73` 发现少了状态 tag：

```cpp
AbilitySpec.DynamicAbilityTags.AddTag(FMy_AuraGameplayTags::GetInstance().My_Abilities_Status_Equipped);
GiveAbilityAndActivateOnce(AbilitySpec);
```

没有它，开局被动在 `ServerEquipAbility` 第①步就被 `bCanEquip` 挡回去，**永远拖不进槽**（正是 67.8 描述的缺陷一）。



### 68.4 `FScopedAbilityListLock` 到底锁什么（★）

**它不是线程锁，是"延迟增删"的 RAII 计数器。**

```cpp
// GameplayAbilitySpec.h:320-330
struct GAMEPLAYABILITIES_API FScopedAbilityListLock
{
    FScopedAbilityListLock(UAbilitySystemComponent& InContainer);
    ~FScopedAbilityListLock();
private:
    UAbilitySystemComponent& AbilitySystemComponent;
};
#define ABILITYLIST_SCOPE_LOCK()    FScopedAbilityListLock ActiveScopeLock(*this);
```

构造/析构只是计数器加减（`GameplayAbilityTypes.cpp:299-308`）：

```cpp
FScopedAbilityListLock::FScopedAbilityListLock(UAbilitySystemComponent& InASC)
    : AbilitySystemComponent(InASC) { AbilitySystemComponent.IncrementAbilityListLock(); }   // AbilityScopeLockCount++
FScopedAbilityListLock::~FScopedAbilityListLock() { AbilitySystemComponent.DecrementAbilityListLock(); }
```

**为什么需要**：`GetActivatableAbilities()` 返回的是**引用**，不是拷贝。

```cpp
// AbilitySystemComponent.h:1091-1094
TArray<FGameplayAbilitySpec>& GetActivatableAbilities() { return ActivatableAbilities.Items; }
```

循环体里 `TryActivateAbility` / `EndAbility` 可能让某个能力结束并被移出数组，`RemoveAtSwap` 会让元素整体搬家 → 手里的 `FGameplayAbilitySpec&` 指向别的技能，或直接越界。

持锁期间，增删被改成排队（`AbilitySystemComponent_Abilities.cpp`）：

```cpp
// :267-271  GiveAbility
if (AbilityScopeLockCount > 0) { AbilityPendingAdds.Add(Spec); return Spec.Handle; }

// :445-452  ClearAbility
if (AbilityScopeLockCount > 0)
{
    if (Items[Idx].PendingRemove == false) { Items[Idx].PendingRemove = true; AbilityPendingRemoves.Add(Handle); }
}

// :711-716  计数归零时才真正执行
if (--AbilityScopeLockCount == 0 && (AbilityPendingAdds.Num() > 0 || AbilityPendingRemoves.Num() > 0))
{ FAbilityListLockActiveChange ActiveChange(*this, AbilityPendingAdds, AbilityPendingRemoves); ... }
```

三个性质：

1. **不互斥，只延期** —— 别人照样能调 `GiveAbility`，请求进队列而已
2. **可嵌套**（计数器而非 bool）—— `GetSpecWithSlot` 内部也有一把，外层再套一层没问题
3. **必须用 RAII 局部变量** —— 不能 `new`，否则析构不触发，排队的能力永远加不上来

反证：`ClearAllAbilities()` 里 `check(AbilityScopeLockCount == 0)`（`:384`），引擎自己都禁止持锁时硬清空数组。

**但不是"每一处遍历都必须加"**：只要循环体不可能引发增删，加了也无害、只是没必要。GAS 的惯例是"遍历就加"，因为 `EndAbility` 可重入 —— 一个回调能绕一大圈回来把能力删掉，静态看代码很难保证。

**`ServerEquipAbility` 没加锁是安全的**：函数内没有"遍历 + 增删"同时发生的循环；第⑥步 `TryActivateAbility` 虽可能移除 Spec，但之后只用 `Handle` / `AbilityTag` / `Slot` 这些值，不再碰 `AbilitySpec` 指针。



### 68.5 `MarkAbilitySpecDirty`：FastArray 根本不比对字段（★★）

**先纠正一个常见误解：不是所有 UPROPERTY 都"改了自动复制"。**

| | 普通 `UPROPERTY(Replicated)` | `FGameplayAbilitySpecContainer : FFastArraySerializer` |
|---|---|---|
| 谁发现变化 | 引擎逐属性比对影子副本 | **你自己报告** |
| 触发方式 | 每次网络更新全量扫描 | 只有 `ReplicationKey` 变过的项 |
| 代价 | O(字段数) 每次比对 | 零比对，但改的人必须记得标 |

`ActivatableAbilities` 属于后者（`AbilitySystemComponent.h:1628`），走 `NetDeltaSerialize` → `FastArrayDeltaSerialize`。**两处直接跳过：**

**第一处：整个数组跳过**（`FastArraySerializer.h:818-840`）

```cpp
if (ArraySerializer.ArrayReplicationKey == BaseReplicationKey)
{
    // If the keys didn't change ... No need to create a new one.
    *Parms.NewState = Parms.OldState->AsShared();
}
```

`ArrayReplicationKey` 只在 `MarkArrayDirty()` 里递增，而 `MarkItemDirty()` 内部就会调它：

```cpp
void MarkItemDirty(FFastArraySerializerItem& Item)   // :441-454
{
    if (Item.ReplicationID == INDEX_NONE) { Item.ReplicationID = ++IDCounter; ... }
    Item.ReplicationKey++;
    MarkArrayDirty();
}
```

**第二处：元素级也只比一个整数**（`:929-945`）

```cpp
const int32* OldValuePtr = OldIDToKeyMap ? OldIDToKeyMap->Find(Item.ReplicationID) : NULL;
if (OldValuePtr)
{
    if (*OldValuePtr == Item.ReplicationKey)
    {
        // Stayed The Same - Skipping
        continue;                              // ← 连 DynamicAbilityTags 都不看一眼
    }
    else
    {
        ChangedElements.Add(...);              // 只有 key 变了才进发送列表
    }
}
```

**为什么这么设计**：`FGameplayAbilitySpec` 里塞满了容器（`FGameplayTagContainer` × 4、`TArray<FGameplayTag> DynamicAbilityTags`、`TMap` 等）。逐字段深比对的成本 = O(玩家数 × 能力数 × 标签数)，高到不可接受。FastArray 用"手动标脏"把这笔开销换掉了。

**契约的证据**：引擎自己在所有改 Spec 的地方都标了 —— `GiveAbility`（`:283`）、`:1051` / `:1127` / `:1709` / `:1819`；`AbilitySystemComponent.h:1099/1102/1105/1108` 四个 `Find...` 函数注释全写着 `If modifying call MarkAbilitySpecDirty`；连 warning 都在提示（`FastArraySerializer.h:833`）：

```
missing a MarkArrayDirty on element add/remove?
```

### 68.6 标脏之后，序列化读的是哪一刻的数据

`ChangedElements` 里**只有索引和 ID，没有字段快照**（`FastArraySerializer.h:1439-1451`）：

```cpp
for (auto It = ChangedElements.CreateIterator(); It; ++It)
{
    void* ThisElement = &Items[It->Idx];              // ← 取【当前】元素
    uint32 ID = It->ID;
    Writer << ID;
    Parms.Data = ThisElement;
    Parms.NetSerializeCB->NetSerializeStruct(Parms);  // ← 序列化此刻的完整内容
}
```

由此得出一个重要推论：**标脏只是"登记这一项要发"，在登记之后、发送之前发生的额外改动，会被顺带一起发出去。**

所以在 `ServerEquipAbility` 里，第④步 `AssignSlotToAbility` 已经标过脏，第⑤步改状态 tag 即使不标，也会被捎上。**当前结构下第⑤步那行标脏是冗余的** —— 但保留它更安全，因为它让这段代码自洽，不依赖"④ 一定在 ⑤ 之前且一定标脏"这个没写出来的前提。

### 68.7 漏标脏会发生什么（★）

| 环境 | 表现 |
|---|---|
| 单机 / Listen Server Host | 完全正常，**发现不了** |
| 远端客户端 UI | 正常（`ClientEquipAbility` 用 payload 刷界面，不读 spec） |
| 远端客户端按键 | **新键无效**（`AbilityInputTagHeld` 读本地旧 tag），旧键反而还能放 |
| 之后任意一次合法标脏 | 整个 Item 被复制 → 之前改动"顺手"带上 → **间歇性自愈** |
| 新加入 / 重连的玩家 | 正常（全量初始复制）→ 误判成"某台机器有问题" |

最坑的组合：**界面显示"已经装到 2 号位"，按 2 没反应，按 1 还能放。** 两个信号互相矛盾，排查时会先怀疑输入绑定、再怀疑 UI，最后才想到标脏。

为什么这个坑必须靠规则防 —— 它同时满足三个"最难查"的条件：

1. 不崩、不报错、不打警告
2. 单机测不出来（日常开发流程天然屏蔽）
3. 会被后续合法操作掩盖（"有时候好有时候坏"）



### 68.8 一条可机械执行的规则

不用记场景，看字段声明里有没有 `NotReplicated`：

- **有** → 这个字段根本不参与复制，改了也不用标脏
- **没有** → 改了就必须标脏

`FGameplayAbilitySpec`（`GameplayAbilitySpec.h:162-233`）字段分类：

| 字段 | 声明 | 要标脏 |
|---|---|---|
| `Handle` / `Ability` / `SourceObject` | `UPROPERTY()` | 要（但一般不改） |
| **`Level`** | `UPROPERTY()` | **要** |
| **`InputID`** | `UPROPERTY()` | **要** |
| **`DynamicAbilityTags`** | `UPROPERTY()` | **要** |
| `ReplicatedInstances` | `UPROPERTY()` | 要（引擎自己管） |
| `ActiveCount` | `UPROPERTY(NotReplicated)` | 不用 |
| `InputPressed` / `RemoveAfterActivation` / `PendingRemove` / `bActivateOnce` | `UPROPERTY(NotReplicated)` | 不用 |
| `ActivationInfo` | `UPROPERTY(NotReplicated)` | 不用 |
| `NonReplicatedInstances` | `UPROPERTY(NotReplicated)` | 不用 |

日常真正会碰的只有三个：**`DynamicAbilityTags`、`Level`、`InputID`**。

顺带解释一个疑问：为什么"技能激活了"不用标脏？因为 `ActiveCount` 标了 `NotReplicated`，注释写着 `Can't replicate until prediction accurately handles this` —— 激活状态走的是另一条通道（`ClientActivateAbilitySucceed` 这类预测确认 RPC），压根不经过这个容器。

**落地建议：把标脏放进"唯一写入口"**，不要指望每个调用方都记得。本项目目前 4 个标脏点：

| 位置 | 改什么 |
|---|---|
| `:364` `AssignSlotToAbility` | 换槽（`AddTag(Slot)`） |
| `:557` `ClearSlot` | 清槽（`RemoveTag`） |
| `:463` `ServerSpendSpellPoints` | 升级 / Unlocked 状态推进 |
| `:525` `ServerEquipAbility` 第⑤步 | Unlocked → Equipped（当前冗余，留作防御） |

**新增功能时照这个模式做**：写一个 `SetXxx()` 函数，里面改字段 + 标脏，外面只调函数、不直接碰 `DynamicAbilityTags`。规则就从"每次都要记得"变成"只要不绕过封装就不会错"。

**排查手段**（记一个就够）：

```
Log LogNetFastTArray Log
```

服务器改了 tag 之后，如果日志一直打印 `Stayed The Same - Skipping`，就是漏标了。

### 68.9 附带结论

- `bIsNetDirty` 在 5.2 里只见到写入（`MarkAbilitySpecDirty:786` 等多处），没找到读取点，疑似遗留字段，不要拿它当判断依据
- 标脏 ≠ 立刻发送：它只是打上待发标记，真正发出要等下一次网络更新（受 `NetUpdateFrequency` 影响）。所以标脏后立刻在客户端读，可能还是旧值 —— 这也正是装备槽位要用 `ClientEquipAbility` 刷新 UI 的原因：**标脏管数据，RPC 管界面**

---

## 六十九、被动技能特效：为什么不用 tag 事件，而用 Multicast RPC（★）

### 69.1 问题

`UDebuffNiagaraComponent` 用 `RegisterGameplayTagEvent` 监听 tag 计数变化，两行代码就搞定：

```cpp
ASC->RegisterGameplayTagEvent(DebuffTag, EGameplayTagEventType::NewOrRemoved)
   .AddUObject(this, &UDebuffNiagaraComponent::DebuffTagChanged);
```

`UPassiveNiagaraComponent` 却要自己声明一个委托 `ActivatePassiveEffect`、再套一层 `MulticastActivatePassiveEffect` RPC。为什么不统一？

答案不是"教程偷懒"，而是：**被动相关的 tag 根本不在那个能被监听的容器里。** 监听一个不存在的 tag，写一百遍也不会触发。

### 69.2 根因：`RegisterGameplayTagEvent` 监听的是标签计数容器

```cpp
// AbilitySystemComponent.cpp:627-630
FOnGameplayEffectTagCountChanged& UAbilitySystemComponent::RegisterGameplayTagEvent(FGameplayTag Tag, EGameplayTagEventType::Type EventType)
{
	return GameplayTagCountContainer.RegisterGameplayTagEvent(Tag, EventType);   // ← 标签计数容器
}
```

它监听的是 `GameplayTagCountContainer` —— "当前这个 ASC 身上挂着哪些标签、各挂了几层"。**只有写进这个容器的东西，事件才会触发。**

能写进去的来源只有四类：

1. GE 的 `GrantedTags` / `TargetTags`（debuff 走这条）
2. `AddLooseGameplayTag` / `AddReplicatedLooseGameplayTag`
3. 能力的 `ActivationOwnedTags`（激活时自动加，结束时自动删）
4. 部分 GameplayCue 路径

而被动技能的三类标签，**一个都不在里面**。

### 69.3 三种 tag 存储位置对照

| tag | 存在哪 | 进 TagCount 容器 |
|---|---|---|
| `Debuff.Burn` | GE 的 `GrantedTags` | ✓ |
| 被动的 `AbilityTags`（`Abilities.Passive.HaloOfProtection`） | GA CDO 上的静态标签 | ✗ |
| 槽位 + 状态（`InputTag.Passive.1` / `Status.Equipped`） | `FGameplayAbilitySpec::DynamicAbilityTags` | ✗ |

`GetSpecFromAbilityTag` 遍历的就是第二行那个 `AbilitySpec.Ability->AbilityTags`。它只是**能力类上的一个字段**，供代码查表用，从来没有登记到 ASC 的标签系统里。

> ★ 常见误判：**"这个能力带 tag X" ≠ "这个 ASC 有 tag X"。**
> 让能力标签真正进入容器，唯一的途径是 `ActivationOwnedTags`。

项目里的直接证据：`ServerEquipAbility` 装备一个被动时，只做 `DynamicAbilityTags.AddTag(Slot)` + 标脏，**没有任何一行 `AddLooseGameplayTag`**。全项目 grep 下来，`AddLooseGameplayTags` 只在 `My_Character/Aura_Character.cpp:221/226` 出现过，处理的是 `BlockedTags`。

**一个更干脆的反证**：如果 tag 真在容器里，`MulticastActivatePassiveEffect` 这整个 RPC 就是废代码。它存在本身，就证明作者知道监听不到。



### 69.4 硬把它变成 tag 行不行？

技术上可以。给每个被动 GA 配 `ActivationOwnedTags`，引擎就会自动帮你写进容器：

```cpp
// GameplayAbility.cpp:793-798（ActivateAbility 里）
Comp->AddLooseGameplayTags(ActivationOwnedTags);
if (UAbilitySystemGlobals::Get().ShouldReplicateActivationOwnedTags())
{
	Comp->AddReplicatedLooseGameplayTags(ActivationOwnedTags);   // 默认 true
}
// 结束在 :686-691 移除
```

`ReplicateActivationOwnedTags` 默认 `true`（`AbilitySystemGlobals.cpp:39`），所以复制也没问题。然后 `RegisterGameplayTagEvent` 就能用了。

**但教程故意没走这条路**，五个具体理由：

| # | 理由 | 说明 |
|---|---|---|
| ① | 两套真相源会漂移 | "装到槽上了"记在 `DynamicAbilityTags`，"能力激活了"记在 TagCount。这是两个不同的事实，中间存在失败可能 |
| ② | 激活可能静默失败 | `TryActivateAbility` 返回 false 的路径很多：CD 中、被 `BlockedTags` 挡、`RemoveAfterActivation` 已移除、已在激活中且 `bRetriggerInstancedAbility=false`。这时槽位**已经写成功了**、UI 显示"已装备"，但 tag 不出现 → 光环不亮 |
| ③ | 粒度不对 | `ActivationOwnedTags` 是**能力级**，不是**槽位级**。被顶掉的被动若没正确 `EndAbility`，tag 还挂着 → 槽位已空、光环还亮 |
| ④ | 语义错配 | `MulticastActivatePassiveEffect` 标的是 `Unreliable`，等于明说"纯表现，丢包无所谓"。而标签复制是 reliable 的，还会把整个 `ReplicatedLooseGameplayTags` 容器标脏重发 |
| ⑤ | 时序有缝 | Multicast 与 `ClientEquipAbility` 同一次装备流程连着发，客户端图标和光环**同时**变。走 tag 复制要等属性复制周期，会出现"图标亮了、光环没亮"的几百毫秒空窗 |

`MulticastActivatePassiveEffect` 是由**装备流程直接驱动**的，和"写槽"这个动作严格同步，不存在上面任何一个缝隙。

### 69.5 为什么必须 `NetMulticast`，不能是 `Client` RPC

这个容易忽略：**光环是给别人看的。** `Client` RPC 只发给 owner 自己，别人看不到你的护盾特效。`NetMulticast` 发给所有相关客户端，每个客户端上的 `PassiveNiagaraComponent` 各自决定开还是关。这是"服务器权威事件 → 客户端各自播表现"的标准模式。

```cpp
// 教程 AuraAbilitySystemComponent.cpp:246-249
void UAuraAbilitySystemComponent::MulticastActivatePassiveEffect_Implementation(const FGameplayTag& AbilityTag, bool bActivate)
{
	ActivatePassiveEffect.Broadcast(AbilityTag, bActivate);   // RPC 落地后转成本地委托
}
```

RPC 只负责"跨网络把事件送到"，本地分发还是靠普通委托。**不要试图用委托跨网络**。

### 69.6 `ActivateIfEquipped`：事件管实时，状态快照管迟到者

```cpp
// 教程 PassiveNiagaraComponent.cpp:38-48
void UPassiveNiagaraComponent::ActivateIfEquipped(UAuraAbilitySystemComponent* AuraASC)
{
	if (AuraASC->bStartupAbilitiesGiven
		&& AuraASC->GetStatusFromAbilityTag(PassiveSpellTag) == Abilities_Status_Equipped)
	{
		Activate();
	}
}
```

两个作用：

1. **迟加入的玩家**错过了之前发出的 Multicast（当时还没连上、或不在 relevancy 里），`BeginPlay` 时主动读一次当前状态补上
2. **开局直授的被动**压根不会收到 Multicast（见 69.7 第二条）

这是标准组合：**事件管实时变化，状态快照管迟到者。** 只有事件，新玩家看不到已经生效的光环；只有状态，中途换装不会实时更新。两者缺一不可。



### 69.7 实战：特效不显示的两种原因

**① Multicast 的布尔参数传反了**

```cpp
// 错误写法（从"关旧被动"那行抄过来忘了改）
MulticastActivatePassiveEffect(AbilityTag, false);
TryActivateAbility(Handle);
```

链路变成：`Broadcast(tag, false)` → `OnPassiveActivate` 里 `bActivate == false` → `Deactivate()` → **刚装上的被动被主动关掉**。

表现极具迷惑性：技能装上了、状态对了、UI 也对、`TryActivateAbility` 也成功了，就是没特效。**数据链路全通，只是最后一步动作反了。**

正确写法：

```cpp
// ⑥ 被动技能装上就激活；主动技能等玩家按键，这里不碰
if (bPassive && !AbilitySpec->IsActive())
{
	MulticastActivatePassiveEffect(AbilityTag, true);   // ★ true = 开启
	TryActivateAbility(Handle);
}
```

两个调用点的语义必须成对记住：**关旧被动传 `false`，开新被动传 `true`。**

**② 缺 `ActivateIfEquipped`，开局直授的被动永远不亮**

```
AddCharacterPassiveAbilitiesFromASC → GiveAbilityAndActivateOnce   // 开局就已经激活了
    ↓
玩家把它拖进被动槽 → ServerEquipAbility
    ↓
第⑥步 if (bPassive && !AbilitySpec->IsActive())   // IsActive() 已经是 true
    ↓ 整个 if 被跳过，一次 Multicast 都不会发
    ↓
永远没有特效
```

所以只改 `true` 还不够：**技能树解锁的被动能亮，开局直授的仍然不亮。** 必须补 `ActivateIfEquipped` 兜底。

这也解释了为什么 `AddCharacterPassiveAbilitiesFromASC` 里那个 `My_Abilities_Status_Equipped` 是必需的 —— 没有它，`ActivateIfEquipped` 查出来的状态是空 tag，兜底同样失效。

### 69.8 时序：`bStartupAbilityGiven` 什么时候为 true

`ActivateIfEquipped` 有一道 `bStartupAbilityGiven` 的门。它成立与否，取决于"授技"和"组件 BeginPlay"谁先：

| 角色来源 | 顺序 | 结果 |
|---|---|---|
| **关卡里摆放的 Pawn**（`AutoPossessPlayer`） | `PreInitializeComponents` → `Possess` → `PossessedBy` → 授技 → 组件 `BeginPlay` | `bStartupAbilityGiven` 已为 true ✓ |
| **GameMode 动态 Spawn 的 Pawn** | `SpawnActor` → 组件 `BeginPlay`（ASC 还是 null）→ `Possess` → 授技 | BeginPlay 时订阅 `OnASCRegistered`，回调时 `bStartupAbilityGiven` 仍为 false ✗ |

依据：`APawn::PreInitializeComponents`（`Pawn.cpp:109-122`）里处理 `AutoPossessPlayer` → `PC->Possess(this)`，而 `PreInitializeComponents` 早于 `BeginPlay`。

本项目用的是摆放角色，不受影响。**但如果以后改成 GameMode 动态 Spawn，需要再订阅一次 `OnAbilityGiven` 补状态**，否则开局被动又不会亮。

### 69.9 BP 侧检查清单（代码通了还不亮时按这个查）

| # | 检查项 | 失败表现 |
|---|---|---|
| 1 | 三个 PassiveNiagara 组件的 `Asset` 有没有指定 Niagara System | 完全不亮（最常见） |
| 2 | `PassiveSpellTag` 是否**精确等于** GA 的 `AbilityTags` | 不亮。`OnPassiveActivate` 用 `MatchesTagExact`，父标签不算 |
| 3 | `My_GA_*` 的 `AbilityTags` 有没有填 | 不亮，且被动被顶掉时 `EndAbility` 也不执行（`ReceiveDeactivate` 靠 `AbilityTags.HasTagExact`） |

代码侧临时打点（查完删掉）：

```cpp
// ServerEquipAbility 第⑥步
UE_LOG(LogTemp, Warning, TEXT("Equip: %s bPassive=%d IsActive=%d"), *AbilityTag.ToString(), bPassive, AbilitySpec->IsActive());

// OnPassiveActivate
UE_LOG(LogTemp, Warning, TEXT("Niagara: Recv=%s Local=%s bActivate=%d"), *AbilityTags.ToString(), *PassiveSpellTag.ToString(), bActivate);
```

第一条打了、第二条没打 → RPC 或委托没接上；两条都打了还是不亮 → Niagara 资产或挂点问题。

### 69.10 一句话总结

**debuff 是"状态"，被动是"配置"。**
状态天然属于标签系统（GE 授予、计数增减、`NewOrRemoved` 事件）；配置属于 spec 元数据（`DynamicAbilityTags`），它不参与标签计数，所以只能用 RPC 把"玩家做了这个操作"这个事件推给客户端，再由各客户端自己播表现。

---

## 七十、Decal 组件、Actor 载体与魔法阵指示器（★）

### 70.1 `UDecalComponent` 是什么

延迟贴花（deferred decal）：把一份材质**投影**到场景里已有的表面上，贴着地形、墙壁、斜坡走。它不生成几何体、不参与碰撞、不受光照。

和静态网格的关键差别：`UStaticMeshComponent` 摆在斜坡上要么悬空要么穿模；贴花不是一个"面"，而是一个**投影体积**，材质是"打"到别人身上的。

| 属性 | 作用 |
|---|---|
| `DecalMaterial` | 要投影的材质，**Domain 必须是 Deferred Decal** |
| `DecalSize` | `FVector`，默认 `(128, 256, 256)`（`DecalComponent.cpp:160`）。**X 是投影深度，Y/Z 是平面半径** |
| `SortOrder` | 多层贴花重叠时的绘制顺序 |
| `FadeScreenSize` | 相机拉远到一定程度自动淡出 |

`DecalSize` 最容易搞错：只有 Y 和 Z 决定地面上的范围，X 决定往下扎多深。

**它继承自 `USceneComponent`，不是 `UPrimitiveComponent`**（`DecalComponent.h:22`）——这一点后面会引出一连串后果。



### 70.2 组件的三层存在性：`Activate` 代替不了 `Spawn`

| 层 | 含义 | 对应操作 |
|---|---|---|
| **存在** | `UObject` 在内存里 | `NewObject` / GC |
| **注册** | 进了 World 的 Scene，参与 tick 和渲染 | `RegisterComponent` |
| **可见** | 真正被画出来 | `SetVisibility` |

`Activate()` / `Deactivate()` **这三层一层都不碰**（`ActorComponent.cpp:1950-1970`）：

```cpp
void UActorComponent::Activate(bool bReset)
{
	if (bReset || ShouldActivate()==true)
	{
		SetComponentTickEnabled(true);     // 只是允许 tick
		SetActiveFlag(true);               // 只是 bIsActive = true
		OnComponentActivated.Broadcast(this, bReset);
	}
}
```

`SetActiveFlag` 更简单（`:2526-2530`）——只写一个 bool + 标属性脏，**没有 `MarkRenderStateDirty`**。

所以 **对 Decal 来说 `Deactivate()` 根本关不掉它**，屏幕上照样画。真正让它消失必须走可见性：

```cpp
USceneComponent::SetVisibility(false)          // SceneComponent.cpp:3159
  → SetVisibleFlag(false)
  → OnVisibilityChanged()                       // :3154 → MarkRenderStateDirty
  → UDecalComponent::CreateRenderState_Concurrent()   // DecalComponent.cpp:357
      if (ShouldComponentAddToScene() && ShouldRender())   // ← 过不去就不建 proxy
```

> ★ 想让 Decal 显示/隐藏，用 `SetVisibility(bool)`，不是 `SetActive(bool)`。



### 70.3 Actor 到底给 Component 提供了什么

四样东西，每一样组件自己都造不出来。

**① 世界坐标的"根"**

`RootComponent` 的官方注释（`Actor.h:818`）：

```cpp
/** The component that defines the transform (location, rotation, scale) of this Actor in the world,
    all other components must be attached to this one somehow */
```

组件的世界变换是**逐级乘上去**的（`SceneComponent.cpp:569-594`）：

```cpp
if (Parent != nullptr)
{
	const FTransform ParentToWorld = Parent->GetSocketTransform(SocketName);
	FTransform NewCompToWorld = NewRelativeTransform * ParentToWorld;   // 相对 × 父
	...
}
else
{
	return NewRelativeTransform;   // 没有父，相对就是世界
}
```

注意 `RelativeTransform` 这个词——**组件的位置天生是"相对"的**。链条顶端是 `RootComponent`，而它的相对变换就是 Actor 的世界位置。

**② World 的访问权**

```cpp
// ActorComponent.cpp:629-647
UWorld* UActorComponent::GetWorld_Uncached() const
{
	AActor* MyOwner = GetOwner();
	if (MyOwner && !MyOwner->HasAnyFlags(RF_ClassDefaultObject))
	{
		ComponentWorld = MyOwner->GetWorld();       // ← 只能问 Owner
	}
	if (ComponentWorld == nullptr)
	{
		ComponentWorld = Cast<UWorld>(GetOuter());  // 兜底：Outer 恰好是 World
	}
	return ComponentWorld;
}
```

**③ 生命周期**

```cpp
// Actor.cpp:4135-4175
void AActor::BeginPlay()
{
	TInlineComponentArray<UActorComponent*> Components;
	GetComponents(Components);
	for (UActorComponent* Component : Components)
	{
		if (Component->IsRegistered() && !Component->HasBegunPlay())
		{
			Component->RegisterAllComponentTickFunctions(true);
			Component->BeginPlay();      // ← Actor 挨个叫醒自己的组件
		}
	}
	...
}
```

组件自己不可能知道"世界什么时候开始"——它连 World 都拿不到。

**④ GC 引用与网络身份**

`OwnedComponents` 是裸指针（`Actor.h:3819`：`TSet<UActorComponent*> OwnedComponents;`），裸指针 GC 不认，靠 Actor 手动登记（`Actor.cpp:381-392`）：

```cpp
void AActor::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
	AActor* This = CastChecked<AActor>(InThis);
	Collector.AddStableReferenceSet(&This->OwnedComponents);    // ← 组件靠这行活着
	...
}
```

网络角色也是问 Owner 要的：`ENetRole GetOwnerRole() const;`（`ActorComponent.h:590`）。组件没有 `NetOwner`、没有 `Connection`，复制走的是 Actor 的 `UActorChannel`。



### 70.4 「组件必须挂 Actor」的准确表述

**技术上不成立，工程上是默认。** `RegisterComponentWithWorld` 里明确有无 Owner 的分支（`ActorComponent.cpp:1351-1364`）：

```cpp
// If no owner we won't trigger BeginPlay either so register now in that case as well.
else if (MyOwner == nullptr)
{
	if (!bHasBeenInitialized && bWantsInitializeComponent) { InitializeComponent(); }
	RegisterAllComponentTickFunctions(true);
}
```

注释还有一句：**"The only time you should specify a scene that is not Owner->GetWorld() is when you don't have an Actor"**。

引擎自己就这么干——`SpawnSystemAtLocation` 没创建 Actor（`NiagaraFunctionLibrary.cpp:132-153`）：

```cpp
PSC = CreateNiagaraSystem(NiagaraSystem, World, World->GetWorldSettings(), ...);
if (!PSC->IsRegistered()) { PSC->RegisterComponentWithWorld(World); }
PSC->SetAbsolute(true, true, true);   // 摆脱相对变换，自己管世界坐标
```

**代价**：必须 `SetAbsolute`、必须手动 Destroy、不参与 Actor 生命周期、不参与复制、编辑器不可见。

**决策规则**（一句话）：**问「它需要独立的位置和生命周期吗？」**

| 需求 | 做法 | 项目实例 |
|---|---|---|
| 角色的能力 / 状态 / 跟随特效 | 挂已有 Actor | `My_PassiveNiagaraComponent` 挂 `MyCharacter_Base`；`UAuraAttributeSet` 挂 PlayerState |
| 独立世界位置 + 独立生灭 | 新建 Actor 类 | `AMy_MagicCircle` |
| 全局系统 | `UGameInstanceSubsystem` / `UWorldSubsystem` | — |
| 纯数据 | `UObject` / `UStruct` / `UDataAsset` | — |

**运行时动态加组件**（不用构造函数，项目里已有现成例子，`AuraPlayerController.cpp:57-67`）：

```cpp
UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
DamageText->RegisterComponent();
DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentRules::KeepRelativeTransform);
DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);   // 借坐标后脱附
```



### 70.5 Decal 不能当 `RootComponent`（★ 实测踩坑）

**现象**：`SetRootComponent(MagicCircleDecal)` 之后，在编辑器里选中这个 Decal，**按 W/E/R 没有 gizmo**；改成 `SetupAttachment(GetRootComponent())` 反而能调。

**原因一：Root 组件没有组件级 gizmo。**

RootComponent 的变换就是 Actor 的变换。编辑器不会给 root 一套"相对变换"手柄——移动 root 等于移动整个 Actor。选中 root 时，Details 面板显示的是 **Actor 的绝对 Transform**，不是子组件那种 Relative Transform。**子组件才有独立的移动/旋转/缩放 gizmo。**

所以 `SetupAttachment(GetRootComponent())`（传 nullptr）能调，是因为它让 Decal 变成了**子组件**（蓝图 SCS 建了 `DefaultSceneRoot`，Decal 被挂到它下面）。

**原因二：Decal 不是 `UPrimitiveComponent`，两个后果。**

- 渲染代理 `FDeferredDecalProxy` 不是 `FPrimitiveSceneProxy`，没有 hit proxy → **视口里永远点不中**，只能从 Components 面板选
- `AActor::GetComponentsBoundingBox`（`Actor.cpp:1718-1732`）只遍历 `UPrimitiveComponent` → Decal 不贡献包围盒，F 键聚焦、框选全部无效

**原因三：Decal 的包围盒半径 = `DecalSize`**（`DecalComponent.cpp:345-348`）：

```cpp
FBoxSphereBounds UDecalComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	return FBoxSphereBounds(FVector(0, 0, 0), DecalSize, DecalSize.Size()).TransformBy(LocalToWorld);
}
```

`DecalSize` 调大，Actor 包围盒跟着暴涨，gizmo 被巨大的线框淹没。

**正确写法**（显式空 SceneRoot）：

```cpp
SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
SetRootComponent(SceneRoot);

MagicCircleDecal = CreateDefaultSubobject<UDecalComponent>("MagicCircleDecal");
MagicCircleDecal->SetupAttachment(SceneRoot);
```

| 好处 | 具体表现 |
|---|---|
| 包围盒不被 `DecalSize` 撑大 | `USceneComponent` 的 bounds 是一个点 |
| Decal 变成普通子组件 | 可单独选中、单独旋转、单独改 `DecalSize` |
| 消除 `SetupAttachment(nullptr)` | 不再刷 "none of them were set as the actor's RootComponent" 的 Warning |
| 符合 root 的惯例 | Root 只当变换锚点，以后加 Niagara / 音效有统一父节点 |

**教程那行的问题**：`SetupAttachment(GetRootComponent())` 在构造函数里 `GetRootComponent()` 还是 `nullptr`，等于空操作，靠 `FixupNativeActorComponents`（`Actor.cpp:3603-3634`）"随便挑一个"补上，并打 Warning：

```
"%s has natively added scene component(s), but none of them were set as the actor's RootComponent - picking one arbitrarily"
```

> 记忆点：**`SetupAttachment` 只能用在构造函数里，运行时附加必须用 `AttachToComponent`。**

### 70.6 gizmo 是什么

编辑器视口里的**拖拽手柄**，只在编辑器出现，打包后没有。

| 键 | 模式 | 长什么样 | 改什么 |
|---|---|---|---|
| **W** | 移动 | 三根箭头 | Location |
| **E** | 旋转 | 三个圆环 | Rotation |
| **R** | 缩放 | 三根带方块的线 | Scale |

颜色约定：**红 = X，绿 = Y，蓝 = Z**。

前提是**必须先选中对象**。没选中 → 视口干干净净，按 W/E/R 什么都不发生。Decal 在视口点不中，所以只能在 Components 面板选。

> 那个绿色大线框**不是 gizmo**，是 Decal 的投影体积可视化，不可点击。

### 70.7 为什么魔法阵由 `PlayerController` 显示

**时序是技能激活之后才显示**，不是先显示再激活：

```
玩家按键 → ASC::AbilityInputTagHeld → TryActivateAbility
  → GA_ArcaneShards 激活（蓝图里）
      → IPlayerInterface::Execute_ShowMagicCircle(AvatarActor, 法阵材质)
      → AAuraCharacter::ShowMagicCircle_Implementation   // AuraCharacter.cpp:199
      → AAuraPlayerController::ShowMagicCircle           // :37
      → SpawnActor<AMagicCircle> + bShowMouseCursor = false
```

C++ 里 grep 不到 `Execute_ShowMagicCircle`，是**蓝图调的**。

三个理由：

1. **鼠标位置只有 PC 知道**——`CursorHit` 由 `CursorTrace()` 在 `PlayerTick` 里每帧算（`:123`），GA 拿不到输入设备
2. **纯本地表现，不该进技能的网络逻辑**——技能可能跑在服务器上，服务器也 Spawn 一个没人看的 Actor，而且服务器没有"鼠标"
3. **职责分工**——GA 管消耗/冷却/伤害/状态，PC 管输入/光标/本地 UI

细节：`ShowMagicCircle_Implementation` 顺手把 `bShowMouseCursor = false`，因为此时用"光标射线"瞄准，系统鼠标指针会干扰视觉。技能不该管鼠标指针。



### 70.8 类、CDO、实例：`TSubclassOf` 与 `TObjectPtr`

| 你看到的 | 实际是什么 |
|---|---|
| 内容浏览器里的 `BP_MagicCircle` | **UClass**（图纸） |
| 双击打开后视口里那个东西 | **CDO**（Class Default Object，默认值模板） |
| 拖进关卡里的那个 | **实例** |
| `SpawnActor` 出来的 | **实例** |

**蓝图编辑器里摆的不是实例**，是 CDO 的可视化。改 Details 面板的值 = 改 CDO。

> ★ 改 CDO 的默认值，**场景里已存在的实例不会跟着变**（创建时已把值复制到自己内存）。例外是组件结构（增删组件、改层级），关卡重载时会重建。

```cpp
UPROPERTY(EditDefaultsOnly)   // 配置项：在蓝图里设，运行时不该改
TSubclassOf<AMy_MagicCircle> MagicCircleClass;   // 存 UClass（图纸）

UPROPERTY()                   // 运行时状态：不需要编辑器编辑，但要被 GC 追踪
TObjectPtr<AMy_MagicCircle> MagicCircle;         // 存实例（实物）
```

- `TSubclassOf<T>` 内部就是 `UClass*`，但多了类型约束：编辑器只列 `T` 及其子类，`SpawnActor` 能直接收
- `TObjectPtr` 必须配 `UPROPERTY` 才会进 GC 引用图，否则 `Destroy` 后可能变野指针
- 小瑕疵：`MagicCircle` 更该写 `UPROPERTY(Transient)`，运行时 Spawn 的实例不该序列化

**只有 Class 会怎样**：每次移动/销毁都要 `GetAllActorsOfClass` 遍历全场找。
**只有 Ptr 会怎样**：没法在编辑器里选蓝图子类，只能硬编码 `AMagicCircle::StaticClass()`。



### 70.9 `IsValid` 与裸指针的区别

| 写法 | 检查什么 | 能用吗 |
|---|---|---|
| `if (MagicCircle)` | **只判指针是否为 null** | ⚠️ 会漏判已销毁对象 |
| `if (IsValid(MagicCircle))` | 指针非空 **且** 没被标记销毁 | ✅ 推荐 |
| `if (IsValidChecked(MagicCircle))` | 同上，但会 assert | 调试用 |

`TObjectPtr` 的 `operator bool` 只判句柄（`ObjectPtr.h:520`）：

```cpp
explicit FORCEINLINE operator bool() const { return ObjectPtr.operator bool(); }
```

`IsValid` 还检查标志位（`Object.h:1762-1765`）：

```cpp
FORCEINLINE bool IsValid(const UObject *Test)
{
	return Test && FInternalUObjectBaseUtilityIsValidFlagsChecker::CheckObjectValidBasedOnItsFlags(Test);
}
// 内部：return !Test->HasAnyFlags(RF_InternalPendingKill | RF_InternalGarbage);
```

> ★ **`Actor->Destroy()` 不会让指针变 null**，只打 `PendingKill` 标记，内存要等下一次 GC。

项目里的真实场景：

```cpp
void AAuraPlayerController::HideMagicCircle()
{
	if (IsValid(MagicCircle)) { MagicCircle->Destroy(); }   // 标记 PendingKill，指针仍非空
}
```

如果 `ShowMagicCircle` 写成 `if (!MagicCircle)` → `Destroy` 后指针还在 → 永远进不去 → **第二次按技能键魔法阵再也不出来**。

补充：`IsValid` 只对 UObject 有效，普通 C++ 指针只能判空；`TObjectPtr` 的 `operator bool` 是 `explicit`，`if (x)` 可以，`bool b = x;` 编译不过。



### 70.10 `SpawnActor` 拆解 + `Location` vs `ImpactPoint`

```cpp
MagicCircle = GetWorld()->SpawnActor<AMy_MagicCircle>(MagicCircleClass);
//   ③            ①              ②
```

- **① `GetWorld()`**：`SpawnActor` 是 `UWorld` 的成员函数，没有 World 就没有场景
- **② `SpawnActor<类型>(类)`**：模板参数决定**返回类型**，函数参数决定**造哪个类**（可以是蓝图子类）。内部流程和拖进关卡完全一样：读 CDO → 复制 → 跑构造函数 → 注册进 World → 调 BeginPlay
- **③ 赋值**：不存起来就再也找不到它了，没法移动/销毁

没传位置 → 新实例先出现在世界原点，但下一次 `PlayerTick` 的 `UpdateMagicCircleLocation` 立刻把它挪到鼠标位置。隐患：Spawn 那一帧 `CursorHit` 无效时会在原点闪一下。

**`Location` vs `ImpactPoint`**（`HitResult.h:38-52`）：

| 字段 | 含义 | 线检测 | 形状扫描 |
|---|---|---|---|
| `Location` | 检测形状**中心**最终停在哪 | 命中点 | **球心**位置 |
| `ImpactPoint` | 检测形状**表面**和物体的接触点 | 命中点 | **球面**接触点 |

官方注释的关键词：`Location` 是 "the center of the sphere"，`ImpactPoint` 是 "the surface of the sphere"。形状扫描时两者**差一个半径**。

项目里用的是线检测（`GetHitResultUnderCursor` → `LineTraceSingleByChannel`），所以两者数值完全相同。教程用 `ImpactPoint` 只是语义更明确。同理 `Normal == ImpactNormal`。

**一个实际影响**：`CursorTrace` 里 `if (!CursorHit.bBlockingHit) return;`（`:124`）——未命中直接 return，`CursorHit` **保留上一帧的值**。而 `UpdateMagicCircleLocation` 无条件读它，所以鼠标指向天空时魔法阵会停在最后一次命中的位置。想更严谨可以加 `&& CursorHit.bBlockingHit`。



### 70.11 PC 里 Spawn/Destroy 的好处 + `AMagicCircle` 的 Tick

| | Spawn / Destroy | 常驻 + `SetVisibility` |
|---|---|---|
| 状态判断 | `IsValid()` 一行 | 需要额外 bool |
| 状态清理 | 彻底（Destroy 即归零） | 手动还原材质/位置/可见性 |
| 关卡依赖 | 无 | 每张图都要摆 |
| 运行开销 | 每次按键一次 Spawn | 只创建一次 |
| 出错风险 | 低 | 忘关就永久残留 |

核心：**"是否存在"本身就是状态**。不需要 `bool bIsAiming`，两个变量描述一件事迟早会不同步。而且 `Destroy` 之后材质、位置、可见性全部归零——常驻方案漏还原一样就是 bug（比如忘了还原材质，下次用别的技能时法阵还是上次的贴图）。

**`AMagicCircle::Tick` 的意义**：独立 Actor 有独立 Tick，法阵自己的每帧逻辑写在自己的 Tick 里，不用 PC 或角色代劳。

| 效果 | 写在哪 |
|---|---|
| 法阵缓慢自转 / 缩放脉动 / 贴合斜坡 | `AMy_MagicCircle::Tick` |
| 跟随鼠标移动 | **PC 的 `UpdateMagicCircleLocation`** |

```cpp
void AMy_MagicCircle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddActorLocalRotation(FRotator(0.f, 45.f * DeltaTime, 0.f));   // 每秒转 45 度
}
```

封装边界清楚了：`AMyMagicCircle` 知道"我怎么动"，`AAuraPlayerController` 只知道"鼠标在哪、什么时候显隐"。`Destroy()` 之后 tick 自动停，不用手动关。

> 注意：组件也能 tick（`PrimaryComponentTick`），"只有 Actor 能 tick"是错的，区别在**逻辑归属**。

**一个边角**：`AAuraPlayerController` 只有 `BeginPlay`，没有 `EndPlay`。玩家在瞄准状态下异常退出时 `MagicCircle` 不会被销毁。正常流程（技能结束调 `Hide`）不会出问题，异常路径漏了兜底。

---

## 七十一、原生 Tag 结构体重排：技能树内 vs 技能树外（★）

### 71.1 起因

两件事：① 补上 `Arcane.shards` 的 tag；② 把 `FMy_AuraGameplayTags` 里的成员用注释分出「进技能树的」和「不进技能树的」，方便日后翻。

### 71.2 判定标准

一句话：**看它会不会作为 `AbilityTag` 写进 `DA_SpellTreeInfo` 的 `SpellTreeAbilities`。**

- 会 → 技能树内（玩家可见、可解锁、可装备、占技能槽）
- 只是 `GiveAbility` 硬塞进去、玩家永远看不到 → 技能树外

`Attack` / `Summon` / `HitReact` 是典型的技能树外：它们靠输入或事件直接触发，不占技能槽。如果误把它们放进技能树，会白白吃掉玩家一个槽位。

### 71.3 新的八个区段

| 区段 | 内容 |
|---|---|
| 一、属性 Attribute | 主属性 / 次属性 / 元属性 |
| 二、输入 Input | 主动槽 1-5 + LMB/RMB，被动槽 Passive_1/2 |
| 三、伤害与减益 | DamageType / Debuff 类型 / SetByCaller 参数 |
| 四、技能标识 Ability | **本次重点**，见 71.4 |
| 五、技能状态与类型 | Status.Locked/Eligible/Unlocked/Equipped、Type.* |
| 六、冷却 Cooldown | 与技能一一对应 |
| 七、动画与插槽 | CombatSocket / Montage |
| 八、玩家状态 Player | Block_* / ShockLoop |

### 71.4 Ability 层拆成三块

```cpp
// ---- 4.1 技能树内：会出现在 SpellTree，玩家可解锁 / 装备 ----
// 主动技能
FGameplayTag My_Abilities_Fire_FireBolt;
FGameplayTag My_Abilities_Lighting_Electrocute;
FGameplayTag My_Abilities_Arcane_ArcaneShards;   // 新增
// 被动技能
FGameplayTag My_Abilities_Passive_HaloOfProtection;
FGameplayTag My_Abilities_Passive_LifeSiphon;
FGameplayTag My_Abilities_Passive_ManaSiphon;

// ---- 4.2 技能树外：通用能力，不进技能树、不占玩家技能槽 ----
FGameplayTag My_Abilities_Attack;    // 近战普攻，绑 LMB
FGameplayTag My_Abilities_Summon;    // 敌人召唤
FGameplayTag My_Abilities_HitReact;  // 受击，暂时没使用

// ---- 4.3 空技能哨兵 ----
FGameplayTag My_Abilities_None;
```

### 71.5 为什么 ArcaneShards 要两个 tag

| Tag | 位置 | 谁在用 |
|---|---|---|
| `My_Abilities.Arcane.ArcaneShards` | `.h:97` / `.cpp:213` | `GA_ArcaneShards` 的 `AbilityTags`；`DA_SpellTreeInfo` 的 `AbilityTag` |
| `My_CoolDown.Arcane.ArcaneShards` | `.h:137` / `.cpp:283` | `GE_Cooldown_ArcaneShards` 的 `SetByCaller` |

两个名字长得很像，用途完全不同：一个回答「是哪个技能」，一个回答「这个技能冷却多久」。**别混填。** 这是整套框架的固定套路，FireBolt 也是两个（`My_Abilities.Fire.FireBolt` + `My_CoolDown.Fire.FireBolt`）。

### 71.6 `None` 与 `Type_None` 是两层哨兵

- `My_Abilities_None` 比的是「**是哪个**技能」，等价于 `AbilityTag` 的 nullptr。取消选中、蓝图里没配 `AbilityTag` 时用它占位。
- `My_Abilities_Type_None` 比的是「**是哪类**技能」。当前项目尚未使用。

两层不能混用。

### 71.7 `.cpp` 的注册块同步拆开

原来是一个 `Abilities Tags` 大块，现在拆成：

```cpp
/*
* Abilities Tags（技能树外：通用能力）
*/      // Attack / Summon / HitReact / None

/*
* SpellTree Ability Tags（技能树内：可解锁 / 装备）
*/      // FireBolt / Electrocute / ArcaneShards
```

`My_Abilities_None` 留在「技能树外」那块末尾 —— 它不属于任何一边，但挨着上下文更好读。

### 71.8 编译之后还要做的事

原生 tag 是模块启动时 `AddNativeGameplayTag` 注册的，**热重载看不到**，必须重启编辑器才能在 Tag 列表里选到。

BP 侧三处：

1. `DA_SpellTreeInfo` 的 `SpellTreeAbilities` 加一条：`AbilityTag` = `My_Abilities.Arcane.ArcaneShards`、`Status` = `Eligible`、`AbilityType` = `Offensive`
2. `GA_ArcaneShards` 的 `AbilityTags` 填 `My_Abilities.Arcane.ArcaneShards`
3. `GE_Cooldown_ArcaneShards` 的 `SetByCaller` 用 `My_CoolDown.Arcane.ArcaneShards`

> 注意：教程的 `UArcaneShards`（`Source/Aura/Public/AbilitySystem/Abilities/ArcaneShards.h`）目前还是纯教程代码，没有 `My_` 版本。按项目约定不能改教程源码，要重写必须新建 `My_ArcaneShards.h/.cpp` 继承 `AMy_AuraGameplayAbility`，再让 `BP_ArcaneShards` 改继承。

---

## 七十二、`WaitInputPress` 的真实触发链 + 法阵重现的根因（★）

### 72.1 现象

`GA_ArcaneShards`：按 3 显示法阵，再按 3 应该取消（藏起法阵 + `EndAbility`）。实际表现是法阵「消失一下又出现」。教程说在 `EndAbility` 前加一个 `Delay` 就好了。



### 72.2 两条平行通道（★ 最容易搞错的地方）

`AbilityInputTagPressed` 里连续两句，看着都像「通知输入」，其实是两条独立通道：

| 代码 | 实际做了什么 | 消费者 |
|---|---|---|
| `:166` `AbilitySpecInputPressed(Spec)` | `Spec.InputPressed = true`；若激活则调 `Instance->InputPressed()` | ① `WaitInputPress` 的 `bTestInitialState` 读那个标记 ② C++ 子类 override 的钩子 |
| `:174` `InvokeReplicatedEvent(InputPressed, ...)` | 按 `(SpecHandle, PredictionKey)` 取缓存，`Delegate.Broadcast()` | `WaitInputPress` / `WaitInputRelease` |

**`WaitInputPress` 绑的是后者。** 绑定点在 `AbilityTask_WaitInputPress.cpp:72`：

```cpp
DelegateHandle = ASC->AbilityReplicatedEventDelegate(
    EAbilityGenericReplicatedEvent::InputPressed,
    GetAbilitySpecHandle(), GetActivationPredictionKey()
).AddUObject(this, &UAbilityTask_WaitInputPress::OnPressCallback);
```

而 `AbilityReplicatedEventDelegate` 返回的就是 `GenericEvents[EventType].Delegate`（`AbilitySystemComponent_Abilities.cpp:3615`），**只有 `InvokeReplicatedEvent` 会 Broadcast 它**。

前一条通道为什么也要保留？因为 `UGameplayAbility::InputPressed()` 在 UE5.2 是**空实现**：

```cpp
/** Input binding stub. */
virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, ...) {};   // GameplayAbility.h:386
```

引擎里**根本没有 `OnInputPressed` 这个委托**（整个 GameplayAbilities 插件 grep 零匹配）。所以 `AbilitySpecInputPressed` 对蓝图技能唯一的实际作用就是设那个 `Spec.InputPressed` 标记。

### 72.3 `InvokeReplicatedEvent` 名字骗人

头文件注释（`AbilitySystemComponent.h:1531`）写得很清楚：

> Calls **local callbacks** that are registered with the given Generic Replicated Event

**一行 RPC 都没有。** 名字里的 "Replicated" 指的是「这个事件会被缓存，可被远端消费」，不是「本函数负责同步」。

### 72.4 真正发 RPC 的是 task

`OnPressCallback`（`AbilityTask_WaitInputPress.cpp:30-38`）：

```cpp
if (IsPredictingClient())
    ASC->ServerSetReplicatedEvent(InputPressed, ..., ASC->ScopedPredictionKey);  // 客户端 → 服务器
else
    ASC->ConsumeGenericReplicatedEvent(InputPressed, ...);                      // 清标记
```

服务器侧 `ServerSetReplicatedEvent_Implementation`（`:3392`）再调一次 `InvokeReplicatedEvent`，服务器上的 task 才跟着响；服务器 → 客户端走 `ClientSetReplicatedEvent_Implementation`（`:3460`），同理。

**事件复制是 task 在消费时自己发起的**，`InvokeReplicatedEvent` 只是个本地事件总线。

### 72.5 `bTriggered` 缓存与「补发」

`FAbilityReplicatedData`（`GameplayAbilityTargetTypes.h:675-681`）：

```cpp
bool bTriggered;                          // 事件发生过没有
FVector_NetQuantize100 VectorPayload;     // 只有 WithPayload 版本才用
FSimpleMulticastDelegate Delegate;        // 无参数
```

因为委托**无参**，「InputPressed 发生了」这句话除了「发生了」之外没有别的信息 —— 所以**存一个 bool 就够**，不用存内容。

设计意图：服务器发起的技能，客户端实例可能**晚于**事件才 `Activate()` 绑委托，那时 `Broadcast()` 没人听，事件就丢了。所以先把 `bTriggered = true` 记下来，等绑完委托再回头补发（`CallReplicatedEventDelegateIfSet`，`:3572`）。

补发和首发是**同一行代码**：

```cpp
ReplicatedData->GenericEvents[EventType].Delegate.Broadcast();   // 首发 :3415
CachedData->GenericEvents[EventType].Delegate.Broadcast();       // 补发 :3580
```

所以「补发」不是第二条通道，就是把当初没人听见的那句话再喊一遍。

### 72.6 同帧时间线（根因）

第二次按 3 的完整过程：

1. `Started` → `AbilityInputTagPressed`
2. `:168 if (IsActive())` 成立 → `:174 InvokeReplicatedEvent`
3. → `Delegate.Broadcast()`（**同步**）→ `WaitInputPress::OnPressCallback`
4. → `OnPress.Broadcast()`（同步）→ 蓝图 `Hide Magic Circle` + `End Ability` **全部跑完**
5. 回到 `:168`，`IsActive()` 已经 false
6. **同一帧** `Triggered` → `AbilityInputTagHeld` → `:203 if (!IsActive())` 成立 → `:205 TryActivateAbility`
7. → `ActivateAbility` → `Sequence Then 0` → `Show Magic Circle`

第 6 步就是根因：**`Pressed` 和 `Held` 在同一帧都跑**（Enhanced Input 的 `Started` 和 `Triggered` 同帧触发），`Pressed` 把技能结束了，`Held` 看到「没在跑」就当成玩家又按了一次。

而 `My_Aura_Controller::HideMagicCircle`（`:46`）是 `Destroy()`，所以第二次 `ShowMagicCircle` 发现 `IsValid(MagicCircle)` 为 false，直接 Spawn 了一个新的 —— 视觉上就是「消失又出现」。

### 72.7 `Delay` 为什么有效

`Delay` 是潜行节点，执行到那里立刻返回。于是 `EndAbility` 被推迟到 0.1 秒后，同帧的 `AbilityInputTagHeld:203` 看到的仍是 `IsActive() == true`，跳过 `TryActivateAbility`。

**它不是「等动画播完」，是「让技能多活一帧」。**

### 72.8 `Delay` 的局限（★ 教程没说）

`Triggered`（对应 `Held`）在按住期间是**每帧都触发**的。所以如果一直按住键 3 超过 Delay 时长，Delay 到点 `EndAbility` 后，下一帧 `Triggered → Held` 又会看到 `!IsActive()` 成立，还是会把技能重新拉起来一次。

教程演示里大家都是快速点一下就松手，所以看起来「好了」。**这是同帧补丁，不是真修。**



### 72.9 `IsActive()` 守卫到底防什么

`:168` 那个判断不能删，但影响范围比想象中窄。

`WaitInputPress::Activate()` 里补发是有条件的（`:73`）：

```cpp
if (IsForRemoteClient())
{
    if (!ASC->CallReplicatedEventDelegateIfSet(...))
        SetWaitingOnRemotePlayerData();
}
```

`IsForRemoteClient()`（`GameplayAbility.cpp:1682`）：

```cpp
if (bIsAuthority && !bIsLocallyControlled) return true;   // 服务器在替远端玩家跑这个技能
```

三种环境：

| 环境 | `bIsAuthority` | `bIsLocallyControlled` | `IsForRemoteClient()` | 补发逻辑 |
|---|---|---|---|---|
| 纯客户端 | false | true | false | 不跑 |
| 监听服务器（PIE 单机 / 主机） | true | **true** | false | 不跑 |
| 专用服务器 | true | **false** | **true** | **跑** |

**没有守卫会怎样**（只在专用服务器上发作）：

1. 第一次按下，技能还没激活，但 `:174` 照样把 `bTriggered = true` 写进缓存
2. `Broadcast()` 时没有监听者 → 事件被「存着」
3. `TryActivateAbility` → `WaitInputPress::Activate()` 绑委托
4. `CallReplicatedEventDelegateIfSet` 读到这个脏标记 → 补发 → `OnPress` 立刻执行
5. 刚 `Show` 出来的法阵马上被 `Hide`，接着 `EndAbility`

而且不是一次性：缓存键是 `(SpecHandle, ActivationPredictionKey)`，服务器上这个 key 一直是无效值，所以同一个 Spec **每次激活都会命中同一个脏标记**。

**在单机 / 监听服务器上，删掉守卫什么都不会发生** —— 脏标记躺着但没人读。这就是它「看起来可有可无」的原因。



### 72.10 `Pressed` 与 `Released` 的 `IsActive()` 差别

两处其实**都判了**，只是写法不同：

```cpp
// Pressed（:158 / :168）—— 条件拆成两层
if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
{
    AbilitySpecInputPressed(AbilitySpec);        // 无条件跑
    if (AbilitySpec.IsActive())                  // ← 嵌套
    {
        InvokeReplicatedEvent(InputPressed, ...);
    }
}

// Released（:225）—— 条件合并成一层
if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive())   // ← 藏在这儿
{
    AbilitySpecInputReleased(AbilitySpec);
    InvokeReplicatedEvent(InputReleased, ...);
}
```

`InvokeReplicatedEvent` 在两边**都必须**被保护，理由相同（听众只存在于正在运行的技能实例里）。

真正的差别在它上面那一行：

| | 调用 | 有没有被 `IsActive()` 包住 | 为什么 |
|---|---|---|---|
| Pressed | `AbilitySpecInputPressed` | ❌ 无条件 | 要设 `Spec.InputPressed = true`，这是「手指按着」的物理事实，跟技能状态无关 |
| Released | `AbilitySpecInputReleased` | ✅ 包住了 | 省事 |

而 Released 这一层**其实不是必需**的，因为 `AbilitySpecInputReleased`（`:2596`）内部自己就判了：

```cpp
void UAbilitySystemComponent::AbilitySpecInputReleased(FGameplayAbilitySpec& Spec)
{
    Spec.InputPressed = false;      // 无条件
    if (Spec.IsActive())            // ← 内部自己判了
    {
        Instance->InputReleased(...);
    }
}
```

外面再套一层纯粹是「瞬发技能松手时技能早结束了，整段没必要进」，省几个指令。

### 72.11 稳妥的三种解法

| 方案 | 做法 | 评价 |
|---|---|---|
| 配 Cooldown GE | `GA_ArcaneShards` 填 `Cooldown Gameplay Effect Class` | 最 GAS 原生。`EndAbility` 后冷却 tag 还在，`TryActivateAbility` 直接被挡，永不重现 |
| 改用 `Wait Input Release` | 松手才 `Hide + EndAbility` | 语义最干净（按住瞄准、松手释放）。`Released` 一次按下只来一次，且 `:225` 有守卫 |
| 加「本帧刚结束」抑制 | 在 `AbilityInputTagHeld` 里加标记，`Pressed` 结束时置位、下一帧清掉 | 通用但要动 ASC 代码 |

### 72.12 顺带：`WaitInputPress` 为什么不监听键盘

它绑的是**当前 GA 实例自己的** `AbilityReplicatedEventDelegate`，完全不知道键盘、不知道按键号。

「只识别键 3」的过滤发生在更上游 —— `AbilityInputTagPressed:158` 的 `DynamicAbilityTags.HasTagExact(InputTag)`，只有「装备在槽位 3」的那个 Spec 的 `DynamicAbilityTags` 里含 `My_InputTag_3`。

由此推出三条：

1. **换槽位跟着变**：把 GA 装到槽位 4，按 4 也能触发，task 一个字都不用改
2. **可以一键多技能**：`:154` 的 for 循环没有 `break`，两个 Spec 都含同一个 tag 就两个都被通知
3. **`Test Already Pressed` 千万别勾**：勾上后 task 在 `Activate()` 那一刻会读 `Spec.InputPressed`（就是 `:166` 设的那个标记），发现「已经按着了」就立刻广播一次 `OnPress`。而首次激活是 `Held` 触发的，那时 `Pressed` 早把标记置 true 了 —— 一勾上，法阵刚显示就被自己关掉

---

## 七十三、鼠标光标按「是否指着敌人」显隐（★）

### 73.1 起因

原来 `ShowMagicCircle` 里直接 `bShowMouseCursor = false`，瞄准时看不到鼠标中心点，很不方便。

需求：**默认显示光标，只有鼠标停在敌人身上才隐藏**；并且要通用 —— 不能绑在某个技能里。

### 73.2 为什么放在 `CursorTrace`

因为 `CursorTrace()` 本来就：

- 每帧跑（`PlayerTick` 里调用）
- 已经算出 `ThisActor`（鼠标下面是不是敌人）

直接复用，不用新增任何探测。而且它**完全不提技能**，所以以后加火球瞄准、电击引导，一行都不用写。

### 73.3 单出口重构

原来是两处 `return` 提前退出（被 tag 挡住 / 没打到东西）。那样就得在两个出口各写一次光标状态，同一个函数里写两次同一个值容易出错。

改成 `if / else` + 末尾统一处理：

```cpp
void AMy_Aura_Controller::CursorTrace()
{
	// 本帧鼠标是否停在敌人身上（默认不是）
	bool bOverEnemy = false;

	if (被 My_Player_Block_CursorTrace 挡住)
	{
		// 清高亮、清 LastActor / ThisActor
	}
	else
	{
		GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
		if (CursorHit.bBlockingHit)
		{
			LastActor = ThisActor;
			ThisActor = Cast<IMy_Enemy_Interface>(CursorHit.GetActor());
			bOverEnemy = (ThisActor != nullptr);
			// 高亮切换
		}
	}

	// 全函数唯一的出口
	UpdateMouseCursor(bOverEnemy);
}
```

> 语义保持不变：无 `bBlockingHit` 时 `ThisActor` 仍不清空，高亮会残留（教程原行为）。



### 73.4 意图 vs 现状（`bCursorHiddenByMe`）

```cpp
void AMy_Aura_Controller::UpdateMouseCursor(bool bOverEnemy)
{
	// bOverEnemy         世界现状：本帧鼠标是否在敌人身上
	// bHideCursorOnEnemy 我的策略：要不要隐藏
	// bCursorHiddenByMe  我的历史：上次的意图，决定这次该不该动手

	const bool bWantHide = bOverEnemy && bHideCursorOnEnemy;

	// 意图没变就不碰 bShowMouseCursor，把它让给别人（UI 等）管
	if (bCursorHiddenByMe == bWantHide) return;

	bCursorHiddenByMe = bWantHide;
	bShowMouseCursor = !bWantHide;
}
```

`bCursorHiddenByMe` 记的是**意图**，不是现状。两者可能不一致，而这是故意的。

没有它会怎样（每帧硬写 `bShowMouseCursor = !bOverEnemy`）：

| 帧 | 发生了什么 | `bShowMouseCursor` |
|---|---|---|
| 100 | 指着敌人，写 false | false（藏了） |
| 101 | 按 B 打开背包，UI 写 true | true |
| 102 | `CursorTrace` 又跑，还指着敌人 → 又写 false | **false** ← 背包里光标没了 |
| 103 | 玩家点不到格子 | false |

有了它之后：

| 帧 | 发生了什么 | `bCursorHiddenByMe` | `bShowMouseCursor` |
|---|---|---|---|
| 100 | 指着敌人，意图 true ≠ 上次 false → 写 | true | false |
| 101 | 还指着敌人，意图 == 上次 → **return** | true | false（没动） |
| 102 | 打开背包，UI 写 true | true | true |
| 103 | 意图 == 上次 → **return** | true | **true** ← UI 的没被踩 |
| 104 | 关背包 + 鼠标移开敌人 → 意图 false ≠ 上次 → 写 | false | true |

第 103 帧 `bCursorHiddenByMe` 是 `true` 而光标是显示的 —— **不一致，但正确**。因为它是「我上次想不想藏」，不是「光标现在什么样」。只要意图没变，我就没有理由再伸手。

`bShowMouseCursor` 是 `APlayerController` 上的**公共开关**，游戏逻辑、UI、过场动画都会动它，你只是众多使用者之一。

### 73.5 这个模式有学名

不是野路子，是「多个系统共享一个可变状态」的标准解法之一：

| 领域 | 叫法 |
|---|---|
| 通用软件 | 幂等 setter（idempotent setter）/ 带守卫的写入 |
| 图形/引擎 | 状态缓存（state caching） |
| UI 框架 | diffing / reconciliation（React 虚拟 DOM diff 本质就是这个） |
| 游戏输入 | 边沿触发（edge-triggered），对应「电平触发」 |
| 数据库 | 乐观并发里「只在版本号变了才写」 |

核心永远是：**先比较，一样就别动。**

引擎自己也这么写 —— `APlayerController::SetShowMouseCursor`（`PlayerController.cpp:2589`）：

```cpp
void APlayerController::SetShowMouseCursor(bool bShow)
{
	if (bShowMouseCursor != bShow)      // ← 一模一样
	{
		UE_LOG(LogViewport, Display, TEXT("Player bShowMouseCursor Changed, %s -> %s"), ...);
		bShowMouseCursor = bShow;
	}
}
```

连日志都只在真的变了才打。旁边还有个只读的 `ShouldShowMouseCursor()`（`:2584`），给「每帧来问一次」的人用。

### 73.6 push vs pull

- **push 模型**（当前实现）：谁想改，谁去推一下。所以必须靠「记住意图」来避免互相踩。
- **pull 模型**：没人去改状态，每帧问一次「现在该是什么样」。Slate 就是 —— 鼠标下面的 widget 每帧返回 `FCursorReply`，`FSlateApplication` 拿最后结果去设光标。没有「谁去 Set」，天然不打架。

`CursorTrace()` 其实已经是 pull 的一半了（每帧算出 `bOverEnemy` = 现在该是什么样）。唯一还残留 push 的，就是写 `bShowMouseCursor` 那一下 —— 因为 UE 这个属性就是 push 式 API，绕不开。

### 73.7 代价（取舍）

别人趁「我不插手」的时候改了光标，我**不会去纠正**。比如鼠标停在敌人身上（意图=藏），此时打开背包 UI 设了 true，关背包后 UI 又设回 true —— 这一轮就「想藏但没藏成」，要等鼠标离开敌人再进来（意图翻转一次）才重新接管。

**宁可偶尔漏管一次，也不覆盖别人的决定。** 对光标显隐这种视觉细节来说，这个取舍是对的。

> 如果哪天改成「只有瞄准时才隐藏」，把 `UpdateMouseCursor(bOverEnemy)` 换成 `UpdateMouseCursor(bOverEnemy && bAiming)` 就行，一个 `&&`。

---



## 附：本次会话 C++ 改动汇总（全部在 `My_` 目录下，合规）

| 文件 | 改动 | 对应章节 |
|---|---|---|
| `MY_AbilitySystem/ExeCalc/My_ExeCalc_Damage.cpp` | `Execute_Implementation` 开头 4 指针空判 → `return` | 62.5 |
| `MY_AbilitySystem/My_AuraAbilitySystemLibrary.cpp` | ① `ApplyDamageEffect` 开头 2 个 ASC 空判；② `GiveStartupAbilities` 技能等级 `Clamp(1, 31)` | 62.5 / 65.6 |
| `MY_AbilitySystem/Ability/My_AuraBeamSpell.cpp` | `StoreAdditionalTargets` 加 `IsNotFriend` 阵营过滤 | 63.3 |

编码校验：三文件均 `BOM: efbbbf` / 纯 CRLF ✓

遗留未做：

- `My_ExeCalc_Damage.cpp` 里既有调试打印（第 133-135 `[Debuff判定]`、279 / 298 / 307 / 309 `LogTemp`）
- `My_ExeCalc_Damage.cpp:243-246` `CharacterClassInfo->DamageCalculationCoefficients` 无空判
  （客户端 `GetGameMode` 返回 null 会崩；目前 ExecCalc 只在服务器跑，没暴露）

第六十七章无 C++ 改动（纯链路梳理），但顺链查出两个缺陷待修，见 67.8 / 67.9：

- `AddCharacterPassiveAbilitiesFromASC` 漏 `My_Abilities_Status_Equipped` → 被动技能装不进槽
- `ServerEquipAbility` 的 `ClientEquipAbility` 写在 `if (bStatusValid)` 外 → 假回执
- `ClearSlot` 只删 InputTag 不改 StatusTag，且被顶掉的旧技能没广播给 UI

第六十八章的 C++ 改动（`My_AuraAbilitySystemComponent.h` / `.cpp`）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `.h:56-78` | 槽位声明按「查询 / 修改」分组；删掉重复的 `AbilityHasSlot(const FGameplayAbilitySpec*, ...)` 重载；`ClearSlot` 从误改的 `static` 改回非静态 | 68.2 |
| `.cpp:62-74` | `AddCharacterPassiveAbilitiesFromASC` 补 `My_Abilities_Status_Equipped` | 68.3 |
| `.cpp:304-365` | 五个槽位辅助函数重写：`AbilityHasAnySlot` 复用取 InputTag；`SlotIsEmpty` 复用 `GetSpecWithSlot`；`IsPassiveAbility` 加两级空判；`AssignSlotToAbility` 末尾标脏 | 68.2 |
| `.cpp:481-536` | `ServerEquipAbility_Implementation` 全量重写为七步 | 68.2 |
| `.cpp:549-558` | `ClearSlot` 恢复 `MarkAbilitySpecDirty` + 空判 | 68.5 |
| `.cpp:138-143` | 过时的「⚠️ 已知缺失 … 恢复时记得补锁」注释 → 换成锁原理说明 | 68.4 |

编码校验：两文件均 `BOM: efbbbf` / 纯 CRLF ✓（**未编译**，由用户在 UE 内验证）

**修掉的 4 个问题**（对应 67.8 / 67.9）：

1. 非被动的旧占用者没清 → 两个 Spec 共享同一 InputTag（按一个键同时放两个技能）
2. `ClearSlot` 漏标脏 → 客户端 UI 认为旧技能还占着槽
3. `GetSpecWithSlot` 返回的裸指针跨锁使用 → 改为先抓 `Handle`，后续用 Handle 而非指针
4. `SlotIsEmpty` / `GetSpecWithSlot` 之间缺空判 → 直接 `if (FGameplayAbilitySpec* Occupant = ...)`

第六十九章的 C++ 改动（被动技能特效链路）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `MY_AbilitySystem/My_AuraAbilitySystemComponent.cpp:530-539` | `MulticastActivatePassiveEffect(AbilityTag, false)` → `true`，补 3 行注释说明 | 69.7 |
| `MY_AbilitySystem/Passive/My_PassiveNiagaraComponent.h` | 加 `ActivateIfEquipped` 声明 + `class UMy_AuraAbilitySystemComponent;` 前置声明 | 69.6 |
| `MY_AbilitySystem/Passive/My_PassiveNiagaraComponent.cpp` | 加 `ActivateIfEquipped` 实现，`BeginPlay` 两个分支都调用；补 `My_AuraGamePlayTags_Singleton.h` | 69.6 / 69.8 |
| 上面两个新文件 | 补 BOM（原来没有，其它 `My_` 文件都有） | — |

编码校验：`My_AuraAbilitySystemComponent.cpp` `BOM: efbbbf` / 642 行全 CRLF；
`My_PassiveNiagaraComponent.h/.cpp` 补 BOM 后纯 CRLF；三者均 0 空格缩进非注释行 ✓
（**未编译**，由用户在 UE 内验证）

**此前遗留的 `MulticastActivatePassiveEffect` 已补齐**，现在装备流程的特效开关是完整的：

| 位置 | 动作 |
|---|---|
| `ServerEquipAbility` 第③步 | `MulticastActivatePassiveEffect(旧被动, false)` + `OnDeactivatePassiveAbility.Broadcast` |
| `ServerEquipAbility` 第⑥步 | `MulticastActivatePassiveEffect(新被动, true)` + `TryActivateAbility` |
| `My_PassiveNiagaraComponent::BeginPlay` | `ActivateIfEquipped` 兜底开局直授的被动 |

**仍需在 BP 侧确认**（代码无法覆盖）：三个组件的 Niagara `Asset`、`PassiveSpellTag` 与 GA `AbilityTags` 精确匹配、GA 的 `AbilityTags` 是否填写。

第七十章的 C++ 改动（`My_MagicCircle` 的 root 结构）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `My_AbilityActor/My_MagicCircle.h` | 新增 `SceneRoot`（`USceneComponent`）；`MagicCircleDecal` 的 `EditAnywhere` → `VisibleAnywhere, BlueprintReadOnly` | 70.5 |
| `My_AbilityActor/My_MagicCircle.cpp` | `SetRootComponent(SceneRoot)`；Decal 改为 `SetupAttachment(SceneRoot)`；补 `Components/SceneComponent.h` | 70.5 |
| 上面两个新文件 | 补 BOM（原来没有），CRLF / Tab 校验通过 | — |

**改掉的问题**：原来 `SetupAttachment(GetRootComponent())` 在构造函数里传 `nullptr`，等于空操作，靠 `FixupNativeActorComponents` 兜底把 Decal 设成 root，并刷一条 Warning。Decal 当 root 的后果：Actor 包围盒半径 = `DecalSize`（会被贴花尺寸撑大）、root 组件没有组件级 gizmo（编辑器里无法 W/E/R）。

**未编译**，由用户在 UE 内验证。编译后需在 `BP_MagicCircle` 里检查：Components 面板是否出现 `SceneRoot` + `DefaultSceneRoot` 并存（若是则删掉 `DefaultSceneRoot`，把 Decal 挂到 `SceneRoot` 下），以及 `DecalSize` 与材质是否被重置。

第七十一章的 C++ 改动（Tag 结构体）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `My_AuraGamePlayTags_Singleton.h` | 重排为 8 个编号区段；第四区拆成 4.1 技能树内 / 4.2 技能树外 / 4.3 空技能哨兵；新增 `My_Abilities_Arcane_ArcaneShards`（`:97`）与 `My_CoolDown_Arcane_ArcaneShards`（`:137`） | 71.3 / 71.4 / 71.5 |
| `My_AuraGamePlayTags_Singleton.cpp` | Abilities 注册块拆成「技能树外」/「SpellTree 技能树内」两块；新增两个 `AddNativeGameplayTag`（`:213` / `:283`） | 71.7 |

编码校验：两文件均 `BOM: efbbbf` / 纯 CRLF / 0 空格缩进非注释行 ✓（**未编译**）

BP 侧待做（见 71.8）：`DA_SpellTreeInfo` 加条目、`GA_ArcaneShards` 填 `AbilityTags`、`GE_Cooldown_ArcaneShards` 填 `SetByCaller`。**改完必须重启编辑器**，热重载看不到原生 tag。

第七十二章无 C++ 改动（纯引擎源码梳理 + 根因定位）。

第七十三章的 C++ 改动（鼠标光标显隐）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `My_Controler/My_Aura_Controller.h` | 新增 `UpdateMouseCursor` 声明、`bHideCursorOnEnemy`（`EditDefaultsOnly`，BP 可关）、`bCursorHiddenByMe` | 73.4 |
| `My_Controler/My_Aura_Controller.cpp:32` | `ShowMagicCircle` 删掉 `bShowMouseCursor = false;`，加一行说明注释 | 73.2 |
| `My_Controler/My_Aura_Controller.cpp:46` | `HideMagicCircle` 删掉 `bShowMouseCursor = true;` | 73.2 |
| `My_Controler/My_Aura_Controller.cpp:99` | `CursorTrace` 由两处 early-return 改为单出口（`if/else` + 局部 `bOverEnemy`） | 73.3 |
| `My_Controler/My_Aura_Controller.cpp:135` | 新增 `UpdateMouseCursor`：只在意图翻转时写 `bShowMouseCursor` | 73.4 |

编码校验：两文件均 `BOM: efbbbf` / 纯 CRLF ✓（**未编译**）

**行为变化**：瞄准时（法阵已显示）光标默认可见，只有鼠标停在敌人身上才隐藏，离开立刻恢复。因为逻辑里不含任何技能，所以对所有技能自动生效。

**已知代价**：别人在「我不插手」期间改了光标，本类不会纠正，要等下一次意图翻转才重新接管（见 73.7）。

---

## 七十四、法阵点位收集器：`GetGroundPoints` 的实现与坑（★）

### 74.1 为什么要一个「点位 Actor」

法阵要按技能等级在圈内生成 N 个 Niagara 特效，位置从哪来？两条路：

| 做法 | 优点 | 缺点 |
|---|---|---|
| **A. C++ 算** | 不用额外资源；改数量只改一个数 | 只能出规则图形（圆环、螺旋）；想摆六芒星得写一堆三角函数；美术想微调就得改代码 |
| **B. 手摆 Actor** | 任意图案；每个点的 Z 可以单独调；改图案不动代码 | 多一个 Actor；每个点一次射线 |

教程选 B。核心观念：**点位是数据，不是算法。**

### 74.2 数据怎么存：具名指针 + 平行数组（两个都要）

| 成员 | 类型 | 给谁用 |
|---|---|---|
| `PT_0` ~ `PT_10` | `TObjectPtr<UBillboardComponent>` | **编辑器**：Details 面板能选、视口能拖 |
| `ImmutablePts` | `TArray<TObjectPtr<USceneComponent>>` | **代码**：`for` 循环遍历 |
| `OriginalOffsets` | `TArray<FVector>` | **计算**：手摆偏移的只读快照 |

只留数组 → 视口里点不到具体某个点；只留具名指针 → 得手写 11 段一样的逻辑。**两者都要。**

`ImmutablePts` 的类型故意声明成基类 `USceneComponent` 而不是 `UBillboardComponent`，这样以后换组件类型（换成 `UArrowComponent` 之类）不用改数组。

**`Immutable` 这个名字有歧义**：它指的是「数组的成员和顺序不变」，数组里那些**组件本身**会被贴地逻辑改 transform。别读成「点位不可变」。



### 74.3 教程实现的 6 个问题

#### ① 累积漂移（唯一的真 bug）

```cpp
FVector ToPoint = Pt->GetComponentLocation() - Pt_0->GetComponentLocation();   // PointCollection.cpp:73
ToPoint = ToPoint.RotateAngleAxis(YawOverride, FVector::UpVector);             // :74
Pt->SetWorldLocation(Pt_0->GetComponentLocation() + ToPoint);                  // :75
```

`:73` 读的是组件**此刻**的世界位置，而 `:75` 上一轮已经把这个位置改过了。于是「原始偏移」和「上次旋转后的结果」混在一起。

PT_1 手摆 `(100,0,0)`，`YawOverride` 固定 45°：

| 第几次调用 | 读到的 `ToPoint` | 转 45° 后写回 |
|---|---|---|
| 1 | (100, 0, 0) | (70.7, 70.7, 0) |
| 2 | (70.7, 70.7, 0) | (0, 100, 0) |
| 3 | (0, 100, 0) | (−70.7, 70.7, 0) |

**每调一次就多转 45°，图案会绕圈。**

为什么平时看不出来：法阵每次施法都是新 spawn 的 Actor，只调一次就销毁。一旦改成复用（缓存、对象池、或把 PointCollection 直接摆进关卡），立刻暴露。

附带问题：`Pt_0` 自己在 `i=0` 时也被吸到地面，所以 `i>0` 读 `Pt_0->GetComponentLocation()` 拿到的是**地面高度**。绕 `UpVector` 转不改 Z、后面又重设 Z，所以没出错——但这依赖「先改、后覆盖」的执行顺序，很脆。

#### ② 查询写在循环里

```cpp
for (USceneComponent* Pt : ImmutablePts)
{
    TArray<AActor*> IgnoreActors;
    UAuraAbilitySystemLibrary::GetLivePlayersWithinRadius(this, IgnoreActors, TArray<AActor*>(), 1500.f, GetActorLocation());  // :83
    FCollisionQueryParams QueryParams;                                                                                          // :85
}
```

11 个点位查 11 遍活玩家，参数完全一样。`QueryParams` 也重建 11 次。

#### ③ `GroundLocation` 是死参数

签名里有 `const FVector& GroundLocation`，函数体**一次都没读**。纯残留。

#### ④ 射线打空不判断

```cpp
const FVector AdjustedLocation = FVector(..., HitResult.ImpactPoint.Z);   // :89
Pt->SetWorldRotation(UKismetMathLibrary::MakeRotFromZ(HitResult.ImpactNormal));  // :91
```

没打到东西时 `ImpactPoint` 是 `(0,0,0)`、`ImpactNormal` 是零向量 → 点位**瞬移到世界原点**，`MakeRotFromZ(零向量)` 返回退化矩阵（可能带 NaN）。

#### ⑤ `BlueprintPure` + 改状态

函数标了 `BlueprintPure`，里面却到处 `SetWorldLocation`。Pure 的约定是「无副作用、随时可重算」，编译器不知道它有副作用，所以在蓝图里**每次读取返回值都重算一遍**。

这就是「`GetGroundPoints` 在 For Each Loop 里每轮都评估」的根源——不是蓝图抽风，是函数签名骗了它。

#### ⑥ `checkf` 会崩游戏

```cpp
checkf(ImmutablePts.Num() >= NumPoints, TEXT("Attempted to access ImmutablePts out of bounds."));  // :63
```

等级给 `NumPoints = 12`（只有 11 个点），Development 构建直接断言崩掉。

**小事**：`GetComponentLocation()` 一个点调 3 次；`500.f` / `1500.f` 硬编码；`TArray<USceneComponent*>` 裸指针（UE5 建议 `TObjectPtr`）。



### 74.4 修法：三步坐标变换

```cpp
// ① 局部方向 -> 世界方向
FVector Offset = GetActorQuat().RotateVector(OriginalOffsets[i]);

// ② 叠加技能要求的额外旋转（PT_0 是圆心，绕自己转没意义）
if (i > 0) Offset = Offset.RotateAngleAxis(YawOverride, FVector::UpVector);

// ③ 方向 + 起点 = 世界里的点
const FVector Target = GroundLocation + Offset;
```

关键是 **`Offset` 是向量（往哪走多远），`Target` 是点（绝对位置）**。向量加起点才成点。

`OriginalOffsets` 存的是**相对圆心 PT_0 的局部偏移**（注意不是直接读 `GetRelativeLocation()`，原因见下面的「根组件陷阱」），必须乘上 Actor 的朝向才能变成世界方向：

| Actor 朝向 | 手摆局部偏移 | `RotateVector` 后 | 点位落在 |
|---|---|---|---|
| 朝东 yaw=0° | (100, 0, 0) | (100, 0, 0) | 圆心东边 100 |
| 朝北 yaw=90° | (100, 0, 0) | (0, 100, 0) | 圆心北边 100 |
| 朝西 yaw=180° | (100, 0, 0) | (−100, 0, 0) | 圆心西边 100 |

不转的话，Actor 怎么转图案都不动。

**为什么要分两步转**：两个旋转来源不同。

| | 来源 | 什么时候变 |
|---|---|---|
| `GetActorQuat()` | Actor 在关卡里摆的朝向 | 关卡里拖一下才变 |
| `YawOverride` | 技能/蓝图传的参数 | 每次施法可以不一样 |

合成一个四元数再转一次也行，但分开写能一眼看出「哪个是环境、哪个是参数」。

#### 缓存为什么必须在运行时做

`OriginalOffsets` 不能在构造函数里填。你在蓝图里手摆的点位写的是 **BP CDO 的组件模板**，C++ 构造函数跑的时候那些点还是 `(0,0,0)`。所以只能等到运行时第一次调用时抓：

```cpp
void AMy_PointCollection::CacheOriginalOffsets()
{
    if (OriginalOffsets.Num() == ImmutablePts.Num()) return;   // 抓过就别覆盖，此时可能已被贴地改过

    const FTransform ActorTM = GetActorTransform();
    const FVector Pivot = IsValid(PT_0) ? PT_0->GetComponentLocation() : GetActorLocation();

    OriginalOffsets.Reset(ImmutablePts.Num());
    for (const TObjectPtr<USceneComponent>& Pt : ImmutablePts)
    {
        if (!IsValid(Pt))
        {
            OriginalOffsets.Add(FVector::ZeroVector);
            continue;
        }
        const FVector WorldDelta = Pt->GetComponentLocation() - Pivot;
        OriginalOffsets.Add(ActorTM.InverseTransformVectorNoScale(WorldDelta));
    }
}
```

#### 根组件陷阱：PT_0 的 `GetRelativeLocation()` 不是 (0,0,0)

一开始写的是直接读 `Pt->GetRelativeLocation()`，理由是「PT_1~PT_10 的父组件是 PT_0，读出来就是相对 PT_0 的偏移」。**这个理由对子组件成立，对 PT_0 本身不成立。**

结果就是 `Num Points = 9` 时只有 8 个点位正常，圆心那个飞到几千米外。打日志：

```
i=0 PT_0 offset=X=-2486.861 Y=289.154 Z=0.410
```

这明显是**世界坐标**，不是 `(0,0,0)`。

原因在 `USceneComponent::UpdateComponentToWorldWithParent`：当 `Parent == nullptr` 时，引擎**直接拿 RelativeLocation 当世界变换用**（根组件的变换就是 Actor 的变换）。所以根组件的 `GetRelativeLocation()` 返回的是它在关卡里的绝对位置。

> 推论：**`RelativeLocation` 的语义随「有没有父级」而变**。有父级时是相对父组件的局部坐标，没有父级时就是世界坐标。根组件永远拿不到"相对自己的 (0,0,0)"。

修法：不读 `RelativeLocation`，改成「相对 PT_0 的世界位移」再转回 Actor 局部空间：

```cpp
const FVector WorldDelta = Pt->GetComponentLocation() - Pivot;   // Pivot = PT_0 的世界位置
OriginalOffsets.Add(ActorTM.InverseTransformVectorNoScale(WorldDelta));
```

PT_0 自己算出来正好是 `(0,0,0)`，子组件的值与原逻辑完全一致。

> 早期还写过 `RotateVector(OriginalOffsets[i] - PivotOffset)`，因为误以为 `PivotOffset` 恒为零而删掉了。删是对的，但**理由错了** —— 圆心偏移必须处理，只是处理位置从「减一次常量」变成了「缓存时先对齐到 PT_0」。



### 74.5 射线贴地

```cpp
FHitResult Hit;
const bool bHit = GetWorld()->LineTraceSingleByProfile(
    Hit,
    Target + FVector(0.f, 0.f, TraceHeight),   // 上方 500 起
    Target - FVector(0.f, 0.f, TraceHeight),   // 下方 500 止
    FName("BlockAll"),
    QueryParams);

Pt->SetWorldLocation(bHit ? FVector(Target.X, Target.Y, Hit.ImpactPoint.Z) : Target);
if (bHit) Pt->SetWorldRotation(UKismetMathLibrary::MakeRotFromZ(Hit.ImpactNormal));
```

**为什么从上往下打**：起点抬高，射线先穿空气再碰地表，取到的是地表**最上面那一层**。从下往上会先打到物体底面。

**打空为什么必须单独处理**：`ImpactPoint` 会是 `(0,0,0)`，照抄教程不管它，点位会飞到世界原点。坑洞、悬崖边、地面比平面低超过 500 都会触发。

**`SetWorldRotation(MakeRotFromZ(ImpactNormal))` 干什么**：`MakeRotFromZ(v)` 造一个「本地 +Z 轴对准 v」的旋转，让组件**躺在坡上**而不是永远水平。Niagara 用组件朝向决定粒子喷射方向——不设的话粒子永远朝世界正上方，斜坡上会穿进地里。

`if (bHit)` 不能省：没命中时 `ImpactNormal` 是零向量，`MakeRotFromZ(零向量)` 内部 `GetSafeNormal()` 得到零，矩阵退化，转出来的 `FRotator` 可能带 NaN。NaN 旋转会往子组件传播、污染整个 Actor 变换。

**一个容易踩的前提**：这里设的旋转只有在 spawn Niagara 时传了 `Point->GetComponentRotation()` 才生效。写死 `FRotator::ZeroRotator` 的话上面白设。

### 74.6 `LineTraceSingleByProfile` vs `LineTraceSingleByChannel`

两个函数都是「从 A 到 B 打一条线」，差别只在第 4 个参数：

| | `ByChannel` | `ByProfile` |
|---|---|---|
| 第 4 参数 | 一个**通道**（`ECC_Visibility`…） | 一个**预设名**（`"BlockAll"`…） |
| 判断依据 | 只看对象对**这一个通道**的响应 | 看对象对**所有通道**的响应组合 |
| 典型用途 | 快速探测（鼠标指着谁） | 需要精确控制撞什么 |

**为什么贴地用 `BlockAll`**：有些美术资源为了不被鼠标选中，把 `Visibility` 通道设成 Ignore，但它物理上是实的。用 `ECC_Visibility` 会直接穿过去、打不到地面。`BlockAll` 只要是实心碰撞就停。

**顺带查出的老问题**（`My_AuraSummonAbility.cpp:36`，召唤小怪找落点）：

```cpp
GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility);   // 没传 QueryParams
```

1. 没传 `FCollisionQueryParams` → 射线可能先撞到玩家胶囊体，小怪生成在半空
2. `Hit.Location` 不如 `Hit.ImpactPoint` 准：`Location` 是「射线停在哪」（起点卡在物体里时等于起点），`ImpactPoint` 才是真正撞到表面的点
3. `Hit.bBlockingHit` 可以用更严的 `Hit.IsValidBlockingHit()`（额外检查命中法线是否与射线方向相反）

### 74.7 Billboard：让点位在视口里可见

`USceneComponent` 在视口里没有可点的图标，只能去组件树里选中再拖 gizmo。`UBillboardComponent`（蓝图里叫 `Billboard`）是一个**永远正对镜头**的图标面片，继承自 `USceneComponent`，所以所有接口都兼容。

**关键坑：Billboard 不赋 `Sprite` 就完全隐形。** `USpriteComponent::CreateSceneProxy()` 在 `Sprite == nullptr` 时直接返回空。所以「换个类型就能看见」是错的。

```cpp
static ConstructorHelpers::FObjectFinder<UTexture2D> PointSprite(
    TEXT("/Engine/EngineResources/DefaultTexture.DefaultTexture"));
...
Billboard->Sprite = PointSprite.Object;
Billboard->bHiddenInGame = true;
```

`bHiddenInGame = true` 必须有：有 Sprite 又没勾这个的话，**打包后游戏里会飘着 11 个棋盘格**。这个开关不影响编辑器视口。

BP 里设的 `Sprite` 会覆盖构造函数里的默认值，想换成自己的小圆点直接在 Details 面板改。

### 74.8 点位怎么摆

三个约束：

| 约束 | 原因 |
|---|---|
| 相邻距离 = 200 | 特效不重叠、不挤成一坨 |
| 左右上下对称 | 不对称看起来像随机撒点，`YawOverride` 一转就明显歪 |
| 编号按离圆心由近到远 | 等级低只用前几个（靠中心），等级高才铺到外圈 |

**3×3 方格**最省事（相邻距离全是 200，不用算三角函数）：

| 编号 | X | Y | 方位 |
|---|---|---|---|
| `PT_0` | 0 | 0 | 圆心（必须是它，是 Root） |
| `PT_1` / `PT_2` | 0 | ±200 | 上 / 下 |
| `PT_3` / `PT_4` | ±200 | 0 | 右 / 左 |
| `PT_5` ~ `PT_8` | ±200 | ±200 | 四个角 |
| `PT_9` / `PT_10` | ±400 | 0 | 外扩（可选） |

**Z 一律填 0**：贴地由射线决定，手摆 Z 会被完全覆盖。

**圆半径约束**：Decal 半径 ≈ `DecalSize.Y`。四个角到圆心是 `200×√2 ≈ 283`，外扩两点是 400。

- 半径 ≥ 400 → 11 个点全用
- 半径 ~300 → 只用前 9 个（`FMath::Clamp` 会自动截断，`NumPoints` 传超也只用 9 个）
- 半径 < 290 → 间距缩到 150，表里所有数乘 0.75

**`PT_0` 不能动**：它是 Root，也是图案圆心。所有点都是「圆心 + 偏移」算出来的，它必须在原点。

### 74.9 一条通用经验：`BlueprintPure` 不要放进循环

纯节点不是「算一次缓存起来」，而是**在被消费的每一处展开一次**。`For Each Loop` 本身是宏，会读数组 `1+N` 次（长度一次 + 每轮一次 `Array Get`）。

所以纯节点如果连在循环体里，`1+N` 次消费就是 `1+N` 次求值。对 `GetGroundPoints` 这种带射线的函数，不只是性能问题——**它会改组件 transform，重算 N 次就转 N 次**，图案直接错乱。

两种解法：

1. **函数标 `BlueprintCallable` 不标 `BlueprintPure`**（有副作用就该这样，带执行引脚，逼你显式调一次）
2. 保持 Pure，但在蓝图里先 `SET 变量 = 函数(...)`，循环里读变量

判据：**纯节点求值次数 = 它的输出被消费的次数。**



### 74.10 逐个生成点位：`For Each Loop` 里放 `Delay` 为什么一定失败

需求：法阵的 9 个点位不要一瞬间全出，而是一个一个慢慢出现。

最直觉的写法是 `For Each Loop` + 每轮 `Delay`。**这条路一定失败**，而且失败方式很反直觉。

#### 现象：三个互相矛盾的观察

| 接法 | 观察到的结果 |
|---|---|
| 循环体 = `Draw Sphere` → `Delay`（`Completed` 空着） | 9 个球**同一帧全部出现**，`Delay` 完全没起间隔作用 |
| 循环体 = `Draw Sphere` → `Delay` → `Print`，且 `Completed` 接 `End Ability` | `Print` **一次都不打** |
| 同上，但把 `Completed` 后的 `End Ability` 断开 | `Print` 打 **1 次**（不是 9 次），球仍然同帧全出 |

三条看起来互相矛盾：既然循环跑了 9 轮（球有 9 个），为什么 `Delay` 后面的东西只执行 1 次甚至 0 次？

#### 原因一：`Delay` 不阻塞任何东西

`Delay` 是 **latent 节点**。它的实现只是往 `FLatentActionManager` 里注册一个定时器，**然后立刻返回**。

它挂起的是 `Completed` 引脚后面那条链，**不是调用它的循环**。`For Each Loop` 是宏，展开后 `LoopBody` 的下一句就是 `Index++` 和下一轮判断，所以「本轮结束」的信号照常送达 —— 9 轮全在 frame 0 跑完。

> **判据：`Delay` 之前每轮都跑，`Delay` 之后是「挂起链」，只恢复一次。**

#### 原因二：`Delay` 会判重

`UKismetSystemLibrary::Delay` 的实现：

```cpp
if (LatentActionManager.FindExistingAction<FDelayAction>(LatentInfo.CallbackTarget, LatentInfo.UUID) == nullptr)
{
    LatentActionManager.AddNewAction(LatentInfo.CallbackTarget, LatentInfo.UUID, new FDelayAction(Duration, LatentInfo));
}
```

判重的键来自 `FLatentActionInfo`：

| 字段 | 含义 | 9 轮之间 |
|---|---|---|
| `CallbackTarget` | 这条延迟挂在哪个对象上 | 同一个 Ability 实例 → **相同** |
| `UUID` | 编译期给这个节点生成的固定编号 | 同一个节点 → **相同** |
| `Linkage` | 恢复执行时跳转的代码偏移 | 同一个节点 → **相同** |

所以第 1 轮注册成功，第 2~9 轮全部 `return`。**9 次调用只留下 1 个定时器**，1 秒后只恢复 1 次 —— 这就是 `Print` 只打 1 次的原因。

同理可以推出一条：**在 `For Each Loop` 里复制 9 个不同的 `Delay` 节点也没用**，它们会有 9 个不同 `UUID`，但时长都是 `Time`，1 秒后同时到期、同时恢复，依旧不串行。

#### 原因三：`End Ability` 在 frame 0 就结束了技能

第二条观察里 `Print` 一次都不打，跟 `Delay` 无关，是这条链造成的：

```
For Each Loop (Completed) → Hide Magic Circle → Delay 0.2 → End Ability
```

`For Each Loop` 是同步的，`Completed` 在 **frame 0** 就触发，技能当场结束。技能一结束，所有挂起的 latent 链跟着一起没了 —— 1 秒后什么都没有恢复。

**这是独立的 bug，就算生成逻辑改对了也必须修。`End Ability` 必须挂在「最后一个点位生成完」之后。**

#### 正确写法一：自定义事件递归（其实不是递归）

把循环拆掉，让事件自己调自己：

```
【施法入口】
    Get Ground Points(...) → Set Points      ← 只调一次，它有副作用
    Set PointIndex = 0
    → 调用 SpawnNextPoint

【Custom Event: SpawnNextPoint】
    Branch: PointIndex < Points.Length
      ├ True:
      │    Points[PointIndex] → Get World Location / Rotation
      │      → Spawn System at Location
      │    Set PointIndex = PointIndex + 1
      │    Delay(0.2).Completed → 调用 SpawnNextPoint   ★ 连 Call 节点
      │
      └ False:
           Hide Magic Circle → Delay(0.2) → End Ability  ★ 收尾在这里
```

**它不会爆栈。** 第一次调用在 `Delay` 处就返回了，栈已经清空；0.2 秒后的第二次调用是定时器发起的**全新调用**，不是嵌套。栈深度永远只有 1。严格说这叫**续延（continuation）**，不是递归。

（如果去掉 `Delay` 让它直接调自己，那才是真递归，9 层栈，而且 `Branch` 写错就是无限递归。）

两种执行形态的差别：

| 维度 | `For Each Loop` | 自定义事件递归 |
|---|---|---|
| 调用次数 | **1 次**调用里循环 N 轮 | **N 次**独立调用 |
| 发生在哪 | 全部挤在**同一帧** | 分散在 **N 个帧** |
| 栈深度 | 1 | 1（每次都返回了） |
| 循环变量 | 宏内部临时变量，只活这一帧 | 必须自己定义**成员变量** |
| 放 `Delay` | 注册定时器后立刻返回，循环照跑 | 注册定时器后整个事件返回，链断开 |
| `Delay` 判重 | N 次撞同一 `UUID` → 只剩 1 个 | 跨帧，上次记录已消费 → 不命中 |
| 能否逐个生成 | **永远不能** | 能 |

#### 正确写法二：`Set Timer by Event`

教程用的这个。它比递归版更简洁 —— **不需要递归结构，定时器自己循环**。

三个成员变量：

| 变量 | 类型 |
|---|---|
| `Points` | Scene Component → Array |
| `PointIndex` | Integer |
| `SpawnTimerHandle` | Timer Handle |

```
【施法入口】
    Points = Get Ground Points(...)
    Set PointIndex = 0
    Set SpawnTimerHandle = Set Timer by Event
        Event               = SpawnNextPoint
        Time                = Shard Spawn Delta Time
        Looping             = ✓
        Initial Start Delay = 0

【Custom Event: SpawnNextPoint】
    Branch: PointIndex < Points.Length
      ├ True  → 生成特效 + PointIndex++
      └ False → Clear and Invalidate Timer by Handle(SpawnTimerHandle)
                → Hide Magic Circle → Delay 0.2 → End Ability
```

四个要点：

1. **`Looping = true` 的定时器永远不会自己停**，`False` 分支必须 `Clear`，否则每 `Time` 秒空转、Actor 销毁后报 `Accessed None`。
2. 绑定的 Custom Event **不能有输入参数**（`FTimerDynamicDelegate` 是无参签名）。
3. `Set Timer by Event` **不判重**。`K2_SetTimerDelegate` 内部是 `FTimerHandle Handle; Handle = SetTimer(...); return Handle;` —— 局部句柄，每次调用都新建。所以它在 `For Each Loop` 里调 9 次会**真的产生 9 个定时器**，但都同时到期，仍然不串行。
4. 技能可能被打断时，`EndAbility` 里也要 `Clear` 一次。

#### `Initial Start Delay` 是「加」在 `Time` 上的偏移

本节最容易搞错的地方。实测三个数据点：

| `Time` | `Initial Start Delay` | 首次触发 | 验证 |
|---|---|---|---|
| `0.2` | `-0.2` | `0.2 + (-0.2) = 0` | 立刻 ✓ |
| `1.0` | `-1.0` | `1.0 + (-1.0) = 0` | 立刻 ✓ |
| `1.0` | `0.5` | `1.0 + 0.5 = **1.5**` | **1.5s** ✓ |

公式：

> **首次触发时刻 = `Time` + `Initial Start Delay`**（负数结果按 0 处理，即立刻）

所以网上流传的「把 `Initial Start Delay` 改成 `-0.2` 就能让第一个点位立刻出现」是**只在 `Time = 0.2` 时成立的巧合**。`-0.2` 不是魔数，**`-Time` 才是**。把 `Time` 改成 `1.0` 却忘了改 `Initial Start Delay`，`-0.2` 就变成 0.8 秒延迟，而且很难查 —— 数字看起来还是那个 `-0.2`。

**推荐写法：施法入口手动调一次 `SpawnNextPoint`，`Initial Start Delay` 留 `0`。** 这样 `Time` 以后怎么改都不影响第一个点位的时机。（注意此时 `Initial Start Delay` 必须是 `0` 而不是负数，否则第 2 个点位也会立刻出，一次出两个。）

要让取负自动跟随 `Time`，就用 `变量 × (-1)` 而不是硬填 `-0.2`；别用 `0 - X`，因为 `Subtract` 的 `A`/`B` 接反了就是原值，容易错。

另一个高级引脚 `Initial Start Delay Variance` 是给首次延迟加 `±Variance` 的随机抖动，用来让多个同类定时器错开节奏（避免同一帧集中到期造成周期性卡顿）。它**只作用于第一次**，不影响 `Time`。单个法阵留 `0.0` 就行；设太大还可能把首次延迟顶成负数。

#### 三句记忆锚点

1. **循环里放 `Delay`，等于没放。**
2. **`Delay` 之前每轮都跑，`Delay` 之后只跑一次。**
3. **要串行，就让每一轮成为一次独立的事件调用。**

---



### 74.11 GameplayCue 使用手册：五种类型、`Add` vs `Execute`、以及「特效为什么晚了半拍」

74.10 把点位从 `For Each Loop` 改成 `Set Timer by Event` 之后，冒出一个新问题：点位特效的 `Print String` 在日志里**永远是 `Server` 排在 `Client 1` 前面**。这一节把 Cue 的整条链路一次性讲透。

#### 现象：日志里 `Server` 排在 `Client 1` 前面

```
LogBlueprintUserMessages: [Default__My_GC_ArcaneShards_C] Server: Hello
LogBlueprintUserMessages: [Default__My_GC_ArcaneShards_C] Client 1: Hello
```

预期是客户端先播（零延迟），实际是服务器先播、客户端半 RTT 后才播。而且**客户端只播了一次**——不是双播。

先记牢两个事实：

1. **`LogBlueprintUserMessages` 是严格时序，从上往下就是发生顺序。** 「新的在上面」只适用于屏幕浮层：`UEngine::AddOnScreenDebugMessage` 在 `bNewerOnTop = true` 时把新消息 append 到 `PriorityScreenMessages` 尾部，而绘制循环（`UnrealEngine.cpp:11898`）是 `for (PrioIndex = Num()-1; PrioIndex >= 0; PrioIndex--)` **倒序遍历**、`YPos` 递增，所以尾部（最新）画在最上面。**两件事别混。**
2. 只有一行 `Client 1` 且排在 `Server` 之后 ⇒ 客户端**本地一次都没播**，那一行是收到服务器多播才播的。

#### 结论先行：`Set Timer by Event` 把 Cue 推出了预测窗口

`FScopedPredictionWindow` 是 **RAII 对象**，析构就还原 key（`GameplayPrediction.cpp:295-316`）：

```cpp
FScopedPredictionWindow::~FScopedPredictionWindow()
{
    if (ClearScopedPredictionKey)
    {
        OwnerPtr->ScopedPredictionKey = RestoreKey;   // 出作用域即还原，通常是 0
    }
}
```

`AbilityTask_WaitInputPress::OnPressCallback` 的窗口只包住 `OnPress.Broadcast` 这一次同步调用（`AbilityTask_WaitInputPress.cpp:28-45`）。`Set Timer by Event` 只是**注册**定时器就返回了，`Broadcast` 一返回窗口立刻关闭。等下一帧 `SpawnNextPoint` 真正执行时，`ASC->ScopedPredictionKey` 已经是 0。

**通用规则：**

> **预测 key 只在「开窗的那次同步调用栈」里活着。**
> 中间只要跨帧（`Set Timer` / `Delay` / Montage 回调 / `WaitGameplayEvent`），key 就归零。

注意：即使 `Initial Start Delay = -Time` 让第一发"立刻"触发，`SetTimer` 仍然是注册、触发在下一个 tick，照样在窗口外。**连第一个点位也没有本地预测。**

#### 五种 Cue 类的血缘关系

| 类 | 父类 | 实例 | Spawn 到世界 |
|---|---|---|---|
| `GameplayCueNotify_Static` | `UObject` | **CDO 单例** | ❌ |
| `GameplayCueNotify_Burst` | `GameplayCueNotify_Static` | CDO 单例 | ❌ |
| `AGameplayCueNotify_Actor` | `AActor` | 每次事件一个 | ✅ |
| `GameplayCueNotify_Looping` | `AGameplayCueNotify_Actor` | 每次事件一个 | ✅ |
| `GameplayCueNotify_BurstLatent` | `AGameplayCueNotify_Actor` | 每次事件一个 | ✅ |

`Static` / `Burst` **没有实例**，`GameplayCueManager` 用的是 `Blueprint->GeneratedClass->ClassDefaultObject`——所以**全场只有一个**，不能存状态、不能 `Delay`、不能 Timeline。`Burst` 的头注释原话：

> *"Since it is not instanced, it cannot do latent actions such as delays and time lines."*

`Looping` 和 `BurstLatent` 都是 `notplaceable`，只能被 `GameplayCueManager` Spawn。

#### 基类四个事件全是空实现

`GameplayCueNotify_Static.cpp:102-120`：

```cpp
bool UGameplayCueNotify_Static::OnExecute_Implementation(...)   const { return false; }
bool UGameplayCueNotify_Static::OnActive_Implementation(...)    const { return false; }
bool UGameplayCueNotify_Static::WhileActive_Implementation(...) const { return false; }
bool UGameplayCueNotify_Static::OnRemove_Implementation(...)    const { return false; }
```

`GameplayCueNotify_Burst` **只 override 了 `OnExecute_Implementation`**（`GameplayCueNotify_Burst.cpp:15`）。

⇒ **用 `Add` 触发一个 `Burst` cue = 什么都不播。** 这不是配置问题，是基类空实现。

事件分发在 `HandleGameplayCue` 里，两种类完全一样（`GameplayCueNotify_Static.cpp:65-96` / `GameplayCueNotify_Actor.cpp:186-276`）：

| 事件 | 调哪个函数 |
|---|---|
| `OnActive` | `OnActive()` |
| `WhileActive` | `WhileActive()` |
| `Executed` | `OnExecute()` |
| `Removed` | `OnRemove()` |

#### `Add` 与 `Execute` 在源码里分叉的地方

| | `Execute` | `Add` |
|---|---|---|
| ASC 入口 | `ExecuteGameplayCue`（`AbilitySystemComponent.cpp:1277`） | `AddGameplayCue` → `AddGameplayCue_Internal`（`:1310`） |
| 进 `ActiveGameplayCues` 数组 | ❌ | ✅ |
| 需要 `Remove` | ❌ | ✅ **必须** |
| 客户端本地播的条件 | `PredictionKey.IsLocalClientKey()` | 同一个 |
| 广播 RPC | `NetMulticast_InvokeGameplayCueExecuted_WithParams` | `NetMulticast_InvokeGameplayCueAdded_WithParams` |

`Execute` 走 `InvokeGameplayCueExecuted_WithParams`（`GameplayCueManager.cpp:1353`）→ `AddPendingCueExecuteInternal`（`:1368`）→ 若不在 SendContext 里就立刻 `FlushPendingCues`。**全程不碰 `ActiveGameplayCues`**，所以没有"移除"这回事。

`Removed` **没有多播 RPC**（源码注释：*"Don't need to multicast broadcast this, ActiveGameplayCues replication handles it"*），数组复制是唯一的移除通道 ⇒ 服务器不 `Remove`，客户端就永久残留。

#### 铁律：`Execute` = 瞬时，`Add` = 持续

> **判断标准只有一条：这个效果有没有「持续期」？**

| 需求 | 用哪个 | Cue 类 | 要 Remove |
|---|---|---|---|
| 播一次（爆炸、命中、抬手、点位光圈） | `Execute` | `Burst` | 不需要 |
| 持续挂载（护盾、燃烧、减速光环） | `Add` | `Looping` | **必须** |
| 有开始/持续/结束三段 | `Add` + `Remove` | `Looping` | **必须** |
| 一次性但要延迟几帧 | `Execute` | `BurstLatent` | 需自己 End |

#### 三个一定不要

**① 不要用 `Add` 触发 `Static` / `Burst`**

`OnActive` 是空实现 → 什么都没播；但 tag 已经进了 `ActiveGameplayCues`，还得再 `Remove` 一遍。白干 + 残留。

**② 不要用 `Execute` 触发需要持续的效果**

`Execute` 不进数组 → 没有 `Remove` 的机会 → Actor cue 永久残留，Static cue 根本挂不住。

**③ 不要在客户端调用 `...On Actor` 变体**

`GameplayCueFunctionLibrary.cpp:25-47`：

```cpp
if (Target->GetLocalRole() == ROLE_Authority)
{
    ASC->ExecuteGameplayCue(GameplayCueTag, Parameters);
}
```

客户端调用 = **静默无操作**。而且它绕过了 `K2_AddGameplayCue`，`Remove on Ability End` 也管不到。

#### 坑：Actor cue 用 `Execute` 触发不会自动销毁

`bAutoDestroyOnRemove` **只在 `Removed` 分支生效**（`GameplayCueNotify_Actor.cpp:249-264`）。`Executed` 分支只有两行：

```cpp
case EGameplayCueEvent::Executed:
    OnExecute(MyTarget, Parameters);
    break;                                    // ← 没有任何销毁逻辑
```

⇒ 用 `Execute` 触发 `AGameplayCueNotify_Actor`，必须在 `OnExecute` 末尾手动调 **`End (Recycle) GameplayCue`**（`K2_EndGameplayCue`，`GameplayCueNotify_Actor.h:58`，`BlueprintCallable`），否则那个 actor 会一直留在世界里。

**这就是「一次性效果优先用 `Burst` 而不是 `Actor`」的真正原因。**

#### 预测 key 的生死：四种组合对照表

客户端本地播不播，看 `FlushPendingCues`（`GameplayCueManager.cpp:1414-1450`）：

```cpp
bool bHasAuthority       = PendingCue.OwningComponent->IsOwnerActorAuthoritative();
bool bLocalPredictionKey = PendingCue.PredictionKey.IsLocalClientKey();

if (bHasAuthority)            { RepInterface->Call_InvokeGameplayCueExecuted_WithParams(...); }
else if (bLocalPredictionKey) { InvokeGameplayCueEvent(Executed); }      // ← 没有 else！
```

客户端收到多播后跳不跳过，看 `NetMulticast_InvokeGameplayCueExecuted_WithParams_Implementation`（`AbilitySystemComponent.cpp:1441-1447`）：

```cpp
if (IsOwnerActorAuthoritative() || PredictionKey.IsLocalClientKey() == false)
{
    InvokeGameplayCueEvent(GameplayCueTag, EGameplayCueEvent::Executed, GameplayCueParameters);
}
```

注意它**不是「比对是不是我那个 key」，而是「只要这个 key 是有效的 local client key 就跳过」**。而 `FPredictionKey::NetSerialize` 只把 key 发给发起连接的那个客户端，别的客户端收到的都是 0。

| 客户端本地播了吗 | 多播带来的 key | 客户端跳过？ | 客户端总次数 | 现象 |
|---|---|---|---|---|
| 播了（有 key） | 有效（它自己的） | 跳过 | **1** | 零延迟 ✅ 理想格 |
| 播了（有 key） | **0**（服务器没 key） | 不跳过 | **2** | **双播** ❌ |
| 没播（key=0） | **0** | 不跳过 | **1** | 半 RTT ✅ 可接受 |
| 没播（key=0） | 有效 | 跳过 | **0** | **一次都不播** ❌ |

`IsLocalClientKey()` 的定义（`GameplayPrediction.h:351-354`）：

```cpp
bool IsLocalClientKey() const { return Current > 0 && !bIsServerInitiated; }
```

**双播的充要条件是两端 key 不对称**（客户端有、服务器没有），不是「窗口内/外」这种模糊说法。57.10 那张表里的「`To Owner` + 窗口外 → 2 次」应改用这张。

第四格（0 次）是最隐蔽的坑：客户端把 key 同步给了服务器、但自己的 cue 是异步执行的，就会出现"服务器带有效 key 多播回来、客户端以为是自己播过的于是跳过"。

#### 怎么判断客户端有没有 key

`ASC->ScopedPredictionKey` 是 public 成员（`AbilitySystemComponent.h:252`），但**没有 `UPROPERTY`，蓝图完全读不到**。三个间接判据：

**判据 1：看日志顺序**

| 日志 | 含义 |
|---|---|
| `Client` 在 `Server` 之前 | 有 key，两端对齐 → 零延迟 |
| `Client` 在 `Server` 之后，只有 1 行 | 没 key → 半 RTT |
| `Client` 出现 2 行 | 有 key 但服务器没 key → 双播 |

**判据 2：结构判据（不用跑）**

> 从 cue 节点往上走，**中间只要跨了帧，客户端就一定没 key。**

跨帧节点：`Set Timer by Event` / `Delay` / `Retriggerable Delay` / `Play Montage and Wait` 之后的回调 / `Wait Gameplay Event` / `Wait Delay` / 任何被 Timer 或事件触发的 Custom Event。

不跨帧、key 还活着的 **6 个任务白名单**（`Private/Abilities/Tasks/` 下同时含 `FScopedPredictionWindow` 和 `ServerSetReplicatedEvent`）：

`WaitInputPress` / `WaitInputRelease` / `WaitTargetData` / `WaitConfirmCancel` / `WaitCancel` / `NetworkSyncPoint`

**判据 3：时间戳**

在 `Execute` 前后各打一个 `Print String`，拼上 `Get Game Time in Seconds`。客户端两行与 `Server` 行差 ~半个 RTT（30–80ms）就是没 key。

如果确实需要读 key 值，可以在 `My_AuraAbilitySystemLibrary` 里加一个 `BlueprintPure`，读 `ASC->ScopedPredictionKey.IsLocalClientKey()`——**它和 `FlushPendingCues` 用的是同一个判据**，口径完全一致。

#### 技能侧四个节点的选择

| 节点 | 作用目标 | 自动清理 | 场景 |
|---|---|---|---|
| `Execute GameplayCue With Params`（`K2_ExecuteGameplayCueWithParams`，`GameplayAbility.cpp:1462`） | 技能 owner 的 ASC | 不需要 | 一次性表现，**最常用** |
| `Add GameplayCue`（勾 `Remove on Ability End`） | 同上 | ✅ | 持续表现 |
| `Add GameplayCue`（不勾） | 同上 | ❌ 自己 `Remove` | 跨技能存在 |
| `Execute / Add GameplayCue On Actor` | 任意 actor | — | **只能服务器调** |

`K2_ExecuteGameplayCueWithParams` 本身**不开窗、无门禁**，只是转发给 `ASC->ExecuteGameplayCue`：

```cpp
void UGameplayAbility::K2_ExecuteGameplayCueWithParams(FGameplayTag GameplayCueTag, const FGameplayCueParameters& GameplayCueParameters)
{
	check(CurrentActorInfo);
	const_cast<FGameplayCueParameters&>(GameplayCueParameters).AbilityLevel = GetAbilityLevel();

	UAbilitySystemComponent* const AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo_Checked();
	AbilitySystemComponent->ExecuteGameplayCue(GameplayCueTag, GameplayCueParameters);
}
```

所以「它到底有没有预测」完全取决于**它被放在哪个同步栈里**，跟节点本身无关。

#### 异步 Cue 的三种处理

| 方案 | 做法 | 代价 |
|---|---|---|
| A. 接受半 RTT | 不改 | 特效晚 50–100ms |
| B. 客户端直接播（推荐） | 定时器回调里判 `Is Locally Controlled`，客户端 `Spawn System At Location` 直接播 Niagara，不走 cue | 零延迟；表现归表现，逻辑归逻辑 |
| C. 改 `Add` | 不推荐 | 同样受 key 限制，还多出 `Remove` 负担 |

纯表现（光圈、拖尾、音效）和逻辑（命中、伤害）本来就该拆开——这正是 GameplayCue 设计的本意。

#### 七句记忆锚点

1. **`Execute` = 瞬时，`Add` = 持续。有持续期才 `Add`，`Add` 就一定要 `Remove`。**
2. **`Burst` / `Static` 只能用 `Execute`，用 `Add` 等于什么都不播。**
3. **`On Actor` 后缀 = 只能服务器调，客户端调用是静默空操作。**
4. **Actor cue 用 `Execute` 触发不会自动销毁，要手动 `End (Recycle) GameplayCue`。**
5. **预测 key 只在「开窗的同步调用栈」里活着，跨帧即归零。**
6. **key 归零 → 退化成半 RTT（0 本地 + 1 多播），不是双播；双播要两端 key 不对称。**
7. **日志从上往下就是时间顺序；只有屏幕浮层才是「新的在上」。**

---

第七十四章的 C++ 改动（法阵点位收集器）：

| 文件 / 位置 | 改动 | 对应章节 |
|---|---|---|
| `My_AbilityActor/My_PointCollection.h:6` | 新增 `#include "Components/BillboardComponent.h"` | 74.7 |
| `My_AbilityActor/My_PointCollection.h:41-71` | `PT_0` ~ `PT_10` 类型 `TObjectPtr<USceneComponent>` → `TObjectPtr<UBillboardComponent>` | 74.7 |
| `My_AbilityActor/My_PointCollection.h:79` | 新增 `ImmutablePts`（`TArray<TObjectPtr<USceneComponent>>`，故意用基类） | 74.2 |
| `My_AbilityActor/My_PointCollection.h:86` | 新增 `OriginalOffsets`（`TArray<FVector>`，手摆偏移快照） | 74.4 |
| `My_AbilityActor/My_PointCollection.h:90-94` | 新增 `TraceHeight = 500` / `LivePlayerSearchRadius = 1500`（`EditDefaultsOnly`） | 74.5 |
| `My_AbilityActor/My_PointCollection.cpp:20` | `ConstructorHelpers` 加载 `/Engine/EngineResources/DefaultTexture` 作占位 Sprite | 74.7 |
| `My_AbilityActor/My_PointCollection.cpp:27-69` | 11 个 `CreateDefaultSubobject<UBillboardComponent>`，每建一个 `ImmutablePts.Add` | 74.2 |
| `My_AbilityActor/My_PointCollection.cpp:73-79` | 末尾循环统一设 `Sprite` + `bHiddenInGame = true` | 74.7 |
| `My_AbilityActor/My_PointCollection.cpp:82` | 新增 `CacheOriginalOffsets`：抓「相对 PT_0 的世界位移」再转局部（**不能**直接读 `GetRelativeLocation()`，根组件读出来是世界坐标） | 74.4 |
| `My_AbilityActor/My_PointCollection.cpp:94` | 新增 `GetGroundPoints` 实现（`BlueprintCallable`，非 Pure） | 74.3 / 74.4 |
| `My_AbilityActor/My_PointCollection.cpp:102` | `GetLivePlayersWithRadius` 与 `QueryParams` 提到循环外 | 74.3② |
| `My_AbilityActor/My_PointCollection.cpp:138` | `LineTraceSingleByProfile("BlockAll")`，`bHit` 判断后才用 `ImpactPoint` | 74.5 / 74.6 |
| `My_AbilityActor/My_PointCollection.cpp:151` | `SetWorldRotation(MakeRotFromZ(ImpactNormal))` 让点位躺坡上 | 74.5 |

**用自己库不用教程库**：`UMy_AuraAbilitySystemLibrary::GetLivePlayersWithRadius`
（注意是 **With**Radius，不是教程的 **Within**Radius），声明在
`My_AuraAbilitySystemLibrary.h:108`，实现在 `Private/MY_AbilitySystem/My_AuraAbilitySystemLibrary.cpp:334`。
它**不会先清空出参**（只 `Add`），所以必须传全新局部数组。

编码校验：两文件均 `BOM: efbbbf` / 纯 CRLF ✓（**未编译**，由用户在 UE 内验证）

BP 侧：`My_BP_PointCollection` 按 74.8 摆 11 个点位（Z 全 0）；`My_GA_ArcaneShards`
按 74.10 用 `Set Timer by Event` 逐点生成（**不再**用 `For Each Loop` + `Delay`），
`GetGroundPoints` 只调一次存成员变量，spawn Niagara 时传 `GetComponentRotation()`。


## 七十五、自定义碰撞通道：从「圆环抖」到「只打地面」的射线（★）

### 75.1 起因：圆环在敌人身上抖

`My_BP_MagicCircle` 的位置完全由 `CursorHit.ImpactPoint` 驱动。

鼠标扫过敌人时，`GetHitResultUnderCursor(ECC_Visibility)` 打到的是**胶囊表面**（Z ≈ 88~176），
而不是地面（Z ≈ 0）。命中点沿胶囊滑动，圆环就被顶到半空乱窜。

```
鼠标在地面   → ImpactPoint.Z ≈ 0       圆环贴地 ✅
鼠标扫到敌人 → ImpactPoint.Z ≈ 88~176  圆环跳上去 ❌
```

**不是计算错了，是射线打到了不该打的东西。**

### 75.2 教程方案：圆环存在时换通道

`AuraPlayerController.cpp:123`：

```cpp
const ECollisionChannel TraceChannel = IsValid(MagicCircle) ? ECC_ExcludePlayers : ECC_Visibility;
GetHitResultUnderCursor(TraceChannel, false, CursorHit);
```

思路：换一条「角色忽略、地面 Block」的通道，射线穿人打地。

前提：**角色必须对该通道设 Ignore**。ini 里 `DefaultResponse=ECR_Block` 意味着默认全 Block，
不显式设 Ignore 就等于没换通道。

### 75.3 Object Channel vs Trace Channel

ini 里 6 个自定义 channel 全是 `bTraceType=False`，即 **Object Channel（物体类型）**，不是 Trace Channel。

UE 从 4.x 起把 Object 和 Trace 的编号放进同一个 `ECC_GameTraceChannelN` 池子共用，
靠 `bTraceType` 区分归属。**所以 `GameTraceChannel` 这个名字有误导性。**

| 用途 | 需要什么 |
|---|---|
| `SetCollisionObjectType` | Object Channel ✅ |
| `SetCollisionResponseToChannel` | 任意 channel ✅ |
| `FCollisionObjectQueryParams` | Object Channel ✅ |
| `LineTraceSingleByChannel` 的 TraceChannel 参数 | 名义上 Trace Channel，**Object Channel 也能用** |

**编号规则**：`ECC_GameTraceChannelN` 的 N = 在 Project Settings > Collision 里从上往下排第几个。
删中间一条或拖动排序 → 后面全部前移，C++ 宏静默指错（不崩不报错）。
规矩：**只往末尾追加，永远别删中间用过的。**



### 75.4 ★ 坑一：InvisibleWall 只对 Visibility 开绿灯

换通道后圆环**完全不显示**了。打日志才看到：

```
[圆环] hit=1 actor=BlockingVolume_2 impact=(-3337, -19, 904)
```

`impact.Z = 904` —— 射线被关卡里的 `BlockingVolume` 挡住，圆环被送到半空。

根因在 `DefaultEngine.ini:97`：

```ini
+Profiles=(Name="InvisibleWall",...,CustomResponses=((Channel="Visibility",Response=ECR_Ignore)),...)
```

`BlockingVolume` 用的是 `InvisibleWall` preset，它**只对 Visibility 显式 Ignore**，
其他通道一律走 `DefaultResponse = Block`。

| 通道 | 对 BlockingVolume | 结果 |
|---|---|---|
| `ECC_Visibility` | Ignore（preset 显式配的） | 穿过去打到地板 ✅ |
| `ECC_MyExcludePlayer` | Block（默认值） | 被挡住 ❌ |

`InvisibleWall` 是引擎内置 preset，ini 里 `bCanModify=False`，编辑器里改不了。
**要通道方案生效，必须手动把关卡里每个 BlockingVolume 的 Collision 改成对该通道 Ignore。**

> **教训**：换通道前先查关卡里有没有「对 Visibility 特意开绿灯」的碰撞体
> （`BlockingVolume` / `TriggerVolume` / 天空盒包围盒）。它们平时不挡 Visibility，
> 换通道后会突然变成墙。



### 75.5 ★ 坑二：蓝图继承的 BodyInstance 是整体快照

在父类 `MY_BP_EnemyBase` 的 Mesh 上把 `My_ExcludePlayer` 设成 Ignore，
子类 `BP_Goblin` / `My_BP_Demon_*` 打开还是 Block。

原因：`Collision` 整块是结构体 `BodyInstance`，包含 `CollisionEnabled`、`ObjectType`、
`CollisionResponses`（32 个通道）。**蓝图继承对结构体是「整体」的**——
子类只要动过其中任何一项，整个 `BodyInstance` 就被完整复制一份存进子类资产。
从那一刻起，父类再怎么改，子类都不看。

**判断方法**：子类里选中组件 → Details → Collision，属性行右边有**黄色回退箭头** = 被子类覆盖了。

**解法：`PostInitializeComponents` 运行时强制**

```cpp
void AEnemy_Characte::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// 蓝图子类可能把 BodyInstance 整体快照下来，构造函数对 CDO 的设置不会跟过来
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);
}
```

它在**蓝图序列化值加载完之后**执行，所以不管子类存了什么都会被改回来。

| 位置 | 作用 | 局限 |
|---|---|---|
| 构造函数 | 写进 CDO，蓝图继承时读到 | 子类快照过就失效 |
| `PostInitializeComponents` | 实例初始化后强制覆盖 | 无 |



### 75.6 ★ 坑三：一条射线不能干两件事

通道通了之后，圆环位置对了，但出现新问题：

- 圆环显示时，鼠标移到敌人身上**不高亮**了
- **光标也不隐藏**了

因为圆环存在时 `CursorHit` 走 `ECC_MyExcludePlayer`，角色 Ignore，射线穿过敌人打地面：

```
CursorHit.GetActor() = 地板
  → Cast<IMy_Enemy_Interface> 失败
    → ThisActor = nullptr
      → bOverEnemy = false
        → UpdateMouseCursor(false)  → 不隐藏
        → 不高亮
```

**一条射线同时服务「高亮判定」和「圆环定位」，两个需求方向相反，必然打架。**

**解法：拆成两条射线，各存各的**

```cpp
// .h
FHitResult CursorHit;         // 高亮 / 光标判定用：ECC_Visibility，能打到敌人
FHitResult MagicCircleHit;    // 圆环定位用：My_ExcludePlayer，穿过角色直接打地面
```

```cpp
// CursorTrace()：永远 Visibility，只服务高亮和光标
GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);

// UpdateMagicCircleLocation()：自己发一条，只服务圆环
if (!IsLocalController() || !IsValid(MagicCircle)) return;
GetHitResultUnderCursor(ECC_MyExcludePlayer, false, MagicCircleHit);
if (MagicCircleHit.bBlockingHit)
{
	MagicCircle->SetActorLocation(MagicCircleHit.ImpactPoint);
}
```

圆环不存在时提前 return，所以平时只有一条射线。

| 射线 | 通道 | 结果存到 | 用途 |
|---|---|---|---|
| `CursorTrace()` | `ECC_Visibility` | `CursorHit` | 高亮 + 光标显隐 |
| `UpdateMagicCircleLocation()` | `ECC_MyExcludePlayer` | `MagicCircleHit` | 圆环贴地位置 |

> 第 73 章里 `GetHitResultUnderCursor` 还在 `if/else` 的 else 分支里，
> 后来为了「施法期间圆环也要跟随鼠标」提到了外面，本章沿用提出来之后的版本。

### 75.7 排查方法：打 hit / actor / impact

这类问题光看「圆环没显示」会误判成 Spawn 失败。必须打三个字段：

```cpp
UE_LOG(LogTemp, Warning, TEXT("[圆环] hit=%d actor=%s impact=%s"),
       Hit.bBlockingHit ? 1 : 0,
       Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("None"),
       *Hit.ImpactPoint.ToString());
```

| 现象 | 结论 |
|---|---|
| `Spawned=0` | `MagicCircleClass` 没配，跟通道无关 |
| `hit=0, actor=None` | 射线打空，位置永远不更新 → 圆环停在 Spawn 原点 |
| `hit=1, actor=BlockingVolume, impact.Z=904` | 被不该挡的东西挡住了 |
| `hit=1, actor=Landscape` | 正常 |

**`impact.Z` 是最快的判断依据**：贴地应该在 0 附近，几百就是被顶到半空了。



### 75.8 改动汇总

| 文件 | 改动 |
|---|---|
| `Aura.h:16` | `#define ECC_MyExcludePlayer ECollisionChannel::ECC_GameTraceChannel6` |
| `Config/DefaultEngine.ini:126` | `+DefaultChannelResponses=(...,Name="My_ExcludePlayer")` |
| `My_Aura_Controller.h` | 新增 `FHitResult MagicCircleHit` |
| `My_Aura_Controller.cpp` `CursorTrace` | 固定 `ECC_Visibility` |
| `My_Aura_Controller.cpp` `UpdateMagicCircleLocation` | 改发 `ECC_MyExcludePlayer` 射线，写 `MagicCircleHit` |
| `Enemy_Characte.h` | 新增 `PostInitializeComponents` 声明 |
| `Enemy_Characte.cpp` | 构造函数 + `PostInitializeComponents` 各设一次 Ignore（Capsule + Mesh） |

**`Weapon` 不用设**：`AMyCharacter_Base` 构造函数里 `Weapon->SetCollisionEnabled(NoCollision)`，
死亡时变 `PhysicsOnly`，两者都不参与 Query，射线永远打不到它。

| CollisionEnabled | 参与射线 | 要不要设通道 |
|---|---|---|
| `NoCollision` | ❌ | 不用 |
| `PhysicsOnly` | ❌ | 不用 |
| `QueryOnly` | ✅ | 需要 |
| `QueryAndPhysics` | ✅ | 需要 |

**BP 侧**：`MY_BP_EnemyBase` / `My_BP_Aura` 的 Capsule + Mesh 对 `My_ExcludePlayer` 设 Ignore；
关卡里所有 `BlockingVolume` 也要设 Ignore（否则会挡住射线）。

## 七十六、技能描述系统：文案公式、Debuff 几率与多火球追踪点分离（★）



### 76.1 GetDescription 的三段式

所有技能描述都长一个样，套模板即可：

```cpp
FString UMy_Xxx::GetDescription(int32 Level)
{
	const int32 ScaledDamage = Damage.GetValueAtLevel(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT("<Title>技能名</>\n\n<Small>当前等级 </><Level>1</>\n..."), ManaCost, Cooldown, ScaledDamage);
	}
	return FString::Printf(TEXT("..."), Level, ManaCost, Cooldown, ScaledDamage);
}
```

三个数据源都在 `UMy_AuraGameplayAbilityBase` 里：

| 函数 | 返回 | 说明 |
|---|---|---|
| `Damage.GetValueAtLevel(Level)` | int32 | `FScalableFloat` 按等级查表 |
| `GetManaCost(Level)` | float | 返回**负数**（表示消耗），要套 `FMath::Abs` |
| `GetCooldown(Level)` | float | 直接可用 |

**为什么 1 级单独一个分支**：1 级要写死「发射 1 枚」，并额外加一句
`<Small>升级后...</>` 的成长提示；高等级是「发射 N 枚」。硬塞进一个分支反而更乱。

**`GetNextLevelDescription` 的入参是「下一级」**，不是当前级：

```cpp
// My_AuraAbilitySystemComponent.cpp:602
OutNextLevelDescription = AuraAbility->GetNextLevelDescription(Level + 1);
```

### 76.2 Printf 的两个坑

**① 百分号要写 `%%`**

```cpp
TEXT("...并有 </><Level>%.0f%%</><Default> 的几率...")   // 输出 20%
```

单个 `%` 会被当成格式符，后面的字符被吃掉，输出乱码。

**② 参数顺序必须和占位符一一对应**

一个描述里有 4~6 个占位符，顺序写错**不会报错**，只会安静地显示错数字。
写完一定要数：字符串里第几个 `%`，对应实参第几个。

**③ 富文本标签大小写**

样式表 `My_DT_RichTextStyle` 的行名是 `CoolDown`（大写 D）。`<Cooldown>` 也能用，
因为查表走 `FName` 比较、不区分大小写 —— 但**建议跟表里的写法保持一致**，省得以后排查。

### 76.3 描述是在 CDO 上调的（所以 EditDefaultsOnly 生效）

```cpp
// My_AuraAbilitySystemComponent.cpp:601  spec 已就位
OutDescription = AuraAbility->GetDescription(Level);   // AbilitySpec->Ability 就是该技能类的 CDO

// My_AuraAbilitySystemComponent.cpp:617  spec 还没复制过来的兜底
UMy_AuraGameplayAbilityBase* AbilityCDO = Info.AbilityClass->GetDefaultObject<UMy_AuraGameplayAbilityBase>();
OutDescription = AbilityCDO->GetDescription(Level);
```

两条路径都是 **CDO**。所以：

- C++ 里 `float DebuffChance = 20.f` 只是 **C++ CDO 的初值**
- 在蓝图 Class Defaults 改成 100，写进的是**蓝图 CDO**，运行时盖住 C++ 的 20
- 描述里读 `DebuffChance` 拿到的是 **100**，不是 20

| 情况 | 读到什么 |
|---|---|
| 蓝图 CDO 没覆盖过（Details 里有黄色回退箭头） | C++ 初值 20 |
| 蓝图 CDO 覆盖过（改成 100） | **100** |
| 改了 UPROPERTY 名字 | 回退到 C++ 初值（蓝图里存的值丢了） |

### 76.4 电击 / 奥术的数量算法

| 技能 | 数量规则 | 实现 |
|---|---|---|
| 电击 | 等级 N → 1 个主目标 + (N-1) 个连锁 | `FMath::Min(Level - 1, MaxNumShockTargets)` |
| 奥术碎片 | 等级 N → N 个点位 | 直接用 `Level` |

**文案和行为对不上时，先查被注释掉的临时改动**。
`My_AuraBeamSpell.cpp` 的 `StoreAdditionalTargets` 里就有一处：

```cpp
// int32 NumAdditionalTargets = FMath::Min(MaxNumShockTargets, GetAbilityLevel()-1);
int32 NumAdditionalTargets = 5;
```

描述按等级写、实际永远连锁 5 个 —— 测试时为了省事写死的，别忘了改回来。
本次已改回 `FMath::Min(MaxNumShockTargets, GetAbilityLevel()-1)`。

### 76.5 Debuff 几率：显示基础值 + 掷骰 off-by-one

**显示的是基础几率**，实际结算还要过抗性：

```cpp
// My_ExeCalc_Damage.cpp:130
EffectiveDebuffChance = SourceDebuffChance * (100.f - TargetDebuffResistance) / 100.f;
```

描述阶段不知道打谁（每个敌人抗性不同），所以只能写「基础几率」。
玩家看到 100%、实际 88.5%（敌人 11.5 抗性）—— 这是设计使然，不是 bug。

**off-by-one 是真 bug**：

```cpp
// 改前：填 100 实际只有 99%
FMath::RandRange(1, 100) < Ch     // 掷到 100 时，100 < 100 为假
// 改后：100 就是必中，0 就是永不触发
FMath::RandRange(0, 99) < Ch
```



### 76.6 多火球合并：把「同一个追踪点」拆成「各自一个」（★）

**现象**：火球技能近距离 5 颗散开，远距离合成一颗。

**根因**：追踪是「纯朝目标拉」，不是「限制转向速度」：

```cpp
// ProjectileMovementComponent.cpp:486
return (HomingTargetComponent->GetComponentLocation() - UpdatedComponent->GetComponentLocation())
       .GetSafeNormal() * HomingAccelerationMagnitude;
```

`HomingAccelerationMagnitude = 6500`、`MaxSpeed = 550`，比值 12 —— 60 帧下每帧方向掰 ~108，
速度总共才 550，**七八帧就对齐**。5 颗追同一个点，飞出约 300 单位就并成一条线。
远距离时前 15% 的路程合并、剩下 85% 全重叠，看着就是一颗。

| 飞行时间 | 已飞距离 | 偏离目标线 |
|---|---|---|
| 0 帧 | 0 | 60° |
| 8 帧 | 73 | 23° |
| 30 帧（0.5 秒） | 275 | 8° |

**为什么不能降加速度**：降下来扇形是撑住了，但初始朝上的分量也压不住，
火球变成高抛物线（实测 1000/2000 飞得太高）。
**加速度是压平轨迹用的，不能动。**

**解法**：每颗火球追**自己那个落点**。

```cpp
// 侧向轴：绕 UpVector 转出来的扇面，偏移方向落在水平面内、垂直于瞄准方向
const FVector AimDir = (ProjectileTargetLocation - SockLoc).GetSafeNormal();
const FVector LateralAxis = FVector::CrossProduct(FVector::UpVector, AimDir).GetSafeNormal();

// 每颗按自己在扇形里的偏角，把追踪点往侧面挪
const float YawOffset = FRotator::NormalizeAxis(Rot.Yaw - BaseRotation.Yaw);
const FVector HomingPoint = ProjectileTargetLocation
	+ LateralAxis * FMath::Sin(FMath::DegreesToRadians(YawOffset)) * HomingSpreadRadius;
```

三个变量各管一件事：

| 变量 | 是什么 | 单位 |
|---|---|---|
| `YawOffset` | 这颗球起飞时偏了几度 | 角度 |
| `LateralAxis` | 「偏左/偏右」在世界坐标里是哪边 | 单位向量 |
| `sin(YawOffset) × 80` | 落点偏离点击点多少 | 厘米 |

**`LateralAxis` 必须现算**：写死 `(0,1,0)` 只在朝 +X 瞄准时对。
朝 +Y 瞄时「右边」变成 `(-1,0,0)`。

**关键前提**：开了追踪之后，`YawOffset` 不再决定落点。
它只影响起飞那一下的方向，几十厘米后就被拽到目标线上。
**落点完全由 `HomingTargetComponent` 的坐标决定。**

### 76.7 为什么不能用「距离 × sin」

`YawOffset` 是在**施法者**那里量的角度，不是点击点那里量的。
同一个 60°，从 500 单位外和 2000 单位外看，落到地面的横向距离差好几倍：

| 点击距离 | 直线飞行的横向偏移 = 距离 × tan(60°) |
|---|---|
| 500 | 866（8.7 米） |
| 1000 | 1732（17 米） |
| 2000 | 3464（35 米） |

点到 20 米外，边上那颗要落在 35 米开外，战场都不够大。

固定半径的写法：

| 点击距离 | 横向偏移 = sin(60°) × 80 |
|---|---|
| 500 / 1000 / 2000 | **恒为 69** |

**不管点多远，散开宽度永远是 1.4 米。**

### 76.8 5 球算例

枪口 `(0,0,100)`、点击 `(1000,0,0)`，`SpawnSpread=120`、`HomingSpreadRadius=80`：

```
AimDir      = (1000,0,-100) / 1005 = (0.995, 0, -0.0995)
LateralAxis = Cross((0,0,1), AimDir) = (0, 0.995, 0) → 归一化 (0,1,0)
BaseRotation.Yaw = 0°
```

| 第几颗 | 偏角 | `YawOffset` | `sin` | `sin×80` | 落点 |
|---|---|---|---|---|---|
| 0 | -60° | -60 | -0.866 | -69.3 | (1000, -69.3, 0) |
| 1 | -30° | -30 | -0.500 | -40.0 | (1000, -40.0, 0) |
| 2 | 0° | 0 | 0 | 0 | (1000, 0, 0) |
| 3 | +30° | +30 | +0.500 | +40.0 | (1000, 40.0, 0) |
| 4 | +60° | +60 | +0.866 | +69.3 | (1000, 69.3, 0) |

X 全是 1000：`LateralAxis` 没有 X 分量，只往左右推，不会提前落地或飞过头。

### 76.9 调试日志清理清单

`LogTemp, Warning` 级别、每次伤害都打的那批，测完必须删：

| 文件 | 内容 |
|---|---|
| `My_Aura_Controller.cpp` | `4. Client RPC actually executing on client` |
| `My_ExeCalc_Damage.cpp` | `Block:` / `EffectiveCritChance` / `Critical Hit! Damage` / `Critical Hit:` |
| `My_ExeCalc_Damage.cpp` | `LogAura` 的 `[Debuff判定] ...` |
| `My_AuraAbilitySystemLibrary.cpp` | `Ignore same Character` |
| `My_Aura_Controller.cpp` | `No valid path found!` |

**保留** `Error` 级的真实配置报错（InputAction 缺失、抗性类型没配、AI 半径没设）——
只在配错时触发，有它在能救命。



### 76.10 附：构建崩成 `0xE0434352`（中文路径 + git quotePath）

**现象**：Rider 构建报 `MSB3073 ... 已退出，代码为 -532462766`，代码没改却突然编不过。

`-532462766` = `0xE0434352` = **.NET 未处理异常**，不是 C++ 编译错误。
查 Windows 事件查看器（`应用日志 → .NET Runtime, ID 1026`）能看到真实栈：

```
System.ArgumentException: Path fragment '"\346\270\270..."' contains invalid directory separators.
   at UnrealBuildTool.GitSourceFileWorkingSet.AddPath(...)
```

**因果链**：

1. UBT 为了自适应 unity build 会跑 `git status`
2. git 默认 `core.quotePath=true`，**非 ASCII 路径被转义成 `"\346\270\270..."`**（八进制 + 反斜杠）
3. UBT 把整行原样交给 `FileReference.Combine`，而它把 `\` 也当路径分隔符
4. 切到 `/\` 相邻处产生空片段 → 抛异常 → 线程池回调里没人接 → dotnet 进程崩

**触发条件**：仓库里有「中文名 + 位于子目录」的未提交文件（`/\` 相邻）。
只有中文文件名、没有子目录，不会触发。

**修复**：

```bash
git config core.quotePath false     # 仓库级
```

**排查入口**：`%LOCALAPPDATA%\UnrealBuildTool\Log.txt` 会在崩溃处**直接截断**
（本次停在 `Generated code is up to date.`，看着像 UHT 出错，其实是下一步 git 解析炸的）。

---

## 七十七、属性的两输入一输出 + GE 生命周期全景（★ 理解 GAS 数值系统的地基）

### 77.1 一个属性 = 两个输入，一个输出

`FGameplayAttributeData` 里躺着两个 float，但它们不是「同一个值的两种写法」：

| 字段 | 谁写它 | 用途 |
|---|---|---|
| `BaseValue` | `SetBaseAttributeValue`（Instant GE、手动 `SetX()`、属性复制） | 权威值 |
| `CurrentValue` | **没人直接写**，由聚合器算出来 | 界面显示 |

`CurrentValue` 不是被「修改」的，是被「算出来」的：

```
CurrentValue = 聚合器.EvaluateWithBase(BaseValue, 各通道修饰)
```

聚合器（`FAggregator`）是 **ASC 里每个属性各一个**，和「GE 列表」不是一个东西：

- `FActiveGameplayEffectsContainer` 管「有哪些 GE 还活着」
- `FAggregator` 管「这个属性身上挂了多少修饰」，内部按 `EGameplayModOp` 分通道

```
AddBase           [-50]
MultiplyAdditive  []
DivideAdditive    []
MultiplyCompound  []
AddFinal          []
Override          []
```

### 77.2 为什么有两条写入路径

**Instant GE 改 BaseValue，Infinite / HasDuration 挂聚合器。** 三个理由：

1. **可撤销** —— Infinite GE 移除时要能恢复原值。直接改 Base 的话，移除时没人知道原来是多少。
2. **可叠加、可分别移除** —— 三件装备各 +50，聚合器记三条，脱任意一件只摘一条。改 Base 的话只知道总数，分不清谁加的。
3. **有优先级** —— `Override` 会无视前面所有计算直接覆盖，这个顺序只能在聚合器里统一执行。

**Instant 为什么不挂聚合器**：它应用完就销毁，没有对象持有那条修饰。没有主人的修饰既撤不掉也管不了——这正是 77.7 那个 bug 的成因。

用工资打比方：`BaseValue` 是底薪，聚合器是这个月的奖金扣款，`CurrentValue` 是到手。
Instant 是转正调薪（永久），Infinite 是项目奖金（项目结束就摘掉，底薪没动）。

### 77.3 Infinite 是「快照」，不是「活公式」（★ 最容易误解的一条）

`Infinite` 只决定「GE 什么时候被移除」，**不决定「modifier 什么时候重算」**。

GE 应用的那一刻，`CalculateModifierMagnitudes()` 把每个 modifier 算成一个 **float** 存进 Spec，
再把这个 float 挂到聚合器上。**之后挂在聚合器上的是数字，不是公式。**

```cpp
// My_MMC_MaxHealth.cpp
return 100.0f + 8.0f * (Vigor + 30.0f) + 10.0f * Level;
```

这个函数**只在 `ApplyGameplayEffectSpec` 时跑一次**。Vigor 从 10 变 20、Level 从 1 变 4，
它都不会再跑。`RelevantAttributesToCapture.Add(VigorDef)` 只告诉 MMC「求值时去哪读」，
**不会注册依赖**。

**会重算的只有**：GE 被重新应用（新 Spec）、移除后重新加上、`SetActiveGameplayEffectLevel` 改 GE 等级。

**不会重算的**：依赖属性变化、时间流逝、每帧 tick。

**为什么这么设计**：依赖图容易成环，一个属性变化可能牵动几十个 Infinite GE，
战斗中属性每帧都在变，遍历成本不可控。GAS 把重算责任交给使用者。

**症状**（本章起因）：

- 升级后 Level 变了，MaxHealth / MaxMana 不变 → 补满逻辑等不到 `PostAttributeChange(Max)`
- 加点 Vigor / Intelligence，上限不变



### 77.4 三种 DurationPolicy 的回调触发矩阵（★）

| 回调 | Instant | HasDuration | Infinite |
|---|---|---|---|
| `PreGameplayEffectExecute` | 每个 modifier 一次 | 不会 | 不会 |
| `PreAttributeChange` | 改 Base 时 | 不会 | 不会 |
| `PostAttributeChange` | 值变时 | 值变时 | 值变时 |
| `PostGameplayEffectExecute` | 每个 modifier 一次 | 不会 | 不会 |
| modifier 落在 | BaseValue | 聚合器 | 聚合器 |
| 怎么消失 | 执行完即销毁 | 到期自动摘 | 手动移除 |

**三个必须记住的细节：**

1. **`PostGameplayEffectExecute` 是「每个 modifier 一次」，不是「每个 GE 一次」**。
   一个 GE 有 3 个 modifier 就调 3 次，所以里面必须用 `Data.EvaluatedData.Attribute` 判断是哪个属性。
2. **`HasDuration` 配了 `Period > 0`（DOT / HOT）时，每个周期重新走一遍执行流程**，四个回调全触发。
   这就是 `IncomingDamage` 存在的意义——DOT 的 modifier 不直接改 Health，而是每周期加一笔
   `IncomingDamage`，再在 `PostGameplayEffectExecute` 里转成血量并清零。直接改 Health 会叠加。
3. **客户端收到属性复制时 `PreAttributeChange` 会触发**（走 `SetBaseAttributeValueFromReplication` → 改 Base）。
   所以同一个 Infinite GE，服务器只触发 `PostAttributeChange`，客户端两端都触发，**两端行为不对称**。

**选回调对照：**

| 想做的事 | 放哪个 |
|---|---|
| 属性钳制 | `PreAttributeChange` |
| UI 刷新、补满、属性联动 | `PostAttributeChange` |
| 伤害结算、经验、消耗 | `PostGameplayEffectExecute` |
| 换自定义聚合器 | `OnAttributeAggregatorCreated` |
| 监听「有 GE 生效」 | `OnGameplayEffectAppliedDelegateToSelf` |

**只有 `PostAttributeChange` 能覆盖全部四种变化来源**（Instant GE / Infinite GE / 手动 Set / 客户端复制）。



### 77.5 修复：RefreshSecondaryAttributes

```cpp
void AMyCharacter_Base::RefreshSecondaryAttributes(bool bTopOff)
{
	if (!HasAuthority() || !AbilitySystemComponent || !DefaultSecondAttributeEffectClass) return;

	UMy_AuraAttributeSet* MyAS = Cast<UMy_AuraAttributeSet>(AttributeSet);
	if (!MyAS) return;

	//先记下当前值：移除 GE 的瞬间 Max 会掉回基础值，
	//PreAttributeChange 里对 Max 变化的钳制会把当前 Health/Mana 一起压下去
	const float PrevHealth = MyAS->GetHealth();
	const float PrevMana = MyAS->GetMana();

	//先移除：modifier 是 Add，直接重复应用会叠加成双倍
	AbilitySystemComponent->RemoveActiveGameplayEffectBySourceEffect(
		DefaultSecondAttributeEffectClass, AbilitySystemComponent, -1);

	//重新应用，MMC 按当前的 Level / Vigor / Intelligence 重新求值
	ApplyEffectToSelf(DefaultSecondAttributeEffectClass, 1.0f);

	MyAS->SetHealth(bTopOff ? MyAS->GetMaxHealth() : FMath::Min(PrevHealth, MyAS->GetMaxHealth()));
	MyAS->SetMana(bTopOff ? MyAS->GetMaxMana() : FMath::Min(PrevMana, MyAS->GetMaxMana()));
}
```

**三个必须遵守的点：**

1. **先移除再应用** —— modifier 是 `Add`，直接重复应用会叠加。全是 `Override` 时可以省，
   但留着更安全（以后往同一个 GE 加 Add 类型 modifier 不会踩坑）。
2. **先记 Prev 再改** —— 移除瞬间 Max 掉回基础值，`PreAttributeChange` 里的
   `SetHealth(Min(GetHealth(), NewValue))` 会把当前血量一起压下去。不还原的话加点一次血条掉到底。
3. **延迟一帧执行** —— 调用点都在 GE 执行栈内，栈内增删 GE 会撞聚合器重入，还可能递归。
   用 `SetTimerForNextTick` 推到帧末。

**触发点（两处）：**

```cpp
// PostAttributeChange：四个 Primary 属性变了就刷（覆盖 Instant 和 Infinite 两种来源）
if (Attribute == GetStrengthAttribute() || Attribute == GetIntelligenceAttribute() ||
	Attribute == GetResilienceAttribute() || Attribute == GetVIgorAttribute())
{
	if (AMyCharacter_Base* Char = Cast<AMyCharacter_Base>(GetOwningActor()))
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimerForNextTick(
				FTimerDelegate::CreateUObject(Char, &AMyCharacter_Base::RefreshSecondaryAttributes, false));
		}
	}
}
```

```cpp
// HandleIncomingXP：升级后刷，顺便补满（bTopOff = true）
IMy_PlayerInterface::Execute_LevelUp(Props.SourceCharacter);
// 同样走 SetTimerForNextTick，因为此刻还在 XP GE 的执行栈里
```

**为什么放 `PostAttributeChange` 而不是 `PostGameplayEffectExecute`**：
加点走 `GE_EventBaseEffect`（Instant），两个都能跑；但以后装备 / buff 改 Primary 是 Infinite，
`PostGameplayEffectExecute` 一次都不会来。

### 77.6 加点链路（别以为没用 GE）

```
UI 点加号
  → My_WBP_AttributePointRow
    → ASC->UpgradeAttribute(Tag)
      → ServerUpgradeAttribute_Implementation
        → SendGameplayEventToActor(Tag, Magnitude=1)
          → My_GA_ListenForEvent（被动技能，WaitGameplayEvent 监听 My_Attribute）
            → BP_ApplyGameplayEffectSpecToSelf(My_GE_EventBaseEffect)
              → Instant GE，SetByCaller 决定改哪个属性
                → Vigor.BaseValue +1
```

`My_GE_EventBaseEffect` 一个 GE 应付四种 Primary 属性，靠 `SetByCaller` 的 Tag 动态指定目标。

### 77.7 坑：CommitAbility 放在预测窗口外 → 孤儿修饰

**现象**：Listen Server 2 人，客户端放奥术碎片扣 3 倍蓝（430 → 280），服务器正常，等 3 秒不修正。

**根因链**：

1. `CommitAbility` 放在 `WaitGameplayEvent` 的 `EventReceived` 后面，距技能激活已过 0.5 秒
2. 预测键（`FPredictionKey`）在服务器 ack 后已作废
3. `ApplyCost` 既非权威又无有效键 → 落到 fallback：把消耗挂成聚合器修饰
4. 这个修饰没有 GE 持有、没有键跟踪 → 服务器不认、客户端不回滚

**日志特征（决定性）**：

```
客户端：[ManaChg] 三条，[ManaProbe] 零条
服务器：[ManaChg] 一条，[ManaProbe] 一条
```

客户端没有 `PostGameplayEffectExecute` 说明它没走 GE 执行路径，挂的是聚合器。

**修复**：`CommitAbility` 挪回 `WaitInputPress` 的 `On Press` 后面，
`Return Value` 接 `Branch`，false 走 `End Ability`。

### 77.8 坑：OnRep 里无条件 Set 会把聚合器修饰固化进 Base

```cpp
GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Mana, OldMana);
const_cast<UMy_AuraAttributeSet*>(this)->SetMana(FMath::Min(GetMana(), GetMaxMana()));
```

`GetMana()` 读的是 `CurrentValue`（含聚合器修饰），`SetMana()` 写的是 `BaseValue`。
聚合器上有 -50 时，这句会把「430-50=380」写进 Base，**等于把临时修饰固化成了永久扣减**。

修复：只在真的超上限时才写。

```cpp
GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Mana, OldMana);
if (GetMana() > GetMaxMana())
{
	const_cast<UMy_AuraAttributeSet*>(this)->SetMana(GetMaxMana());
}
```

`OnRep_Health` 是同样的写法，有相同隐患。

### 77.9 Curve Table 三种插值模式

| 模式 | 行为 | 用在哪 |
|---|---|---|
| `Constant` | 阶梯，保持左值 | 数量类（火球个数） |
| `Linear` | 直线 | 伤害、蓝耗、冷却 |
| `Cubic` | 三次样条，经过关键帧且切线连续，会超出关键帧范围 | 很少用在数值表 |

只在**关键帧之间**采样才有区别；踩在关键帧上三者结果相同。
`FScalableFloat::GetValueAtLevel` 传整数等级，所以每级都有键时三者无差别。

新建对话框**默认选中 Cubic**，只问一次，作用是把所有行的插值模式设成默认值。

---
## 七十八、Details 面板的组织：分类、搜索与归属提示（★ 工程规范篇）

这一章不涉及 GAS 运行时，全是「怎么让编辑器好用」。项目越往后越大，
找不到属性、改错属性会比写错逻辑更费时间。



### 78.1 Category 是树，不是标签

|  |  |  |
| --- | --- | --- |
`Category = "A|B|C"` 会被 UE 渲染成三级嵌套：`A` 根 → `B` 子块 → `C` 孙块。

技能侧一直是这个写法：

```cpp
UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Common|Damage")
FScalableFloat Damage;
```

角色侧原来散着 `Attribute` / `My_Combat` / `My_Abilities` / `Character Class Default`
四个互不相干的顶层分类，现在统一成：

```
My_Character|Common|Combat     12 项
My_Character|Common|Attribute   3 项
My_Character|Common|Class       1 项
My_Character|Common|Dissolve    2 项
My_Character|Aura|Abilities     2 项   ← 仅玩家
My_Character|Enemy|Combat       4 项   ← 仅敌人
My_Character|Enemy|Class        1 项
My_Character|Enemy|AI           1 项
```

**Common / Aura / Enemy 这一层是为了「别改错」。** 原来 `StartupAbility` 和
`LifeSpan` 混在同一个分类里，前者只对玩家生效、后者只对敌人生效，肉眼分不出来。

归属是查代码定的，不是猜的：`AddCharacterAbilities()` 只在
`Aura_Character.cpp:56` 调用，所以 `StartupAbility` / `StartupPassiveAbility` 是玩家专属；
敌人走 `My_CharacterClassInfo` 那套 DataAsset。

### 78.2 ★ 坑一：搜索匹配「原始名」，不是显示名

|  |  |
| --- | --- |
`Category = "My_Character|Combat"` 在面板上显示成 **My Character → Combat**
（UE 把 `_` 换成空格显示），但**搜索框里必须打 `My_Character`（带下划线）**。

照显示名打 `My Character`（带空格）→ 一个都匹配不到 → 面板只剩组件块裸露着，
看起来像「分类没生效」。

所以全项目统一用下划线，不要混用空格：

| 命名 | 例子 |
|---|---|
| 技能 | `My_Ability\|Common\|Damage` |
| GAS 其他 | `My_GAS\|Attributes` |
| 工具类 | `My_Input` / `My_Impact` / `My_Mouse` |
| 角色 | `My_Character\|Common\|Combat` |

### 78.3 ★ 坑二：组件子对象不能设 Category

|  |  |
| --- | --- |
给 `UMy_DebuffNiagaraComponent::DebuffTag` 加 `Category = "My_Character|Debuff Niagara"`，
Details 面板里这个分类会**重复 N+1 份**：

| 分类 | 组件数 | 重复块数 |
|---|---|---|
| Debuff Niagara | 2（Burn / Stun） | 3 |
| Passive Niagara | 3（Halo / LifeSiphon / ManaSiphon） | 4 |

原因是 UE 把「角色本体」和「每个组件子对象」当成**独立的 object root**，
各建一个同名分类节点。

**结论：`Category` 只用在普通 UPROPERTY 上。** 组件指针、组件内部的属性都别碰，
让它们保持「一个组件类一块」的原生分组。

### 78.4 ToolTip meta：把「归属」写在属性上

分类只解决「在哪」，`meta = (ToolTip = "...")` 解决「这是什么」：

```cpp
UPROPERTY(EditAnywhere, Category = "My_Character|Aura|Abilities",
          meta = (ToolTip = "【仅玩家 Aura】进关卡时自动授予的技能。敌人走 My_CharacterClassInfo 的 StartupAbilities，不读这里。"))
TArray<TSubclassOf<UGameplayAbility>> StartupAbility;
```

前缀统一三种：**【通用】/【仅玩家 Aura】/【仅敌人】**，鼠标悬停一眼看出该不该动。

### 78.5 一个资产，两个入口：`My_GE_Vitale_Common`

这个 GE 只有两条 modifier，都是 `Override` + `AttributeBased(Target)`：

| Attribute | Magnitude | Op |
|---|---|---|
| `Health` | `MaxHealth` | `Override` |
| `Mana` | `MaxMana` | `Override` |

`DurationPolicy` 没序列化 = 默认 Instant。**作用就是把血蓝拉满。**

它被两处引用，走两条完全不同的链：

```
玩家：My_BP_Aura → InitVitalAttributeEffectClass
      PossessedBy / OnRep_PlayerState → My_InitAbilityActorInfo
        → InitializeDefaultAttribute() → ApplyEffectToSelf(...)

敌人：My_DA_CharacterClassInfo → VitalAttributes（三个职业共用）
      AEnemy_Characte::BeginPlay → InitializeDefaultAttribute()
        → GiveDefaultAttributes() → MakeOutgoingSpec(VitalAttributes)
```

所以它本来就是通用资产，原来叫 `My_GE_Vitale_Enemy` 纯属建在了 `Enemy/` 目录下。
**资产命名要跟着「谁在用」走，不是跟着「文件放在哪」走。**

### 78.6 FireBlast：多发投射物 + 回程 + 爆炸

和 FireBolt（单发直线、命中即毁）不同，FireBlast 是个 AOE：

```
SpawnFireBalls()
  EvenlySpacedRotators(Forward, Up, 360, NumFireBalls)   // 360° 均分
  → SpawnActorDeferred 生成 N 个 AAuraFireBall
      DamageEffectParams     ← 沿途直接伤害
      ExplosionDamageParams  ← 回到身边时的径向伤害
      ReturnToActor          ← 回程追踪目标
```

`AAuraFireBall : AAuraProjectile` 有两处关键改写：

- **`OnSphereOverlap` 不再 `Destroy()`** —— 基类命中即自毁，火球只 `ApplyDamageEffect`，
  所以一个火球能连续打穿多个敌人
- **`OnHit` 改成执行 `GameplayCue_FireBlast`**，播爆炸特效并停掉循环音效

位移和爆炸时机全在 `BP_FireBall` 的两条 Timeline 里
（`OutgoingTimeline` / `ReturningTimeline`），C++ 只负责生成和伤害参数。



### 78.7 AbilityInfo 里的 `AbilityClass` 为什么必须有

`FMy_AuraAbilityInfo` 里除了 Icon / LevelUpRequirement，还有一个
`TSubclassOf<UGameplayAbility> AbilityClass`。它有两个用途，**都不只是为了 UI**：

**① 授予技能（主要用途）**

```cpp
// My_AuraAbilitySystemComponent.cpp:414 UpdateAbilityStatuses
if (!info.AbilityTag.IsValid() || !info.AbilityClass || Level < info.LevelUpRequirement) continue;
if (GetSpecFromAbilityTag(info.AbilityTag) == nullptr)
{
	FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(info.AbilityClass, 1);
	AbilitySpec.DynamicAbilityTags.AddTag(My_Abilities_Status_Eligible);
	GiveAbility(AbilitySpec);        // ← 技能此刻才真正进入 ASC
}
```

不填 → 直接 `continue` → 技能永远不授予。

**② UI 兜底描述**

Spec 还没复制到客户端时（刚进关，或 Client RPC 先于技能数组到达），
`GetSpecFromAbilityTag` 返回 nullptr，只能用 `AbilityClass->GetDefaultObject()`
取 CDO 调 `GetDescription()`。

关键事实（`GameplayAbilitySpec.h:184` 引擎注释）：

```cpp
/** Ability of the spec (Always the CDO. ...) */
TObjectPtr<UGameplayAbility> Ability;
```

**`Spec->Ability` 永远是 CDO。** 所以「用 Spec 取」和「用 AbilityClass 取 CDO」
拿到的是同一个对象，结果必然一致——兜底分支不是另一套算法，只是另一条路径。

顺带一个反证：`GetSpecFromAbilityTag` 里是 `Spec.Ability.Get()->AbilityTags`
直接解引用、没有判空。这说明「只要 spec 在数组里，`Ability` 就一定是有效 CDO」，
所以返回 nullptr 只可能是「数组里根本没这个技能」。

### 78.8 为什么 UI 必须知道是哪个 GA

因为**描述文本是 GA 算出来的，不是存在 DataAsset 里的**：

```cpp
const int32 ScaledDamage = Damage.GetValueAtLevel(Level);   // 读 CT_Damage
const float ManaCost = FMath::Abs(GetManaCost(Level));      // 读 GE_Cost_*
const float Cooldown = GetCooldown(Level);                  // 读 GE_CoolDown_*
```

这些数字只有 GA 知道，而且**随等级变化**，写成静态 `FText` 就死了。

一句话：**`AbilityInfo` 管「是什么、长什么样、几级解锁」；
GA 管「打多少、耗多少、怎么放」。**

---

## 七十九、FireBlast 火球：Timeline 驱动位移 + 网络复制全链路（★）

这一章是「火球发射」从零到能在联机下正常显示的全过程。核心不是代码量，
而是三个容易反复踩的判断：**位移由谁驱动、数据谁该复制、复制什么时候到**。

### 79.1 C++ 与蓝图的分工

| 层 | 负责 |
|---|---|
| `UMy_AuraFireBlast::SpawnFireBalls` | 算 12 个方向、生成火球、填参数（伤害 / 爆炸 / 回程目标 / 最远点） |
| `AMy_FireBall` | 数据载体 + 碰撞判定；暴露两个事件让蓝图开播 |
| `My_BP_FireBall` | 两条 Timeline + `VLerp` + 距离判定 + 爆炸特效 |

★ `StartOutgoingTimeline` / `StartReturningTimeline` 是 `BlueprintImplementableEvent`，
**只能由 C++ 调用，蓝图里只能"实现"不能"自调用"**。所以
`AMy_FireBall::BeginPlay` 里必须有一行调用，否则蓝图那个红色 Event 节点永远不执行。
这是新手最容易卡住的点：节点明明接好了，就是不跑。

### 79.2 360° 均分：`Count - 1` 是扇形语义，不是整圆

原来的 `GetEvenSpreadRotators`：

```cpp
CurrentAngle = -TotalSpread / 2.f + TotalSpread * (float)i / (Count - 1);
```

传 `TotalSpread = 360` 时，`i = 0` 得 `-180`，`i = 11` 得 `+180`。
`Forward.RotateAngleAxis(-180, Up)` 和 `RotateAngleAxis(+180, Up)` 转出来是
**同一个方向**（完全反向）—— 12 颗球只有 11 个方向，身后那两颗完全重叠。

根因是语义错配：

- `Count - 1` = 「N 个点之间有 N-1 段」→ **扇形**（FireBolt 的 90° 散射必须用它）
- 整圆是 **N 段**，分母要用 N

修法是加一个开关，默认保持扇形行为，FireBolt 的调用一行都不用改：

```cpp
const float Divisor = bClosedLoop ? (float)Count : (float)(Count - 1);
```

教程原版 `EvenlySpacedRotators` 也是 `NumRotators - 1`，只是作者从没传过 360，
所以这个坑一直没暴露。

### 79.3 Timeline 能画弧线，但改曲线形状不能

`VLerp(A, B, Alpha)` 是两点之间的**直线**插值。Timeline 的 Float 曲线只控制
「沿这条直线走到哪儿」（进度），**不控制路径形状**：

- 曲线 K 成 `0 → 1 → 0` → 火球沿直线走一半又缩回去，不是弧线
- 曲线 K 成 S 形 → 只改速度（起步慢、中间快、到点慢），路径仍是直线

要弧线必须额外叠一个垂直偏移：

```cpp
const FVector Base = FMath::Lerp(Initial, Apex, Alpha);
const FVector Arc  = FVector(0, 0, FMath::Sin(Alpha * PI) * ArcHeight);
SetActorLocation(Base + Arc);
```

或者加第二条 Float 轨道 K 成 `0 → 1 → 0` 当高度用，让美术能在编辑器里调。

### 79.4 一帧之内的顺序，决定了「谁的位置算数」

```
TickDispatch（帧首，收包并应用）→ Actor Tick（Timeline 写位置）→ TickFlush（帧尾，服务器打包发送）
```

- `TickDispatch`：客户端从 socket 收数据、反序列化 bunch、把属性 / RPC /
  `ReplicatedMovement` 写到 Actor 上
- `TickFlush`：服务器跑 `ServerReplicateActors()`，决定这帧给谁发什么，然后写 socket

**复制的位置在帧首落地，Timeline 在帧中写，渲染在帧尾。**
所以本地写入永远赢——这就是为什么给 Timeline 驱动的 Actor 打开
`bReplicateMovement` 也没用：发来的位置刚写进来就被覆盖了。



### 79.5 FireBolt 为什么只靠 `bReplicateMovement` 就够

关键在 `FRepMovement` 里带了 **`LinearVelocity`**，而引擎收到后会把它分发给所有运动组件：

```cpp
// AActor::OnRep_ReplicatedMovement() 内部
PostNetReceiveVelocity(ReplicatedMovement.LinearVelocity);

// AActor::PostNetReceiveVelocity()
TArray<UMovementComponent*> Components;
GetComponents<UMovementComponent>(Components);
for (UMovementComponent* Comp : Components)
{
    Comp->Velocity = NewVelocity;    // 直接塞给组件
}
```

链路：

```
服务器算出真实速度（含追踪拐弯）
  → FRepMovement.LinearVelocity
  → 客户端 PostNetReceiveVelocity() 分发
  → ProjectileMovement->Velocity = 服务器速度
  → 组件自己 Tick 积分 → 位置跟上
```

**客户端不需要知道"追谁"，它只要被喂速度。** 追踪的拐弯体现在速度方向的变化里。

★ 顺带澄清一个常被误解的点：「组件不复制」≠「客户端没有这个组件」。
`ProjectileMovement` 是 `CreateDefaultSubobject` 创建的，**每个端各有一份本地实例**，
能 Tick、能积分、能写位置。"不复制"指的是它的**属性值**不复制
（`bIsHomingProjectile` / `HomingTargetComponent` 这些服务器改了客户端不知道）。

### 79.6 FireBlast 必须手动复制，而且不能让客户端立刻开播

Timeline 靠 `ApexLocation` 这个**数据**算位置，引擎没有对应的自动回填通道。
`ApexLocation` 和 `ReturnToActor` 都只在服务器的 `SpawnFireBalls` 里赋值，
不标 `Replicated` 客户端拿到的就是默认值。

```cpp
UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ApexLocation)
FVector ApexLocation = FVector::ZeroVector;

UPROPERTY(BlueprintReadOnly, Replicated)
TObjectPtr<AActor> ReturnToActor;
```

★ **光复制还不够**：客户端 `BeginPlay` 跑的时候复制数据还没到，
`ApexLocation` 仍是 `(0,0,0)`，此时开播照样朝世界原点飞。必须等 `OnRep`：

```cpp
void AMy_FireBall::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority()) StartOutgoingTimeline();   // 服务器数据齐全，直接开
}

void AMy_FireBall::OnRep_ApexLocation()
{
    StartOutgoingTimeline();                       // 客户端等数据到了再开
}
```

### 79.7 哪些该复制、哪些不该

| 属性 | 复制 | 理由 |
|---|---|---|
| `ApexLocation` | 是（`ReplicatedUsing`） | 客户端算轨迹必需，且要等它到达再开播 |
| `ReturnToActor` | 是 | 回程 VLerp 的目标 |
| `ExplosionDamageParams` | **否** | 伤害是服务器权威的，客户端只要播特效（用位置就够） |

第三条是反直觉的：复制过去反而有害。客户端拿到真实半径后会真的去
`GetLivePlayersWithinRadius` 再 `ApplyDamageEffect`，**非权威端应用 GE 会让本地属性抖一下**
（敌人血条闪一下再被复制修正）。正确做法是「不复制 + 蓝图里那段伤害循环用 `HasAuthority` 包住」。

### 79.8 两次独立的伤害判定

一颗火球身上挂了两套参数，各管一件事：

| | `DamageEffectParams` | `ExplosionDamageParams` |
|---|---|---|
| 触发时机 | `Sphere` 与敌人 overlap | 回到施法者身边（距离 < `ExplodeDistance`） |
| 打谁 | 撞到的那一个 | 半径内所有敌人 |
| `bIsRadialDamage` | false | true |
| 代码位置 | `AMy_FireBall::OnSphereOverlap` | 蓝图爆炸分支 |

★ 注意 GA 类上的 `bIsRadialDamage` 是给**直接伤害**用的，FireBlast 要留 false，
爆炸那份在 C++ 里手动开。

### 79.9 重写 `OnSphereOverlap` 的三个坑

```cpp
if (!HasAuthority()) return;
if (DamageEffectParams.SourceASC->GetAvatarActor() == OtherActor) return;
if (!UMy_AuraAbilitySystemLibrary::IsNotFriend(..., OtherActor)) return;
// 填 DeathImpulse / Knockback，然后 ApplyDamageEffect
```

| 坑 | 后果 |
|---|---|
| 调了 `Super::OnSphereOverlap` | 基类最后一句是 `Destroy()`，火球撞第一个人就没了，飞不回来 |
| 关了碰撞 `SetCollisionEnabled(NoCollision)` | 基类是为防同帧多次触发；火球撞完还要继续飞，关了再也撞不到人 |
| `DamageEffectParams.SourceASC` 不判空 | 直接解引用会崩 |

顺带：子类 override 父类的 `UFUNCTION` 时**不能再写 `UFUNCTION()`**，
UHT 会报 "Override of UFUNCTION ... cannot have a UFUNCTION() declaration above it"。
UHT 自动把它登记为父类 UFunction 的 override，参数和 specifier 全部继承。
虚表也不会失效：父类 thunk 内部是 `P_THIS->OnSphereOverlap(...)` 虚调用，正常分发到子类。

### 79.10 三个「知道就行」的行为

- **同一敌人可能被打两次**：出去路上撞一次、回来路上又撞一次（设计如此，教程也一样）
- **火球会穿墙**：`Sphere` 对 `WorldStatic` 是 Overlap 不是 Block，撞墙拿不到 ASC 就什么都不做
- **撞人不播 impact 特效**：教程的 `AAuraFireBall::OnSphereOverlap` 里没有调 `OnHit()`，
  只有回到身边爆炸才播 `NS_FireExplosion`

### 79.11 `bReplicateMovement` 的正确写法

```cpp
AMy_ProjectileActor::AMy_ProjectileActor()
{
    bReplicates = true;
    SetReplicatingMovement(true);   // 注意不是 SetReplicateMovement
}
```

两个坑：

1. `bReplicateMovement` 是 `AActor` 的 **private 位域**（`uint8 : 1`），
   子类直接赋值会报 C2248「成员无法访问 private 字段」
2. `SetReplicateMovement` 在 UE5.2 是 **`virtual`**（`Actor.h:588`），
   构造函数里调会触发「在编译时解析了对构造函数内虚拟函数的调用」警告。
   引擎给了非虚的 `SetReplicatingMovement`（`Actor.h:4042`，public），
   注释就是 "Sets the value of bReplicateMovement without causing other side effects"，
   `SetReplicateMovement` 的实现只有一行转发，两者效果相同

★ 写在构造函数 vs 写在 `BeginPlay` 是两种语义：

| | 构造函数 | `BeginPlay` |
|---|---|---|
| CDO 的值 | `true` | `false` |
| 蓝图勾选框 | 如实显示，**可改** | 显示未勾选，**改了无效** |
| 语义 | **默认值** | **强制约束** |

之前写在 `BeginPlay`，等于把蓝图勾选架空了——勾不勾运行时都是 true，面板在骗人。

### 79.12 症状 → 根因速查

| 症状 | 根因 |
|---|---|
| 客户端只有 1 颗火球，且不返回 | `ApexLocation` / `ReturnToActor` 未复制，12 条路径都指向 `(0,0,0)`，回程 `IsValid` 走 False |
| 客户端「出去 1 颗、回来 12 个方向」 | 出去时本地 Timeline 在写（数据错 → 路径重合）；回程因 `ReturnToActor` 为空提前退出，没有本地写入，位置纯靠复制 → 反而正确 |
| 勾不勾 `Replicate Movement` 没区别 | C++ 在 `BeginPlay` 里无条件 `SetReplicateMovement(true)`，把勾选框架空了 |
| 构造函数里写 `bReplicateMovement` 报 C2248 | private 位域，要用 `SetReplicatingMovement()` |

★ 通用规律：**任何「只在服务器算、蓝图要读」的成员，没标 `Replicated` 客户端拿到的都是默认值。**
把数据从蓝图变量搬进 C++ 时，复制这件事要跟着一起搬。
FireBlast 这个 bug 的根源就是：教程里 `ApexLocation` 是蓝图变量（客户端能自己算），
我们把它挪进了 C++ 的 `SpawnFireBalls`（只有服务器执行）。

---



## 附：本次会话 C++ 改动汇总（全部在 `My_` 目录下，合规）

| 文件 | 改动 |
|---|---|
| `My_AbilityActor/My_ProjectileActor.h` | `Sphere` / `LoopingSoundComponent` → `protected`；`OnSphereOverlap` 加 `virtual`；分类统一为 `My_Projectile\|Common\|*` |
| `My_AbilityActor/My_ProjectileActor.cpp` | `SetReplicateMovement(true)` 从 `BeginPlay` 挪到构造函数，改用 `SetReplicatingMovement(true)` |
| `My_AbilityActor/My_FireBall.h/.cpp` | **新建**：两个 Timeline 事件、`ReturnToActor` / `ApexLocation`（带复制）、`ExplosionDamageParams`、`ExplodeDistance`、`GetLifetimeReplicatedProps`、`OnRep_ApexLocation` |
| `My_AbilitySystem/My_AuraAbilitySystemLibrary.h/.cpp` | `GetEvenSpreadRotators` 增加 `bClosedLoop` 参数（默认 false） |
| `My_AbilitySystem/Ability/My_AuraFireBlast.h` | `FireBallClass` 补 `UPROPERTY`；新增 `FireBallDistance` / `FireBallHeight` / `ExplosionInnerRadius` / `ExplosionOuterRadius` |
| `My_AbilitySystem/Ability/My_AuraFireBlast.cpp` | `SpawnFireBalls` 重写：`HasAuthority` 守卫、空类守卫、两类伤害参数提到循环外、设 `ReturnToActor` / `ApexLocation` |
| `My_AbilitySystem/Ability/My_AuraFireBolt.cpp` | 追踪那段注释改为描述真实机制（`bReplicateMovement` + `PostNetReceiveVelocity`） |

### 还没做

- `AMy_FireBall::OnSphereOverlap` 仍是空实现（撞人不掉血），写法见 79.9
- 蓝图爆炸分支需要补 `HasAuthority` 门



---

## 八十、FireBlast 收尾：碰撞伤害、径向爆炸与等级缩放（★）

第 79 章让火球「能飞、能复制」，这一章让它「能打死人」。
真正花时间的不是代码量，而是三个判断：**伤害在哪一层算、爆炸球心放哪、数量怎么随等级变**。
中间有两处方案是被推翻重做的，过程比结论更值得记。

### 80.1 碰撞伤害：火球撞完为什么不销毁

基类 `AMy_ProjectileActor::OnSphereOverlap` 里有 `Destroy()` 和关碰撞 —— 那是给 FireBolt 用的
（一次性投射物）。FireBall 要飞回来，重写时必须把这两行**删掉**：

```cpp
if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
{
    const FVector DeathImpulse = GetActorForwardVector() * DamageEffectParams.DeathImpulseMagnitude;
    DamageEffectParams.DeathImpulse = DeathImpulse;
    DamageEffectParams.TargetASC = TargetASC;
    UMy_AuraAbilitySystemLibrary::ApplyDamageEffect(DamageEffectParams);
}
```

★ 代价：火球会在重叠区里反复触发 `OnSphereOverlap`，同一个敌人被打很多次。
去重交给蓝图侧的「已命中集合」，C++ 这层不做判断。

★ 顺带一个判断标准：**引擎 / 插件自带的函数直接用，只有教程 `Aura` 模块的类才需要在 `My_` 里重写。**
`UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent` 是 GameplayAbilities 插件自带的，
一度被我包装进自建库，后来全删了 —— 包装一层没有任何收益，只会让调用点变难搜。



### 80.2 死亡冲量朝哪飞：`GetActorForwardVector()` 读的是 Rotation，不是速度

现象：火球**回程**撞死敌人，尸体却朝**外侧**飞（发射方向），不是朝施法者。

根因是 Forward 的定义：

| 你以为 | 实际 |
|---|---|
| `GetActorForwardVector()` = 飞行方向 | = **Actor 的 Rotation** 换算出来的朝向 |

`AMy_FireBall` 全程只 `SetActorLocation`（Timeline + `VLerp` 直接改位置），**从来没 `SetActorRotation`**。
所以 Forward 永远停在生成时那个朝外的方向，回程也不会变。

那 FireBolt 为什么不出错？因为它的位移走 `ProjectileMovement`，而
`bRotationFollowsVelocity`（默认 `true`）会持续把 Actor 的 Rotation 对齐速度方向 ——
Forward 恰好等于飞行方向。**换到 Timeline 驱动的火球上，这个前提就不成立了。**

两条出路：

| 方案 | 做法 | 结果 |
|---|---|---|
| A | 冲量方向 = `敌人位置 - 球心` | 朝外炸，方向随球心变化 |
| B | 回程时补 `SetActorRotation(速度方向)` | Forward 重新变得可信，但影响所有依赖 Forward 的地方 |

最终两个都试过，回到 **A 的简化版**（其实保留 Forward）—— 因为「敌人统一被向外炸开」的手感更好，
方向上的精确性在这个技能上不重要。

★ 一个被误解的点：`GetSafeNormal()` 返回的是**单位向量**（长度 1），和 `GetActorForwardVector()`
同一个量级。换成它之后视觉变弱，不是「长度太小需要调大 Magnitude」，而是方向偏斜导致的观感差异。

### 80.3 12 颗球同时爆炸：声音怎么只响一次

12 颗球几乎同帧爆炸，`MulticastPlayImpactEffects` 被调 12 次，声音叠成一声闷雷。

节流的写法最后落在这一行：

```cpp
static TMap<TWeakObjectPtr<UWorld>, double> LastImpactSoundTimes;
```

三个设计点，缺一个都不对：

| 写法 | 为什么不行 |
|---|---|
| 普通成员变量 | 12 颗球**各有一份**，每颗都认为自己是第一个，节流失效 |
| 裸 `static double` | PIE 多客户端跑在**同一个进程**里，几个客户端互相节流，只有一边有声音 |
| `static TMap<UWorld*, double>` | 裸指针做 key **会阻止 GC**，关卡切换后 World 泄漏 |

`TWeakObjectPtr` 做 key 正好：不阻止 GC，World 销毁后自动变 `nullptr`。

★ 只节流**声音**，特效不节流 —— 12 个爆炸圈叠在一起视觉上更饱满，也不会吵。
`ImpactSoundCooldown = 0.15` 大约留 2~3 声，`0.2` 基本只响 1 声。

★ `NetMulticast` 函数**只能在服务器调用**。客户端发起会被直接丢弃并报
`Calling Multicast function ... on client`，蓝图侧务必用 `Has Authority` 包住。
加 `BlueprintCallable` 只是让它能在蓝图里被调用，不会改变这个限制。

### 80.4 径向伤害的三层分工

`ApplyDamageEffect` 本身不处理径向 —— 它只负责把参数塞进 EffectContext。整条链是三层：

| 层 | 干什么 |
|---|---|
| 蓝图 `GetLivePlayersWithRadius` | **筛人**：谁进这个循环 |
| `ApplyDamageEffect` | 把球心 / 内外半径 / `bIsRadialDamage` 写进 EffectContext |
| `My_ExeCalc_Damage` | 用 `ApplyRadialDamageWithFalloff` **算衰减**，`OnDamageDelegate` lambda 截结果 |

★ `ApplyRadialDamageWithFalloff` 在这里**只当距离衰减计算器**用：不扣血、不返回伤害值，
真正的数值靠 `OnDamageDelegate` 回调捞出来再写进 SetByCaller。

★ 为什么不在 `ApplyDamageEffect` 里统一补冲量：**冲量朝向是每个技能自己的设计**。
ArcaneShards 要往上炸、FireBlast 要往外炸，公共函数一刀切必然错一个。
正确做法是每个技能自己生成参数（见 `AMy_FireBall::MakeExplosionParamsForTarget`）。

### 80.5 爆炸球心放哪：一段绕了两圈的设计

| 球心 | 现象 |
|---|---|
| 施法者位置 | 12 个球心**完全重合**、范围也重合 → 每个敌人吃满 12 次伤害 |
| 玩家**当前**位置 | 同上。玩家站中心、敌人在正东，照样 12 次 |
| **火球自己位置**（最终） | 12 颗球各炸自己那一小片 → 一个敌人通常命中 2~4 颗 |

判断依据很简单：**12 颗球是「围着玩家撒一圈」，不是「12 个球都炸玩家脚下」。**
球心放在火球身上，才和「每个方向各管一片」的视觉表现对上。

★ 用火球位置还顺带解决了玩家移动的问题 —— 火球本来就是追着玩家飞回来的。

★ 另一个必须一起改的点：**筛人的球心和算衰减的球心必须是同一个位置**。
蓝图用玩家位置筛、C++ 用火球位置算衰减，会出现两种错位：
边缘敌人「筛到了但衰减算成 0」（白跑一次 GE），或者「该打却根本没进循环」。

### 80.6 爆炸半径：`outer` 不是越大越好

球心在半径 `D` 的圆上均分，相邻球心距离：

```
间距 = 2 × D × sin(180° / N)
```

`D = ExplodeDistance = 100` 时：

| N | 间距 | outer(100) / 间距 |
|---|---|---|
| 6 | 100 | 1.00（相邻球心正好在衰减边界，方向之间有缝） |
| 8 | 76.5 | 1.31 |
| 10 | 61.8 | 1.62 |
| 12 | 51.8 | 1.93 |
| 14 | 44.5 | 2.25（能覆盖到隔一个的球，伤害开始叠爆） |

★ 结论：`outer / 间距` 落在 **1.3~1.9** 最合适 —— 相邻球有重叠、360° 不留缝，
但隔一个球心（≥103）都超过 100，够不到对径，仍然「各管一片」。

★ 跨类联动陷阱：`ExplosionOuterRadius` 在 GA 上，`ExplodeDistance` 在 `AMy_FireBall` 上，
**没有自动联动**，改任何一边都要手动核对另一边。

### 80.7 爆炸伤害与撞人伤害分离

需求是「同一个技能，撞人的伤害和爆炸的伤害要能分别调」。

做法是在 `UMy_AuraFireBlast` 上再挂一条曲线：

```cpp
UPROPERTY(EditDefaultsOnly, Category = "My_Ability|FireBlast")
FScalableFloat ExplosionDamage;
```

```cpp
const float ExplosionBase = ExplosionDamage.GetValueAtLevel(GetAbilityLevel());
if (ExplosionBase > 0.f) { ExplosionParams.BaseDamage = ExplosionBase; }
```

★ 留空时**回落到基类的 `Damage`**，否则爆炸会变成「有特效、有击退，但一点血都不掉」。

★ 这就是「升级只提升 overlap」疑问的答案：两条曲线都在按等级取值，
但 `ExplosionDamage` 没配时回落成 `Damage`，**两个数字完全一样**，看起来就像爆炸没跟着升。



### 80.8 数量也随等级变：`FScalableFloat` + 线性兜底 + 上限

`NumFireBalls` 从 `int32` 改成 `FScalableFloat`，另加两个字段：

```cpp
FScalableFloat NumFireBalls = FScalableFloat(8.f);   // 等级 1 发几颗
int32 FireBallsPerLevel = 1;                          // 曲线留空时每级 +1
int32 MaxNumFireBalls = 12;                           // 上限
```

```cpp
int32 UMy_AuraFireBlast::GetNumFireBallsAtLevel(int32 Level) const
{
    const int32 CurveCount = FMath::RoundToInt(NumFireBalls.GetValueAtLevel(Level));
    const int32 RawCount = NumFireBalls.IsStatic()
                               ? CurveCount + FireBallsPerLevel * (Level - 1)
                               : CurveCount;
    return FMath::Clamp(RawCount, 1, FMath::Max(1, MaxNumFireBalls));
}
```

三个细节：

- `Level - 1`：等级 1 必须等于基准值本身，不减一的话整张表右移一格
- 两条分支**不能叠加**：曲线本身能表达任意形状，再叠一次线性增量，配曲线的人会发现数量比预期多
- `FMath::Max(1, MaxNumFireBalls)`：防的是有人把上限配成 0，`Clamp(X, 1, 0)` 这种非法区间会返回 0，
  技能直接空放，还很难查

★ `GetDescription(Level)` 的 `Level` 是**假想等级**（升级菜单要预览「升到 5 级会怎样」），
所以函数必须收参数，不能内部直接读 `GetAbilityLevel()`。



### 80.9 `FScalableFloat` 是乘法，不是覆盖（★ 最容易踩）

`GetValueAtLevel` 的语义是 `Value × Curve[Level]`，引擎源码就两行：

```cpp
if (Curve.RowName.IsNone()) return Value;
return Value * FoundCurve->Eval(Level);
```

所以「配了曲线，Value 就没用了」是错的 —— Value 变成**乘数**。想 1~5 级发 8/9/10/11/12 颗：

| 配法 | Value | 曲线行 | 结果 |
|---|---|---|---|
| A（推荐） | 1 | 8 / 9 / 10 / 11 / 12 | 8 / 9 / 10 / 11 / 12 |
| B | 8 | 1.0 / 1.125 / 1.25 / 1.375 / 1.5 | 8 / 9 / 10 / 11 / 12 |
| C（错） | 8 | 8 / 9 / 10 / 11 / 12 | 64 / 72 / 80 / 88 / 96 |

★ 配法 C 最阴的地方：有 `MaxNumFireBalls = 12` 兜着，它**不会崩**，只会永远顶格发 12 颗。
现象是「曲线怎么改都没反应」，比直接报错难查得多。

★ 为什么设计成乘法：曲线可以**复用**。同一条「每级 +12.5%」的倍率曲线能同时挂到
`Damage`、`ManaCost`、`Cooldown` 上，各自用不同的 `Value` 当基准。加法或覆盖都做不到这点。

★ 隐蔽坑：`IsStatic()` 判的是 `Curve.RowName.IsNone()`，**只看行名填没填**，
不看表存不存在、行在不在。行名填了但 `Curve Table` 忘了选 → 走曲线分支 → 找不到曲线 →
打一条 warning 后返回 `Value`。日志里那条 warning 是唯一线索。

### 80.10 零碎但容易卡住的点

| 现象 | 原因 |
|---|---|
| 明明写 `BlueprintCallable`，节点却是纯节点 | `const` 成员函数 + 全输入参数 → UHT 自动加 `FUNC_BlueprintPure`（标志位含 `0x10000000`） |
| 搜索 `Set Members in` 搜不到 | 节点名是**结构体类型名**：`Set Members in My_DamageEffectParams`，不是变量名 |
| 范围内没敌人时火球不爆炸、全叠在一点 | `For Each Loop` 数组为空时走 `Completed` 引脚，`Loop Body` 一次都不执行 —— `Multicast` / `Destroy` 要接在 `Completed` 上 |
| 改了 C++ 默认值，蓝图里没变 | `EditDefaultsOnly` 只改 CDO，**不覆盖蓝图已存的值**，要手动 Reset to Default |
| 客户端的火球位置是 `(0,0,0)` | 只在服务器算的成员没标 `Replicated`（见第 79 章） |

### 80.11 症状 → 根因速查

| 症状 | 根因 |
|---|---|
| 火球撞完敌人就消失 | 重写 `OnSphereOverlap` 时保留了基类的 `Destroy()` |
| 回程撞死的敌人朝外飞 | `GetActorForwardVector()` 读 Rotation，而火球从不 `SetActorRotation` |
| 爆炸声只响一声 / 一边有一边没有 | 节流变量用了成员变量 / 裸 static |
| 敌人吃满 12 次伤害 | 爆炸球心用了施法者位置，12 个球心重合 |
| 边缘敌人被筛到却没掉血 | 筛人球心与衰减球心不一致 |
| 爆炸范围调大后伤害暴涨 | `outer` 超过球心间距的 2 倍，开始覆盖隔一个的球 |
| 配了数量曲线但永远是 12 | `Value` 没改成 1，`Value × 曲线` 乘爆后被上限夹住 |

---



## 附：本次会话 C++ 改动汇总（全部在 `My_` 目录下，合规）

| 文件 | 改动 |
|---|---|
| `My_AbilityActor/My_FireBall.h` | 新增 `MakeExplosionParamsForTarget(TargetActor)`；`ExplosionDamageParams` 保持不复制（客户端不跑伤害） |
| `My_AbilityActor/My_FireBall.cpp` | `OnSphereOverlap` 填伤害并删掉基类的 `Destroy()` / 关碰撞；`MakeExplosionParamsForTarget` 球心 = 火球自身位置、方向 = 球心→目标、Pitch 45°、近距垂直起飞 |
| `My_AbilityActor/My_ProjectileActor.h` | `MulticastPlayImpactEffects` 加 `BlueprintCallable`；新增 `ImpactSoundCooldown = 0.15f`；分类统一为 `My_Projectile\|Common\|*` |
| `My_AbilityActor/My_ProjectileActor.cpp` | 爆炸音效用 `static TMap<TWeakObjectPtr<UWorld>, double>` 节流，特效不节流 |
| `My_AbilitySystem/Ability/My_AuraFireBlast.h` | `NumFireBalls` int32 → `FScalableFloat`；新增 `FireBallsPerLevel` / `MaxNumFireBalls` / `GetNumFireBallsAtLevel` / `ExplosionDamage`；`ExplosionInnerRadius = 30` / `Outer = 100` |
| `My_AbilitySystem/Ability/My_AuraFireBlast.cpp` | `GetNumFireBallsAtLevel` 双分支 + Clamp；`SpawnFireBalls` 用 `BallCount`、无分摊；描述文本按等级显示数量与爆炸伤害 |
| `My_AbilitySystem/My_AuraAbilitySystemLibrary.h/.cpp` | `ApplyDamageEffect` 恢复 `const FMy_DamageEffectParams&`；否决掉的 `FillRadialImpulse` 已全删 |

### 还没做

- 爆炸冲量是否单独配一个 `ExplosionDeathImpulseMagnitude`（现在与撞人共用 14000）
- 同一敌人被 2~4 颗球各 Apply 一次 GE，是否改成只让第一颗生效
- `GetDescription` 里的爆炸伤害是否要换成「总伤害估算」（单颗 × 期望命中数）

---

## 八十一、GameplayCue 本地播放：迁移失败复盘与 cue 的真实边界（★）

这一章没有代码产出，全部是排查和结论 —— 因为最后**回滚了**。
但过程值得完整记下来：一个「教程说这样做更好」的方案，在多人环境下把能跑的功能改坏了，
而真正的原因不在 cue 系统本身，在「谁有资格做判定」。

### 81.1 起因

FireBlast 的火球爆炸表现原本走 `AMy_ProjectileActor::MulticastPlayImpactEffects`：
服务器 `OnSphereOverlap` 判定爆炸 → Reliable Multicast 广播 → 各端播特效。
工作正常，音效还做了节流。

教程用的是 `UGameplayCueManager::ExecuteGameplayCue_NonReplicated`，理由是「本地播放不占 RPC」。
于是尝试迁移，包含四件事：

| 改动 | 位置 |
|---|---|
| 新增原生标签 `GameplayCue.My_FireBlast` | `My_AuraGamePlayTags_Singleton` |
| 新增 `PlayExplosionCue()` | `My_FireBall` |
| 新建 `GameplayCueNotify_Burst` 资产 | `Content/MyBlueprints/AbilitySystem/GamePlayCueNotify/` |
| 把爆炸判定从服务器搬到客户端 | 蓝图 `My_BP_FireBall` |

### 81.2 现象演进：三轮排查

症状一直在变，每一步排除一个假设：

| 阶段 | 现象 | 手段 | 结论 |
|---|---|---|---|
| ① | 服务器有 cue，客户端完全没有 | `AbilitySystem.DisplayGameplayCues 1` | 客户端**有绿字** |
| ② | 客户端有绿字，但没有特效和声音 | 读 `HandleGameplayCue` 源码 | 绿字在 `CueSet` 查找**之前**画，说明标签没匹配到 notify |
| ③ | 修正后客户端只触发 1~2 次，且只在玩家移动时 | 打印 `IsWithin ExplodeDistance` | 判定为 true 的次数：服务器 12 次，客户端 1~2 次 |

★ 阶段 ② 的方法值得记住：`DisplayGameplayCues 1` 的绿字**不代表 cue 播放成功**，
它只代表「有人调了 HandleGameplayCue」。要看是否真的匹配到 notify，得看 `OnBurst` 有没有执行。

### 81.3 被证伪的三个假设

排查过程中有三个看起来很合理的假设，全错了：

| 假设 | 验证方式 | 结果 |
|---|---|---|
| `ReturnToActor` 复制时序有问题，客户端拿到时是空 | 加 `OnRep_ReturnToActor` 打日志 | `retrun is false` **一次都没打印**，客户端一直有值 |
| 蓝图的 `IsWithin ExplodeDistance` 用了 Alpha 估算距离 | 把判定搬进 C++ `Tick` | 症状完全不变 |
| 爆炸位置应该挪到 `Finished` 之后 | — | **被直接否决**：`Finished` 时火球已贴在角色身上，爆炸位置全错 |

★ 第三个是明显的错，记下来提醒自己：**改之前先想清楚「这一刻物体在哪」**。
Timeline 结束 = 火球已到达终点，这时候爆炸等于炸在自己脚下。

★ 前两个假设错的共同原因：都在**判定逻辑**里找问题，而真正错的是**判定的输入**。

### 81.4 真正的根因：客户端火球的位置是「显示用」的

`AMy_ProjectileActor::OnSphereOverlap` 第一行：

```cpp
if (!HasAuthority()) return;
```

这一行决定了客户端火球**从不参与判定**。它的位置纯粹用来渲染。

| 版本 | 客户端火球的职责 | 位置不准的后果 |
|---|---|---|
| Multicast 版 | 只负责**播** | 无影响（判定在服务器） |
| Cue 版 | 负责**判** | 直接判错 |

**同一份数据，责任变了，容错空间就没了。** 这就是「同样代码，一个行一个不行」的全部原因。



### 81.5 客户端位置为什么天生滞后

`AMy_FireBall::BeginPlay`：

```cpp
if (HasAuthority())
{
    StartOutgoingTimeline();
}
```

位移不是 `ProjectileMovementComponent`，而是蓝图 Timeline。客户端要等 `OnRep_ApexLocation`
才开播，而且是从 Timeline 的 **0 秒**重新播。所以客户端的整条轨迹**整体向后平移一个网络单程**。

时间轴上于是出现两条错开的线：

```
服务器  ●────────────────────────●   T：爆炸 + Destroy()
客户端      ●────────────────────────●╎╌╌●   本该到达爆炸距离
                                     ↑
                               Destroy 复制到达
```

- 客户端火球走到爆炸距离：`T + 一个单程`
- 销毁指令到达客户端：`T + 一个单程`

**两个延迟几乎相等 → 变成抢跑。** 而销毁几乎必胜：

```
UWorld::Tick
  NetDriver->TickDispatch()      ← 收到销毁包，立刻 Destroy()，标记 pending kill
  TG_PrePhysics 的 Actor Tick    ← 火球 Tick 在这里，但它已经不存在了
```

**同一帧内网络更新永远排在 Actor Tick 前面。** 销毁包一到，火球连判断的机会都没有。

★ 推论：PIE 里偶尔能成 1~2 颗是**假象**。真实网络 80ms ping 下基本 0 颗，150ms 下必输。
这个方案不是「没调好」，是结构上不成立。

★ 玩家移动时偶尔能触发，是因为 `ReturnToActor` 位置在客户端也在变，距离曲线被扰动，
偶尔提前跌破阈值。**这是时序噪声，不是逻辑对。**



### 81.6 关键发现：`ExecuteGameplayCueOnActor` 根本不是 local cue

之前用的蓝图函数一直是 `ExecuteGameplayCueOnActor`，从没出过问题。读源码才明白原因
（`GameplayCueFunctionLibrary.cpp:25`，注释是 Epic 自己写的）：

```cpp
UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);
if (ASC)
{
    // The actor has an ability system so the event will fire on authority only and will be replicated.
    if (Target->GetLocalRole() == ROLE_Authority)
    {
        ASC->ExecuteGameplayCue(GameplayCueTag, Parameters);
    }
}
else
{
    // The actor does not have an ability system so the event will only be fired locally.
    UGameplayCueManager::ExecuteGameplayCue_NonReplicated(Target, GameplayCueTag, Parameters);
}
```

目标身上有 ASC（Aura 角色都有）→ **只在服务器执行，然后复制**。
客户端调用被 `if (Target->GetLocalRole() == ROLE_Authority)` 挡掉，静默返回。

再往下 `ASC->ExecuteGameplayCue` → `UGameplayCueManager::FlushPendingCues()`：

```cpp
if (bHasAuthority)
{
    RepInterface->ForceReplication();
    RepInterface->Call_InvokeGameplayCueExecuted_WithParams(...);   // RPC
}
else if (bLocalPredictionKey)
{
    // 只有本地预测 key 才在本地播
}
```

而这个 RPC 的声明（`AbilitySystemComponent.h:848`）：

```cpp
UFUNCTION(NetMulticast, unreliable)
void NetMulticast_InvokeGameplayCueExecuted_WithParams(...);
```

**结论：`ExecuteGameplayCueOnActor` 本质就是一个 NetMulticast RPC，只是穿了 GameplayCue 的马甲。**
它和 `MulticastPlayImpactEffects` 是同一个机制 —— 服务器判定、广播、客户端被动接收。
所以它不会有位置滞后问题，因为它压根不让客户端做判定。



### 81.7 `net.MaxRPCPerNetUpdate` 的真实作用域

一直以为「Unreliable RPC 一帧只能发几个」，查源码才发现限定条件很具体。

限流点：`DataReplication.cpp:2122` `FObjectReplicator::QueueRemoteFunctionBunch`

```cpp
// This is a pretty basic throttling method - just don't let same func be called more than
// twice in one network update period.
if (++RemoteFuncInfo[InfoIdx].Calls > CVarMaxRPCPerNetUpdate.GetValueOnAnyThread())
{
    return;   // 丢弃，不排队
}
```

`RemoteFuncInfo` 挂在 `FObjectReplicator` 上 → 计数维度是三个条件的交集：

| 维度 | 含义 |
|---|---|
| 同一个对象 | 每个 Actor / 组件各算各的 |
| 同一个函数 | 按 `Func->GetFName()` 分组 |
| 同一个 net update | 每次 flush 后 `RemoteFuncInfo.Empty()` 清零 |

生效范围：`NetDriver.cpp:2237`

```cpp
case ERemoteFunctionSendPolicy::Default:
    QueueBunch = (!Bunch.bReliable && Function->FunctionFlags & FUNC_NetMulticast);
    break;
```

**只有 `Unreliable` + `NetMulticast` 才被限流。**

| RPC 声明 | 走 QueueBunch | 受限 |
|---|---|---|
| `NetMulticast, Reliable` | 否 | 不受限 |
| `NetMulticast, Unreliable` | 是 | 受限（默认 2） |
| `Server` / `Client` RPC | 否 | 不受限 |

★ 本项目 `Config/DefaultEngine.ini:2` 设了 `net.MaxRPCPerNetUpdate=10`（教程要求改的）。
这只在走 Unreliable Multicast 时才有意义，其他路径读都读不到。

★ 一个反直觉的推论：

> **每颗火球自己发自己的 Multicast RPC，各自独立计数，反而不受限。**
> **统一从 ASC 发 cue，12 颗球全部挤进同一个计数，反而会被丢掉一部分。**

`ExecuteGameplayCueOnActor` 的 RPC 发在 ASC（PlayerState）身上，12 颗球共用一条计数。
默认值 2 时只有 2 颗有特效。现在这套「每球各自 Multicast」的写法在这个维度上恰好最优。

### 81.8 local cue 的正确使用前提

`ExecuteGameplayCue_NonReplicated` 的存在意义不是「省 RPC 的通用手段」，
而是「当我已经确定这件事发生了，只想本地播个表现」。

它的前提只有一条：**触发点在每端是天然同步的**。

| 触发点 | 各端同步？ | 合适？ |
|---|---|---|
| AnimNotify（动画通知） | 同步，AnimBP 各端同时播 | 合适（引擎自己就这么用，`AnimNotify_GameplayCue.cpp:85`） |
| GE 里配 GameplayCue | 同步，服务器授权、客户端收同一个 GE | 最主流用法 |
| 技能预测激活 | 同步，本地预测 + 服务器确认 | 合适 |
| **客户端火球的距离判定** | **不同步，位置滞后一个单程** | **本次踩的坑** |

### 81.9 回滚清单

```
git checkout -- \
  Content/MyBlueprints/.../My_BP_FireBall.uasset \
  Source/Aura/Private/My_AbilityActor/My_FireBall.cpp \
  Source/Aura/Private/My_AuraGamePlayTags_Singleton.cpp \
  Source/Aura/Public/My_AbilityActor/My_FireBall.h \
  Source/Aura/Public/My_AuraGamePlayTags_Singleton.h
```

`My_GC_FireBlast_Explosion.uasset` 为未跟踪文件，直接删除。
两个无关资产改动（`My_GE_CoolDown_FireBlast`、`My_WBP_SpellGloble`）**保留不动**。

★ 回滚前先 `git status` 分类，别把无关改动一起 checkout 掉。

### 81.10 结论：什么时候该用哪种

| 需求 | 用什么 | 理由 |
|---|---|---|
| 一次性技能表现（火球爆炸、命中） | **Reliable Multicast** | 服务器判定，不受限流，量小 |
| 高频 / 多目标的持续表现 | **GE 触发 GameplayCue** | 完全不占 RPC 通道 |
| 客户端预测的表现 | local cue | 触发点是预测事件，各端同步 |
| 动画驱动的表现 | `AnimNotify_GameplayCue` | 动画进度各端一致 |
| 一批同帧表现 | **一个 RPC 传位置数组** | 1 次调用，无限个特效 |

★ 判断标准只有一句话：

> **这个触发事件，客户端和服务器是不是同一时刻、同一个依据？**
> 不是 → 不能让客户端自己判定 → 用 Multicast 或 GE。
> 是 → local cue 可以放心用。

★ 另一个值得记住的：**教程很多内容是在单机 PIE 下验证的，延迟接近 0，这类问题不会暴露。**
多客户端一测就出来了 —— 这不是坏事，是暴露得早。

### 还没做

- `net.MaxRPCPerNetUpdate` 保持 10 还是恢复默认 2（当前没有依赖 Unreliable Multicast 的地方，理论上可以恢复）
- Burn debuff（后续章节）是 local cue 的主场，到那时再回来验证这一章的结论

---

## 八十二、主菜单与存档界面：MVVM 的来龙去脉与适用边界（★）

这一章把 UI 的两代写法摆在一起对比：前面所有界面用的是自己搭的 `WidgetController`，
存档界面开始用 Epic 官方的 MVVM 插件。**两者不是「新旧替换」关系，是「手搓 vs 官方积木」**。

### 82.1 本章做了什么

| 部分 | 内容 |
|---|---|
| 地图 | 新增 `MainMenu.umap`、`LoadMenu.umap`，`GameDefaultMap` 改为 `MainMenu` |
| 界面资产 | `My_WBP_MainMenu`、`My_WBP_Title`、`My_WBP_LoadMenu`、三个槽位 WBP（Vacant / Taken / EnterName） |
| C++ | `MVVM_LoadScreen`、`MVVM_LoadSlot`（`UMVVMViewModelBase` 子类） |
| HUD | `ALoadScreenHUD` 创建并持有 `UMVVM_LoadScreen` |

插件依赖在 `Aura.uproject` 里已开：`ModelViewViewModel`。

### 82.2 WidgetController 与 MVVM 的实际差别

| 维度 | `WidgetController`（之前） | MVVM（存档界面） |
|---|---|---|
| 数据载体 | 持有 ASC / AttributeSet 强引用 | 纯 UObject，只装显示数据 |
| 通知方式 | 手写 `DECLARE_DYNAMIC_MULTICAST_DELEGATE` + `Broadcast` | `FieldNotify` 说明符，UHT 生成描述符 |
| 接线位置 | 蓝图 Event Graph，手连 `Bind Event` | Widget 的 **View Bindings** 面板，填字段路径 |
| 解绑 | 自己管，忘了就是悬空指针 | 引擎自动，Widget 销毁即解绑 |
| 值未变化 | 照样刷一遍 | 直接跳过 |
| 双向绑定 | 没有 | `TwoWay` 一行 |
| 编辑器预览 | 不能 | 能（Design Time View Model） |

### 82.3 ★ FieldNotify 到底做了什么

关键在 `MVVMViewModelBase.h:27` 的 `SetPropertyValue`：

```cpp
template<typename T, typename U>
bool SetPropertyValue(T& Value, const U& NewValue, UE::FieldNotification::FFieldId FieldId)
{
    if (Value == NewValue) { return false; }   // ★ 值没变直接返回
    Value = NewValue;
    BroadcastFieldValueChanged(FieldId);
    return true;
}
```

`UE_MVVM_SET_PROPERTY_VALUE(MemberName, NewValue)` 就是这个模板的包装。
所以 `MVVM_LoadSlot::SetPlayerName` 一行就够：

```cpp
void UMVVM_LoadSlot::SetPlayerName(FString InPlayerName)
{
    UE_MVVM_SET_PROPERTY_VALUE(PlayerName, InPlayerName);
}
```

**和 `Broadcast()` 的实质区别**：委托广播是无条件刷，FieldNotify 是「变了才通知」。
血条这种每帧都在变的 UI，差别明显。

### 82.4 MVC / MVP / MVVM 的引用方向

那句话说「十个架构师讨论 MVC 会得到十二种意见」，吵的其实是**引用方向**：

| 模式 | 谁持有谁的引用 | 特点 |
|---|---|---|
| MVC | Controller → View（直接持有） | Controller 知道界面细节，耦合紧 |
| MVP | View ↔ Presenter（通过接口） | View 只认接口，Presenter 不认控件 |
| MVVM | View → ViewModel（单向依赖） | ViewModel 完全不知道 View 存在 |

★ **Aura 那套严格说不是 MVC，是 MVP / 手写 ViewModel。**
证据：`My_OverlayWidgetController` 的成员是 ASC / AttributeSet / PC / PS，**一个 Widget 指针都没有**。
它只 `Broadcast`，谁在听、听了干什么一概不管 —— 这是 Presenter 的特征，不是 MVC。
教程起名带 `Controller` 只是为了对初学者友好。

### 82.5 UE 版本演进（本机核实）

| 版本 | 状态 | 证据 |
|---|---|---|
| 5.0 | **完全没有** | `/d/UE Engine/UE_5.0/Engine/Plugins` 下搜 `*ViewModel*` 零结果 |
| 5.1 | 以「UMG Viewmodel（测试版）」引入 | 官方说明：不建议在发布项目中使用 |
| 5.2 | 改名 `ModelViewViewModel`，仍是 Beta | `.uplugin` 里 `IsBetaVersion: true` + `IsExperimentalVersion: true` + `EnabledByDefault: false` |

★ 所以「以前 MVC、后来 MVVM」的准确说法是：
**以前引擎不提供任何 UI 数据框架，教程自己搭了一套；后来 Epic 把 MVVM 做成了插件。**
变的是「谁提供」，不是「哪种模式更对」。

### 82.6 工程里的实际结构

比教程那张抽象图多一层聚合：

```
WBP_LoadScreen        ⟷  MVVM_LoadScreen（持有 3 个 LoadSlot）
WBP_LoadSlot_0/1/2    ⟷  MVVM_LoadSlot_0/1/2（各自独立）
                              ↓
                       ULoadScreenSaveGame（同一份）
```

`MVVM_LoadScreen::InitializeLoadSlots` 里 `NewObject<UMVVM_LoadSlot>(this, LoadSlotViewModelClass)`。

★ 这里藏着 MVVM 与 MVC 最本质的区别之一：
**ViewModel 是一个类，可以 new 出任意多个实例**；而传统 Controller 通常和 Widget 一对一写死。
右边那张图能画成「三个一样的齿轮」，正是因为它们是同一个类的三个实例。



### 82.7 ★★ 回写不靠绑定，靠函数调用

这是最容易误解的一点。属性加点看起来「没有双向绑定怎么把值给 Model」，
实际上**回写从来不需要绑定，只需要一个能调用的函数**。

完整链路：

```cpp
// ① 界面点加号 → WidgetController（只是转发）
void UMy_AttributeMenuWidgetController::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
    GetAuraASC()->UpgradeAttribute(AttributeTag);
}

// ② 本地检查点数
void UMy_AuraAbilitySystemComponent::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
    if (IMy_PlayerInterface::Execute_GetAttributePointFormPlayerState(GetAvatarActor()) > 0)
    {
        ServerUpgradeAttribute(AttributeTag);   // ③ Server RPC
    }
}

// ④ 服务器执行：发事件 + 扣点
void UMy_AuraAbilitySystemComponent::ServerUpgradeAttribute_Implementation(const FGameplayTag AttributeTag)
{
    if (IMy_PlayerInterface::Execute_GetAttributePointFormPlayerState(GetAvatarActor()) <= 0) return;
    FGameplayEventData EventData;
    EventData.EventTag = AttributeTag;
    EventData.EventMagnitude = 1.f;
    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActor(), AttributeTag, EventData);
    IMy_PlayerInterface::Execute_AddToAttributePoint(GetAvatarActor(), -1);
}
```

**去程是纯函数调用 + Server RPC，一个绑定都没有。**
回程才是广播：AttributeSet 变化 → `PostGameplayEffectExecute` → `OnAttributeChanged.Broadcast` → UI 刷新。

★ **两笔独立的账，缺一不可：**

| | 谁在改 | 改什么 | 靠什么生效 |
|---|---|---|---|
| 加属性 | `SendGameplayEventToActor` → `My_GE_EventBaseEffect` | `AttributeSet` 里的 Strength / Vigor | GE 的 modifier |
| 扣点数 | `AddToAttributePoint(-1)` | `PlayerState` 里的 `AttributePoint` 余额 | 直接 `+=` |

只做第一笔 → 可以无限加点；只做第二笔 → 点数白花。

### 82.8 单向数据流 + 权威回显

```
UI 只发意图  →  服务器改数据  →  数据变化触发广播  →  UI 被动刷新
```

**UI 从来不自己改值，也从来不自己算结果。** 发出去的是请求，收回来的是事实。

★ **为什么联机游戏不能用双向绑定做这件事：**

假设把 `AttributePoint` 双向绑到界面。玩家点一下加号，客户端 VM 立刻从 3 变 2，界面显示 2。
但服务器可能拒绝（点数不够 / 包丢了 / 防作弊拦下）—— **界面显示 2，服务器还是 3，玩家看到假数据。**

更严重的是：双向绑定意味着客户端**有直接改这个字段的能力**，
那 `if (AttributePoint > 0)` 这个检查就成了摆设。

**双向绑定在服务器权威的数据上是反模式。**

### 82.9 双向绑定的适用边界

关键在于：**按钮没有「值」可以绑。** 它只有按下/弹起，表达的是一个**请求**，不是一个状态。

请求只能靠调用函数传递。

| 场景 | 该用吗 |
|---|---|
| 输入框（存档名） | **用**，输入内容要写回 VM |
| 音量 / 灵敏度滑条 | **用**，本地设置，不需服务器确认 |
| 开关（垂直同步、显示血条） | **用**，同上 |
| 属性点 / 技能点加点 | **不用**，服务器权威 |
| 血条 / 蓝条 | **不用**，`OneWayToDestination` 纯展示 |

判断标准一句话：**这个值改了之后，需不需要服务器点头？需要就不用双向绑定。**

★ 教程的 MVVM 自己也是这么做的 —— `MVVM_LoadScreen` 里
`NewSlotButtonPressed` / `NewGameButtonPressed` / `SelectSlotButtonPressed` / `DeleteButtonPressed` /
`PlayButtonPressed` **全是 `BlueprintCallable` 普通函数**，跟 `UpgradeAttribute` 一模一样。
双向绑定只用在那三个纯显示字段上。

原因是 **UE 的 UMG Viewmodel 插件没有 Command 机制**（不像 WPF 的 `ICommand`）。
所以在 UE 里，MVVM 对「按钮触发逻辑」这件事零改进。



### 82.10 SendGameplayEventToActor 与事件分发

```cpp
// AbilitySystemBlueprintLibrary.cpp:25
void UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(AActor* Actor, FGameplayTag EventTag, FGameplayEventData Payload)
{
    if (::IsValid(Actor))
    {
        UAbilitySystemComponent* ASC = GetAbilitySystemComponent(Actor);
        if (ASC != nullptr && IsValidChecked(ASC))
        {
            FScopedPredictionWindow NewScopedWindow(ASC, true);
            ASC->HandleGameplayEvent(EventTag, &Payload);   // ★ 真正干活的是这句
        }
    }
}
```

它自己不做逻辑，全部转交 `HandleGameplayEvent`（`AbilitySystemComponent_Abilities.cpp:2237`）。
后者同时走三条路：

| 路径 | 谁在用 |
|---|---|
| `GameplayEventTriggeredAbilities` | 能力里配了 `AbilityTriggers` 的 |
| `GenericGameplayEventCallbacks` | **`WaitGameplayEvent` 走这条** |
| `GameplayEventTagContainerDelegates` | 按标签容器过滤的委托 |

★ 还有一个细节：第一条路是 `while (CurrentTag.IsValid())` 循环，
**会沿标签父级逐层向上找**（`RequestDirectParent()`）。
所以配一个监听 `Attribute` 的粗粒度能力，能收下所有属性变化。

**工程里的监听者是 `My_GA_ListenForEvent`**，从资产里读出的监听标签：

```
My_Attribute.Primary.Strength
My_Attribute.Primary.Intelligence
My_Attribute.Primary.Resilience
My_Attribute.Primary.VIgor
My_Attribute.Meta.IncomingXP
```

因为 `WaitGameplayEvent` 的参数是**单个** `FGameplayTag`，所以蓝图里挂了 5 个节点，
`Event Received` 都连到同一个自定义事件，再 Apply `My_GE_EventBaseEffect`。

★ 一个 GE 服务 4 个属性：`My_GE_EventBaseEffect` 里每个属性一条 modifier，
magnitude 用 `SetByCaller`，标签就是该属性自己的 tag。
事件带的 `EventTag` 对应哪条，哪条拿到 `EventMagnitude`，其余是 0。

★ **两个坑：**
1. `SendGameplayEventToActor` **不是 RPC**，谁调就在谁那边执行。
   所以必须写在 `ServerUpgradeAttribute_Implementation` 里；写在客户端只会本机分发，服务器收不到。
2. `EventMagnitude = 1.f` 是「每次加 1 点」，不是「我总共有几点」。



### 82.11 AddToAttributePoint 改的是余额，不是属性

```cpp
void AAura_Character::AddToAttributePoint_Implementation(int32 InAttributePoint)
{
    AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
    check(AuraPlayerState);
    AuraPlayerState->AddAttributePoint(InAttributePoint);
}

void AMy_AuraPlayerState::AddAttributePoint(int32 number)
{
    AttributePoint += number;                            // ★ 先改数据
    OnAttributePointChanged.Broadcast(AttributePoint);   // 再通知界面
}
```

`AttributePoint` 是 `ReplicatedUsing = OnRep_AttributePoint` 的复制属性。

★ **`Broadcast` 和 `OnRep` 都写一遍不是重复，是两个场合的入口：**

| 入口 | 在哪执行 | 刷谁的 UI |
|---|---|---|
| `AddAttributePoint` 里的 `Broadcast` | 只在服务器 | 服务器自己的 UI |
| `OnRep_AttributePoint` 里的 `Broadcast` | 客户端收到复制时 | 客户端 UI |

服务器调 `Broadcast` 时，客户端一行代码都不会执行。客户端唯一入口就是 `OnRep`。
这就是 PlayerState 里所有数值（XP / Level / AttributePoint / SpellPoint）都写成
「`ReplicatedUsing` + `OnRep` 里再广播一次」的原因。

★ **为什么属性点不放进 AttributeSet：**
它不参与任何 GE 计算，不需要曲线、不需要 `BaseValue` / `CurrentValue` 双值结构，只是个计数器。
而且放在外面还有个好处 —— **GE 改不了它**，只有明确调 `AddToAttributePoint` 的代码能改。

### 82.12 坑与待办

| 问题 | 说明 |
|---|---|
| **`Aura.Build.cs` 缺模块** | `PublicDependencyModuleNames` 里没有 `"ModelViewViewModel"`，`.uproject` 的 `AdditionalDependencies` 不参与链接，编译会报找不到 `MVVMViewModelBase.h` |
| **World Settings 的 GameMode** | 新建地图忘了设会退回 `GlobalDefaultGameMode`（现在是 `GameModeBase`），角色没有 ASC、技能全失效。`MainMenu.umap` 走 `GameModeBase` 是刻意的 |
| 两笔账没有事务性 | 先发事件加属性、再扣点，中间若被免疫 buff 挡掉，属性没加但点扣了。正式项目应改成同一函数内一起成功/回滚 |

### 82.13 一句话总结

> **MVVM 优化的是「同一个值在两处保持一致」，不是「把一次点击变成一次数据变更」。**
> 属性加点这条链路是「点击 → 命令 → 服务器改权威数据 → 广播回显」，结构上就是对的，
> MVVM 换不掉其中任何一环。真要减少重复劳动，改的是显示那一半（View Bindings 替掉手连委托）。

---

## 八十三、读档界面的 ViewModel 装配：3 个槽位、Manual 模式与编译依赖（★）

第 82 章讲的是「MVVM 是什么」，这一章讲「怎么把 3 个槽位的 VM 真正装到界面上」。
本轮产出的是骨架：HUD 造 1 个 `LoadScreen` VM，它内部再造 3 个 `LoadSlot` VM，
父 Widget 按 index 取出来，逐个塞给子 Widget。

### 83.1 本轮产出

| 文件 | 作用 |
|---|---|
| `My_LoadScreenHUD.h/.cpp` | 创建并持有 `LoadScreenViewModel`，创建 Widget 并调初始化钩子 |
| `My_MVVM_LoadScreen.h/.cpp` | 持有 3 个槽位 VM，提供 `GetLoadSlotViewModelByIndex` |
| `My_MVVM_LoadSlot.h/.cpp` | 槽位 VM（目前是空类，字段待补） |
| `My_LoadScreenWidget.h/.cpp` | 给蓝图开一个初始化钩子 |
| `My_BP_LoadScreenHUD` | 配 `LoadScreenWidgetClass` / `LoadScreenViewModelClass` |
| `My_BP_LoadScreenViewModel` / `My_BP_LoadSlotViewModel` | 两个 VM 的蓝图子类 |
| `My_WBP_LoadScreen` / `My_WBP_LoadSlot_*` | 界面资产 |

### 83.2 三层装配顺序

```cpp
void AMy_LoadScreenHUD::BeginPlay()
{
	Super::BeginPlay();

	LoadScreenViewModel = NewObject<UMy_MVVM_LoadScreen>(this, LoadScreenViewModelClass);
	LoadScreenViewModel->InitializeLoadSlots();

	LoadScreenWidget = CreateWidget<UMy_LoadScreenWidget>(GetWorld(), LoadScreenWidgetClass);
	LoadScreenWidget->AddToViewport();
	LoadScreenWidget->BluePrintInitializeWidget();
}
```

顺序是硬约束：

1. 先有 VM（数据容器）
2. 再让 VM 造出 3 个子 VM（`InitializeLoadSlots`）
3. 再创建 Widget（`AddToViewport` 会触发蓝图的 `Event Construct`）
4. 最后调钩子，让蓝图去 `SetViewModel`

**第 4 步必须在第 2 步之后**：否则蓝图调 `GetLoadSlotViewModelByIndex` 时 `LoadSlots` 还是空的，
`FindChecked` 会直接触发 `check` 崩溃。

### 83.3 为什么用 TMap 而不是数组

```cpp
UPROPERTY()
TMap<int32, UMy_MVVM_LoadSlot*> LoadSlots;

UMy_MVVM_LoadSlot* UMy_MVVM_LoadScreen::GetLoadSlotViewModelByIndex(int32 Index)
{
	return LoadSlots.FindChecked(Index);
}
```

`TArray` 也能用，但 `TMap` 的 key 是「存档槽位编号」而不是「第几个元素」。
以后槽位顺序变了（比如按最近存档时间排序），数组下标就不可靠了，key 不会。

**注意 `FindChecked` 的代价**：index 越界会触发 `check`，编辑器里直接崩。
蓝图那边如果传了 `3` 就会炸。想稳一点可以换成：

```cpp
UMy_MVVM_LoadSlot* UMy_MVVM_LoadScreen::GetLoadSlotViewModelByIndex(int32 Index) const
{
	if (UMy_MVVM_LoadSlot* const* Found = LoadSlots.Find(Index))
	{
		return *Found;
	}
	return nullptr;
}
```

教程版也是 `FindChecked`，这里保持一致，但要知道风险在哪。

### 83.4 三个槽位为什么必须三个 VM

`InitializeLoadSlots` 里 `NewObject` 了三次，每次传同一个 `LoadSlotViewModelClass`：

```cpp
LoadSlot_0 = NewObject<UMy_MVVM_LoadSlot>(this, LoadSlotViewModelClass);
LoadSlots.Add(0, LoadSlot_0);
LoadSlot_1 = NewObject<UMy_MVVM_LoadSlot>(this, LoadSlotViewModelClass);
LoadSlots.Add(1, LoadSlot_1);
LoadSlot_2 = NewObject<UMy_MVVM_LoadSlot>(this, LoadSlotViewModelClass);
LoadSlots.Add(2, LoadSlot_2);
```

**同一个类 × 3 个实例**，不是 3 个类。

如果只用一个 VM 管三个槽位，字段就得是数组，而 View Bindings 面板里写不了 `PlayerNames[Index]`，
三个槽位会显示同一份数据。拆开之后，`WBP_LoadSlot` 只写一份绑定，三个实例各读各的。

这也是 MVVM 最核心的复用模式：**同一份界面蓝图 × N 个实例，每个实例绑自己的 VM 实例**。

### 83.5 Manual 模式：源码里会自动生成 Setter

Widget 的 MVVM 面板里 `Creation Type` 选 **Manual**，意思是「VM 实例由外部给」。
源码 `MVVMViewBlueprintCompiler.cpp`：

```cpp
const bool bCreateSetterFunction =
    ViewModelContext.bCreateSetterFunction
    || ViewModelContext.CreationType == EMVVMBlueprintViewModelContextCreationType::Manual;
```

**选 Manual 会自动生成 `Set<属性名>` 函数**，这就是蓝图里能拖出 `Set My_BP_LoadSlotViewModel` 的原因。
同时属性本身只在没有 Setter 时才被标记为只读：

```cpp
if (SourceContext.BlueprintSetter.IsEmpty())
{
    NewProperty->SetPropertyFlags(CPF_BlueprintReadOnly);
}
```

所以「Manual 只能 Get 不能 Set」是错觉 —— 前提是**蓝图重新编译过**，Setter 才会生成出来。

### 83.6 CreationType 四种模式

| 模式 | 谁创建 | 从哪取 | 生命周期 |
|---|---|---|---|
| **Manual** | 你自己 | Widget 上的属性，手动 Set | 你决定 |
| **Create Instance** | 插件 | `NewObject`，Outer 是 Widget | 跟 Widget |
| **Global View Model Collection** | 别处注册 | `UMVVMSubsystem` 全局集合 | 注册者 |
| **Property Path** | 别处 | 从 Widget 出发按路径求值 | 属性所属对象 |

本轮的选择：

- `My_WBP_LoadSlot_Vacant` → **Manual**（VM 由父 Widget 递进来）
- `My_WBP_LoadScreen` → **PropertyPath**（路径指向 `FindLoadScreenViewModel`，从 HUD 取）

两种都能用，区别是 Manual 需要一行 `Set` 节点，PropertyPath 在求值那一刻自己去拿。

**不要用 Create Instance**：HUD 已经 `NewObject` 了一个 VM，
插件再在 Widget 内部 new 一个，两边不是同一个对象，`LoadData` 填的和界面绑的会对不上。

### 83.7 ★ BlueprintImplementableEvent + BlueprintCallable 的分工

`My_LoadScreenWidget` 只有一行有效代码：

```cpp
UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
void BluePrintInitializeWidget();
```

两个说明符不是重复，对应蓝图里两种不同的节点：

| 说明符 | 生成的标志位 | 编辑器判定 | 蓝图里得到 |
|---|---|---|---|
| `BlueprintImplementableEvent` | `FUNC_BlueprintEvent` | `CanKismetOverrideFunction` | 红色「事件」节点（实现） |
| `BlueprintCallable` | `FUNC_BlueprintCallable` | `CanUserKismetCallFunction` | 蓝色「函数」节点（调用） |

生成的 UFunction 标志是 `0x0C020800`，正好包含这两个位。

**C++ 为什么能调**：UHT 在 `.gen.cpp` 里生成了转发体，走反射：

```cpp
void UMy_LoadScreenWidget::BluePrintInitializeWidget()
{
	ProcessEvent(FindFunctionChecked(NAME_UMy_LoadScreenWidget_BluePrintInitializeWidget), NULL);
}
```

所以头文件里只写声明、不写实现，链接也不会报错 —— 实现是 UHT 生成的。

代价是**反射调用比普通虚函数慢一到两个数量级**，别放 Tick 里。

### 83.8 踩坑：Build.cs 缺模块

`.uproject` 的 `AdditionalDependencies` 里写了 `ModelViewViewModel`，
但那只影响 IDE 生成工程文件，**不参与实际编译**。

`Aura.Build.cs` 的 `PublicDependencyModuleNames` 必须单独加：

```csharp
PublicDependencyModuleNames.AddRange(new string[] {
    "Core", "CoreUObject", "Engine", "InputCore",
    "EnhancedInput", "GameplayAbilities", "ModelViewViewModel"
});
```

不加的表现是：UHT 阶段能过（UHT 有自己的一套头文件搜索），
但 C++ 编译时报 `Cannot open include file: 'MVVMViewModelBase.h'`。
**UHT 过了不代表编译过了**，这是最容易误判的地方。

### 83.9 待办

| 项 | 说明 |
|---|---|
| `My_MVVM_LoadSlot` 的字段 | `PlayerName` / `PlayerLevel` / `MapName` / `LoadSlotName` / `SlotIndex` / `SlotStatus`，全部要挂 `FieldNotify, Setter, Getter` |
| `InitializeLoadSlots` 补 `LoadSlotName` / `SlotIndex` | 现在只 Add 进 Map，槽位自己不知道自己是谁 |
| `LoadData()` | 从 `SaveGame` 读数据搬进 VM，目前完全没有 |
| 按钮回调 | `NewSlotButtonPressed` / `SelectSlotButtonPressed` 等 |
| `FindChecked` 换 `Find` | 防止蓝图传越界 index 崩编辑器 |

## 八十四、BlueprintImplementableEvent：一个钩子为什么能「实现两次」（★）

这一章只解决一个困惑：`BluePrintInitializeWidget()` 在蓝图里出现了好几次，
到底是重复实现，还是别的什么。

### 84.1 本轮产出

| 文件 | 改动 |
|---|---|
| `My_MVVM_LoadScreen.h/.cpp` | 新增 `NewGameButtonPressed` / `NewSlotButtonPressed` / `TakenSlotButtonPressed` 三个蓝图入口 |
| `My_MVVM_LoadSlot.h/.cpp` | 新增 `OnSetWidgetSwitcherIndex` 委托与 `InitializeSlot()` |
| `My_WBP_LoadSlot_WidgetSwitcher` | `Initialize Slot(Target)` 中转函数，5 个 Sequence 分支 |
| `My_WBP_LoadScreen` | `Blue Print Initialize Widget` 里对 3 个子控件各调一次 `Initialize Slot` |

### 84.2 声明的语义

```cpp
UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
void BluePrintInitializeWidget();
```

两个宏各管一件事，互不替代：

| 宏 | 管什么 |
|---|---|
| `BlueprintImplementableEvent` | 告诉 UHT：**C++ 不写实现体**，函数体由蓝图提供 |
| `BlueprintCallable` | 告诉 UHT：蓝图里也可以**主动调用**这个函数 |

少了 `BlueprintCallable`，蓝图只能「实现」它，不能在别处「调用」它。
少了 `BlueprintImplementableEvent`，C++ 就必须自己写实现体，蓝图只能覆盖，那是 `BlueprintNativeEvent`。

UHT 生成的东西本质是：

```cpp
// 简化示意
virtual void BluePrintInitializeWidget()
{
	ProcessEvent(FindFunctionChecked(FName("BluePrintInitializeWidget")), nullptr);
}
```

`ProcessEvent` 会去问对象的**实际蓝图类**：「你有没有这个函数的实现？有就执行。」
这就是它能按对象类型分派的原因。

### 84.3 三种 UFUNCTION 形态对比

| 写法 | C++ 实现体 | 蓝图可覆盖 | 蓝图可调用 |
|---|---|---|---|
| `BlueprintImplementableEvent` | 无 | 是 | 否 |
| `BlueprintImplementableEvent, BlueprintCallable` | 无 | 是 | 是 |
| `BlueprintNativeEvent` | 有（`XXX_Implementation`） | 是 | 否 |

`BlueprintNativeEvent` 的坑：C++ 侧实现体要写成 `XXX_Implementation()`，
蓝图没覆盖时，调 `XXX()` 会自动回落到 `_Implementation`。

### 84.4 一份声明，N 份实现

类关系（从 uasset 里读出来的，不是猜的）：

```
UMy_LoadScreenWidget（C++，只声明 BluePrintInitializeWidget）
  └─ My_WBP_LoadScreen_Base（蓝图）
       ├─ My_WBP_LoadScreen
       ├─ My_WBP_LoadSlot_WidgetSwitcher
       ├─ My_WBP_LoadSlot_Vacant
       ├─ My_WBP_LoadSlot_EnterName
       └─ My_WBP_LoadSlot_Taken
```

每个子类打开时，UE 都会自动生成一个 `Event Blue Print Initialize Widget` 节点。
不连线等于空实现，连线就是这个子类自己的实现。

C++ 只写一次调用：

```cpp
LoadScreenWidget = CreateWidget<UMy_LoadScreenWidget>(GetWorld(), LoadScreenWidgetClass);
LoadScreenWidget->BluePrintInitializeWidget();
```

`LoadScreenWidgetClass` 配的是 `My_WBP_LoadScreen`，所以只有 LoadScreen 那一份执行。
Vacant / EnterName / Taken 里那几份**不会**因为这句被调到。

结论：不是「实现两次」，是「父类声明一次，每个子类各有一份，运行时按对象实际类型挑一份」。
这是继承加多态，跟重复代码是两件事。

### 84.5 为什么需要这个钩子，而不是用 Construct

`CreateWidget` 内部就会执行蓝图的 `Event Construct`。那时候：

- VM 刚 `NewObject` 出来，`InitializeLoadSlots` 可能刚跑完
- Widget 还没 `AddToViewport`
- 槽位控件还什么都不知道

而且 `Construct` 每次 `AddToViewport` 都会重跑，不适合放装配这种一次性动作。

所以需要一个明确的时刻：「C++ 这边准备好了，蓝图你可以来拿了」。这就是钩子的作用。

### 84.6 最容易看错的地方：`Initialize Slot` 不是它

| | `Blue Print Initialize Widget` | `Initialize Slot` |
|---|---|---|
| 来源 | C++ 声明 | `My_WBP_LoadSlot_WidgetSwitcher` 上的蓝图函数 |
| 参数 | 无 | `Target`（要初始化的子控件） |
| 谁调 | C++ HUD，1 次 | LoadScreen 的 BPIW，3 次 |
| 干什么 | 界面初始化入口 | 给某个槽位塞 VM |

判断函数归属看节点副标题：`Target is X` 里的 X 就是声明这个函数的类。
紫色节点有两种可能：函数入口（函数体那个带 Entry 的节点），或者覆盖父类函数。

### 84.7 完整链路

```
HUD 造 ScreenVM → InitializeLoadSlots 造 3 个 SlotVM → CreateWidget → AddToViewport
  → BPIW（C++ 敲门）
    → LoadScreen.BPIW：Switch 0/1/2 取出 3 个子控件，各调一次 Initialize Slot
      → WidgetSwitcher.Initialize Slot(Target)：
          Then 0  Set Target.SlotIndex
          Then 1  Set Target.SlotViewModel
          Then 2  Set Target.ScreenViewModel
          Then 3  调 Target.BPIW，让子控件刷新自己
          Then 4  设自己的 ActiveIndex
```

为什么 ScreenVM 要额外塞给子控件：按钮点击引发的动作经常跨槽位。
例如选中槽位 0 时，槽位 1、2 的按钮状态也要跟着变，
而槽位 0 的 SlotVM 里没有槽位 1、2 的指针，只有 ScreenVM 握着 `LoadSlots` 全表。

### 84.8 顺序坑：LoadData 必须在敲门之后

```cpp
LoadScreenWidget->BluePrintInitializeWidget();  // 先敲门
LoadScreenViewModel->LoadData();                // 再灌数据
```

`LoadData` 里调 `SetPlayerName` 会触发 FieldNotify 广播。
如果槽位还没拿到 VM（敲门没发生），广播没有接收方，界面就是空的。

### 84.9 待办

| 项 | 说明 |
|---|---|
| `My_MVVM_LoadSlot` 字段 | `LoadSlotName` / `SlotIndex` / `SlotStatus` / `PlayerName` / `MapName` / `PlayerLevel` |
| `InitializeLoadSlots` 补名字与索引 | 现在槽位不知道自己是谁 |
| `LoadData()` | 读存档灌进 VM |
| `InitializeSlot()` | 改成广播 `SlotStatus.GetValue()`，别写死 1 |
| 选中态 | `SelectedSlot` / `SlotSelected` / `EnableSelectSlotButton` |

## 八十五、存档系统：USaveGame、序列化与 SlotName 的真实作用（★）

这一章讲「保存游戏」在 UE 里到底发生了什么，以及 `SlotName` / `UserIndex` 为什么是两个参数。

### 85.1 本轮产出

| 文件 | 作用 |
|---|---|
| `My_LoadScreenSaveGame.h/.cpp` | 存档数据容器，继承 `USaveGame` |
| `MyGameModeBase::SaveSlotData` | 造对象、填字段、调 API 落盘 |
| `My_MVVM_LoadScreen::NewSlotButtonPressed` | 按钮入口，填 VM 后转交 GameMode |
| `My_BP_LoadScreenSaveGame` | 存档类的蓝图子类，给 GameMode 选 |

### 85.2 USaveGame 是什么

`USaveGame` 没有任何逻辑，只有一项能力：能被序列化成一个文件。

子类里每个 `UPROPERTY()` 都会写进文件，没标的字段不存。

为什么不能直接存 Actor：Transform、组件树、网络状态都序列化不了，关卡卸载后对象就没了。存档只能存纯数据，读回来时再拿数据重建。

### 85.3 序列化的完整链条

`UGameplayStatics::SaveGameToSlot` 内部走 `SaveGameToMemory`（`GameplayStatics.cpp:2311`）：

```cpp
FMemoryWriter MemoryWriter(OutSaveData, true);

FSaveGameHeader SaveHeader(SaveGameObject->GetClass());
SaveHeader.Write(MemoryWriter);

FObjectAndNameAsStringProxyArchive Ar(MemoryWriter, false);
SaveGameObject->Serialize(Ar);
```

三步：

1. 写 `FSaveGameHeader`（类名 + 版本），文件因此自描述
2. `Serialize` 遍历 `Class->PropertyLink` 链表
3. 每个属性写一个 `FPropertyTag`（名字 + 类型 + 字节数）再写数据

读档时 `LoadGameFromMemory` 先读 header 拿类名，`UClass::TryFindTypeSlow` 找到类，
`NewObject` 出一个空对象，再把字节灌进去。所以改了类名会导致旧存档读不出来。

`FObjectAndNameAsStringProxyArchive` 的作用：把对象引用和 `FName` 转成字符串再写，
跨会话、跨版本都能重新解析。普通 archive 存的是索引，不可靠。

### 85.4 为什么不需要 SaveGame 标记

`FProperty::ShouldSerializeValue`（`Property.cpp`）：

```cpp
// Skip non-SaveGame properties if we're saving game state
if (!(PropertyFlags & CPF_SaveGame) && Ar.IsSaveGame())
{
    return false;
}
```

关键在于 `SaveGameToMemory` 里那个 archive **没有**设 `ArIsSaveGame = true`。
所以这条判断根本不触发，只要不是 `Transient` 之类就全部序列化。

什么时候才需要 `SaveGame` 标记：存 Actor 时。
`AuraGameModeBase::SaveWorldState` 里手动设了 `Ar.ArIsSaveGame = true`，
那时只有 `UPROPERTY(SaveGame)` 的字段会被存——因为 Actor 字段太多，全存会爆炸。

| 场景 | 需要 SaveGame 标记 |
|---|---|
| `USaveGame` 子类 | 不需要，全存 |
| `AActor` / `UActorComponent` 存档 | 需要，只存标记过的 |

### 85.5 按名字存储带来的兼容性

| 你做的事 | 旧存档读出来会怎样 |
|---|---|
| 加一个新字段 | 旧存档没这个 tag，用类默认值 |
| 改字段名 | 旧 tag 找不到匹配，字段变默认值（数据丢） |
| 删一个字段 | 旧存档的 tag 被跳过，无害 |

这是存档的兼容机制，也是发布后不能改字段名的原因。

### 85.6 SlotName 与 UserIndex

```cpp
UGameplayStatics::SaveGameToSlot(SaveGameObject, SlotName, UserIndex);
```

PC 上的实际路径：

```
项目目录/Saved/SaveGames/<SlotName>.sav
```

`FGenericSaveGameSystem::GetSaveGamePath` 里 `UserIndex` 传进来了，但函数体里根本没用：

```cpp
FString GetSaveGamePath(const FString& Name, const int32 UserIndex) const
{
	return FString::Printf(TEXT("%sSaveGames/%s.sav"), *FPaths::ProjectSavedDir(), *Name);
}
```

| 平台 | SlotName 的作用 | UserIndex 的作用 |
|---|---|---|
| Windows / PC | 就是文件名 | 被忽略，传什么都一样 |
| PS / Xbox / Switch | 文件名 | 定位玩家账户的存储区 |

结论：

- **PC 上唯一键只有 `SlotName`**
- 一台电脑两个人玩，只能靠 SlotName 区分（`PlayerA_LoadSlot_0` / `PlayerB_LoadSlot_0`）
- `UserIndex` 不等于分屏玩家编号，后者是 `GetPlayerControllerId`，是「输入设备归属」

坑：PC 上换 `UserIndex` 写的是同一个文件，会直接覆盖。

### 85.7 参数 vs 内容

`SaveGameToSlot(Obj, Name, Index)` 的 Name / Index **只用来算路径，不会写进文件**。
文件内容只有 `Obj` 的字段。

所以：

```cpp
LoadScreenSaveGame->PlayerName = LoadSlot->GetPlayerName();   // 必须，这才是游戏数据
LoadScreenSaveGame->SlotName = LoadSlot->SlotName;             // 可选，让存档自证身份
LoadScreenSaveGame->SlotIndex = LoadSlot->SlotIndex;           // 可选
```

不写 `PlayerName` 的话，文件里存的是类默认值 `"Default Name"`。

### 85.8 五个 API 与两个坑

| 用途 | 函数 |
|---|---|
| 造对象 | `CreateSaveGameObject(Class)` |
| 存 | `SaveGameToSlot(Obj, Name, Index)` |
| 读 | `LoadGameFromSlot(Name, Index)` |
| 判断存在 | `DoesSaveGameExist(Name, Index)` |
| 删除 | `DeleteGameInSlot(Name, Index)` |
| 异步存 | `AsyncSaveGameToSlot(Obj, Name, Index, Delegate)` |

坑一：`SlotName` 为空会静默失败。`SaveDataToSlot` 里有 `SlotName.Len() > 0` 判断，
不成立就返回 false，什么都不发生也不报错。

坑二：`SaveGameToSlot` 是同步的，会 `Serialize` 整个对象再写文件，阻塞主线程。

### 85.9 本轮对教程代码的修正

| 改动 | 理由 |
|---|---|
| `SaveSlotData(LoadSlot)` 去掉 index 参数 | 原来两个来源（VM 字段 + 参数）可能不一致，改成只从 VM 读 |
| 加三重判空 | VM 无效 / 槽名空 / Cast 失败，任一都不该继续 |
| 去掉 `DoesSaveGameExist` + `DeleteGameInSlot` | `SaveGameToSlot` 本来就是覆盖写 |
| `TSubclassOf<USaveGame>` 收紧为 `TSubclassOf<UMy_LoadScreenSaveGame>` | 编辑器里只能选合法类，Cast 不会失败 |

## 八十六、FieldNotify / Setter / Getter：MVVM 的三件套在干什么（★）

### 86.1 问题

VM 里要显示的数据为什么必须 private + 三个说明符，直接 public 不是更方便。

### 86.2 UE 没有「属性改变」事件

`PlayerName = X` 在 C++ 里就是一次内存写入，编译器生成几条 `mov` 指令，没有任何函数调用。

所以 MVVM 插件没法自动监听字段变化，只能靠一套约定：
声明通道、守住入口、手动广播。

### 86.3 四个说明符

| 说明符 | 作用 | 缺了会怎样 |
|---|---|---|
| `FieldNotify` | UHT 生成 `FFieldId` 常量并登记进字段表 | 没有 ID，`UE_MVVM_SET_PROPERTY_VALUE` 编译不过 |
| `Setter` | 生成 `__SetterWrapper_XXX` | 蓝图 Set 节点绕过你的函数，不广播 |
| `Getter` | 生成 `__GetterWrapper_XXX` | 功能正常，但失去「读时加工」的能力 |
| `meta=(AllowPrivateAccess)` | 私有字段对蓝图开放 | private + `BlueprintReadWrite` 会 UHT 报错 |

### 86.4 宏展开

`MVVMViewModelBase.h`：

```cpp
#define UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(MemberName) \
	BroadcastFieldValueChanged(ThisClass::FFieldNotificationClassDescriptor::MemberName)

#define UE_MVVM_SET_PROPERTY_VALUE(MemberName, NewValue) \
	SetPropertyValue(MemberName, NewValue, ThisClass::FFieldNotificationClassDescriptor::MemberName)
```

`FFieldNotificationClassDescriptor::PlayerName` 是 UHT 根据 `FieldNotify` 生成的
`FFieldId` 常量，内部就是个 `uint16` 索引。广播时比较整数，不做字符串查找。

`SetPropertyValue` 做三件事：比较（相同就返回）、赋值、广播。

### 86.5 两条访问路径

| | 谁在用 | 怎么访问 | 受 Setter 影响 |
|---|---|---|---|
| 直接访问 | 你的 C++ 代码 | 编译器生成 `mov`，直接写内存 | 否 |
| 反射访问 | 蓝图、绑定、编辑器、序列化 | `FProperty::SetValue_InContainer()` | 是 |

`SetValue_InContainer` 里的判断（`Property.cpp:965`）：

```cpp
if (HasSetter())
{
	CallSetter(OutContainer, InValue);
}
else
{
	CopyCompleteValue(...);
}
```

### 86.6 哪些路径触发 Setter

会触发（调用方是运行时才知道字段存在的代码）：

- 蓝图 `Set Player Name` 属性节点
- MVVM 双向绑定写回（`MVVMBindingHelper.cpp:636` 用 `SetValue_InContainer`）
- 编辑器 Details 面板改值
- 蓝图 `Set Members in` 节点
- 蓝图 `Set Property Value` 节点（`MVVMViewModelBase.cpp:128`）

不会触发（直接写内存）：

- `PlayerName = X;`
- `PlayerName.Append(...)` / `PlayerName += ...`（原地修改）
- 反序列化（`SerializeItem` 直接往裸指针写）
- 构造函数与类默认值
- `CopyCompleteValue` 系列（memcpy 快路径）

### 86.7 反序列化不广播

`LoadGameFromSlot` 读回来的值不会触发 Setter，所以不会广播。
这就是 `LoadData()` 必须手动 `SetPlayerName` 的原因——不能指望读档自动刷新界面。

### 86.8 Setter 函数名不是必须 Set + 属性名

`UhtClass.cs:883`：

```csharp
AddGetterSetter(gsToResolve, property.Setter ?? $"Set{property.SourceName}", property, true);
```

`property.Setter` 有值就用它，没值才回退到 `Set{属性名}`。所以三种写法都合法：

```cpp
UPROPERTY(Setter)                // 找 SetPlayerName
UPROPERTY(Setter=ApplyPlayerName) // 找 ApplyPlayerName
UPROPERTY(Setter=None)            // 不查找任何 setter
```

但写了 `Setter` 函数就必须存在，签名要匹配（一个参数，类型与属性一致），否则 UHT 直接报错。

`BlueprintGetter` / `BlueprintSetter` 是标准 UE 说明符，和 MVVM 的 `Getter` / `Setter`
是两套东西，写 MVVM 代码时用后者。

### 86.9 三个实际会踩的坑

一、原地修改不触发：

```cpp
SetPlayerName(PlayerName + TEXT("_1"));   // 正确
PlayerName += TEXT("_1");                  // 不广播
```

二、C++ 里直接赋值能编过但不广播：

```cpp
LoadSlot->PlayerName = "ABiao";   // 同类的 private 也可见，编译通过，但 UI 不动
```

三、反序列化后忘了手动广播，界面还是旧值。

### 86.10 判断标准

| 字段类型 | 写法 |
|---|---|
| 要驱动 UI（名字、等级、地图名） | private + `FieldNotify, Setter, Getter` |
| 纯内部数据（SlotName、SlotIndex） | public + `UPROPERTY()` |

一句话：要通知的走 Setter，不要通知的随便。

## 八十七、读档闭环：从磁盘到界面的一次完整往返（★）

### 87.1 这一轮补的是什么

上一章结束时，存档系统只能存、不能读：按下确认按钮会生成 `.sav` 文件，但重启游戏后界面上什么都看不到，因为没有任何代码去磁盘里取数据。

这一轮补齐三件事：

1. 存档里多一个「状态」字段，让界面知道这个槽该显示哪一页
2. GameMode 加读档入口 `GetSaveSlotData`
3. ScreenVM 加 `LoadData`，HUD 在装配完成后调用

做完之后形成闭环：

```
存：SlotVM（内存） → SaveGame（对象） → .sav（磁盘）
读：.sav（磁盘） → SaveGame（对象） → SlotVM（内存） → FieldNotify → UI
```



### 87.2 存档状态枚举：为什么用 enum class : uint8

```cpp
UENUM(BlueprintType)
enum class EMy_SaveSlotStatus : uint8 { Vacant, EnterName, Taken };
```

三个值同时承担两个职责：

- **存档有没有内容**：`Vacant` 表示空档
- **界面显示哪一页**：广播出去的数字就是 WidgetSwitcher 的 ActiveIndex

为什么不用教程的 `TEnumAsByte<ESaveSlotStatus>`：

`TEnumAsByte` 是 UE 早期的枚举容器，内部只有一个 `uint8`（`EnumAsByte.h:110`）：

```cpp
template<class TEnum>
class TEnumAsByte
{
    ...
    uint8 Value;
};
```

它的存在是因为早期 `UPROPERTY` 里的枚举必须包一层 UHT 才认得。但 UE 4.15 就把「`TEnumAsByte` 配 `enum class`」标记为废弃（`EnumAsByte.h:10`）：

```cpp
template <> struct UE_DEPRECATED(4.15, "TEnumAsByte is not intended for use with enum classes - please derive your enum class from uint8 instead.")
TEnumAsByte_EnumClass<true> {};
```

所以两种正确写法二选一：

| 枚举写法 | 底层大小 | UPROPERTY 写法 |
|---|---|---|
| `enum ESaveSlotStatus { ... }` | 4 字节 | `TEnumAsByte<ESaveSlotStatus>` |
| `enum class E : uint8` | 1 字节 | `E` 直接写 |

选后者。代价是 `enum class` 不会隐式转 int，广播时要 `static_cast`。

### 87.3 顺手澄清：TObjectPtr 和 TEnumAsByte 不是一类东西

| | `TEnumAsByte<E>` | `TObjectPtr<T>` |
|---|---|---|
| 包什么 | 枚举**值** | UObject **指针** |
| 大小 | 1 字节 | 8 字节（同裸指针） |
| 能为空 | 不能，是值 | 能 |
| 参与 GC | 不参与 | 参与，是 GC 引用 |
| 解决什么 | 早期 UPROPERTY 不认枚举类型 | UE5 编辑器重定向 + 增量 GC |
| 现在还要吗 | 不要，直接写枚举类型 | 推荐用，替代裸指针 |

一个是装数字的盒子，一个是牵着对象的绳子。

### 87.4 为什么 SlotVM 和 SaveGame 字段几乎一样

两个世界里的两份拷贝，不能互相替代：

| | SlotVM | SaveGame |
|---|---|---|
| 活在哪 | 内存 | 磁盘 |
| 生命周期 | 关界面就销毁 | 一直存在，直到被删 |
| 字段装饰 | `FieldNotify + Setter + Getter` | 裸 `UPROPERTY()` |
| 服务谁 | UI 绑定 | 序列化写文件 |
| 能否直接绑控件 | 能 | 不能 |

`USaveGame` 没有 FieldNotify，改了值界面不刷新；VM 是内存对象，程序关了就没。

所以必须有 `SaveSlotData`（VM → SaveGame）和 `LoadData`（SaveGame → VM）两个搬运工，它们本身不含业务逻辑，只做字段对拷。

### 87.5 InitializeSlot 改成状态驱动

改前：

```cpp
void UMy_MVVM_LoadSlot::InitializeSlot()
{
    OnSetWidgetSwitcherIndex.Broadcast(1);   // 写死
}
```

改后：

```cpp
void UMy_MVVM_LoadSlot::InitializeSlot()
{
    OnSetWidgetSwitcherIndex.Broadcast(static_cast<int32>(SlotStatus));
}
```

意义：**切页不再由调用方决定，而由状态决定**。调用方只需要改 `SlotStatus`，不用记「这里该广播几」。

### 87.6 GameMode 的 GetSaveSlotData：没存档也返回对象

```cpp
UMy_LoadScreenSaveGame* AMyGameModeBase::GetSaveSlotData(const FString& SlotName, int32 SlotIndex) const
{
    USaveGame* SaveGameObject = nullptr;
    if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
    {
        SaveGameObject = UGameplayStatics::LoadGameFromSlot(SlotName, SlotIndex);
    }
    else
    {
        SaveGameObject = UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
    }
    return Cast<UMy_LoadScreenSaveGame>(SaveGameObject);
}
```

`else` 分支是关键设计：没存档时造一个空对象，字段全是类默认值（`SlotStatus = Vacant`）。

这样调用方不用区分「有没有存档」，拿到对象就能读字段。如果改成「没存档返回 nullptr」，`LoadData` 里每个调用点都要多一层判断。



### 87.7 LoadData 的三个顺序（本轮最重要的坑）

```cpp
LoadSlot.Value->SlotStatus = LoadScreenSaveGame->SlotStatus;
LoadSlot.Value->SetPlayerName(LoadScreenSaveGame->PlayerName);
LoadSlot.Value->InitializeSlot();
```

**一、SlotStatus 必须在 InitializeSlot 之前**

`InitializeSlot` 广播的是成员变量的**当前值**：

```cpp
OnSetWidgetSwitcherIndex.Broadcast(static_cast<int32>(SlotStatus));
```

如果先广播再赋值，广播出去的是默认值 `Vacant`（0），界面切到 Vacant 页，之后那个赋值**不会触发第二次广播**，界面就停在那儿。

| 顺序 | 广播的数字 | 结果 |
|---|---|---|
| 赋值 → 广播 | 2 | 切到 Taken 页 |
| 广播 → 赋值 | 0 | 停在 Vacant 页 |

规律：**广播函数读的是「此刻值」，不是「最终值」**。

**二、SetPlayerName 的顺序不影响切页**

它只影响「切到 Taken 页那一瞬间名字有没有填好」。放后面也行，`FieldNotify` 广播会让 TextBlock 更新，最多闪一帧空白。

**三、必须用 SetPlayerName，不能直接赋值**

```cpp
LoadSlot.Value->PlayerName = Save->PlayerName;    // 不广播
LoadSlot.Value->SetPlayerName(Save->PlayerName);  // 广播
```

反序列化本身不触发 Setter（见 86.7），所以这次手动搬运是唯一的广播机会。

### 87.8 HUD 的四步装配

```cpp
LoadScreenViewModel = NewObject<UMy_MVVM_LoadScreen>(this, LoadScreenViewModelClass);
LoadScreenViewModel->InitializeLoadSlots();
LoadScreenWidget = CreateWidget<UMy_LoadScreenWidget>(GetWorld(), LoadScreenWidgetClass);
LoadScreenWidget->AddToViewport();
LoadScreenWidget->BluePrintInitializeWidget();
LoadScreenViewModel->LoadData();   // 必须最后
```

`LoadData` 必须在 `BluePrintInitializeWidget` 之后，因为 `SetPlayerName` 的广播需要有接收方，而接收方（View Binding）是敲门那一步才建立的。顺序反了，广播全丢。



### 87.9 去掉硬编码：状态是唯一真相

改前：

```cpp
void UMy_MVVM_LoadScreen::NewGameButtonPressed(int32 Slot)
{
    LoadSlots[Slot]->OnSetWidgetSwitcherIndex.Broadcast(1);
}

void UMy_MVVM_LoadScreen::NewSlotButtonPressed(int32 Slot, const FString& EnterName)
{
    ...
    LoadSlots[Slot]->OnSetWidgetSwitcherIndex.Broadcast(2);
}
```

问题不是「数字写错了」，是**状态和界面可能不一致**：界面切到 Taken 页了，但 VM 的 `SlotStatus` 还是 `Vacant`。

只要之后有任何东西调 `InitializeSlot`（加返回按钮、`LoadData` 重跑），槽位就会被弹回 Vacant 页，看起来像存档丢了。

改后：

```cpp
void UMy_MVVM_LoadScreen::NewGameButtonPressed(int32 Slot)
{
    LoadSlots[Slot]->SlotStatus = EMy_SaveSlotStatus::EnterName;
    LoadSlots[Slot]->InitializeSlot();
}

void UMy_MVVM_LoadScreen::NewSlotButtonPressed(int32 Slot, const FString& EnterName)
{
    ...
    LoadSlots[Slot]->SlotStatus = EMy_SaveSlotStatus::Taken;
    MyGameMode->SaveSlotData(LoadSlots[Slot]);
    LoadSlots[Slot]->InitializeSlot();
}
```

规则：**谁想切页，改状态，别直接广播**。

后续加「取消输入」时同理：

```cpp
LoadSlots[Slot]->SlotStatus = EMy_SaveSlotStatus::Vacant;
LoadSlots[Slot]->InitializeSlot();
```

### 87.10 两处空指针风险

`LoadData` 里两个指针都可能为空：

```cpp
AMyGameModeBase* AuraGameMode = Cast<AMyGameModeBase>(...);   // GameMode 类型不对 → nullptr
UMy_LoadScreenSaveGame* LoadScreenSaveGame = ...;             // 类没配 → Cast 失败
```

判空写法不同，因为作用范围不同：

| 变量 | 判空写法 | 原因 |
|---|---|---|
| `AuraGameMode` | `return` | 拿不到 GameMode，整个读档都没意义 |
| `LoadScreenSaveGame` | `continue` | 某个槽位读失败，跳过它继续处理下一个 |

另外 `GetLoadSlotViewModelByIndex` 用的是 `FindChecked`，蓝图里传错 index 会直接断言崩。教程这么写是为了尽早暴露错误，要稳妥就换成 `Find` 返回 nullptr。

### 87.11 剩下的待办

| 组 | 内容 |
|---|---|
| 选中 | `SelectedSlot` + `SlotSelected` 委托 + `EnableSelectSlotButton` 委托 |
| 删除 | GameMode `DeleteSlot` + `DeleteButtonPressed` |
| 开始 | `PlayButtonPressed` + GameInstance 记槽位信息 + `TravelToMap` |

注意 `PlayButtonPressed` 会撞上继承问题：现在继承的是 `AGameModeBase`，教程的 `TravelToMap` 用不了，得自己实现。

`SelectSlotButtonPressed` 里也会遇到同一个顺序坑：`SelectedSlot` 必须在 `SlotSelected.Broadcast()` 之前赋值，否则监听者读到的是旧值。

## 八十八、选中 / 删除 / Play：读档界面的三条操作链（★）

### 88.1 这一轮补的是什么

上一章读档闭环通了：能存、能读、能按状态切页。但界面底部三个按钮还是空的——玩家能看见存档，却选不中、删不掉、进不去。

这一轮补齐：

| 按钮 | 做了什么 |
|---|---|
| 选中 | `TakenSlotButtonPressed` 记录选中 + 广播按钮可用性 |
| 删除 | `DeleteButtonPressed` → GameMode `DeleteSlot` → 状态回 Vacant |
| 开始 | `PlayButtonPressed` → GameMode `TravelToMap` |

### 88.2 为什么选中要遍历全部三个槽位

```cpp
for (const TTuple<int32, UMy_MVVM_LoadSlot*> LoadSlot : LoadSlots)
{
	LoadSlot.Value->OnEnableSelectSlotButton.Broadcast(LoadSlot.Key != Slot);
}
```

玩家点的是槽位 0，但槽位 1、2 的按钮状态也要跟着变。因为这是**单选**语义，不是三个互不相干的开关。

界面底部还有 Delete 和 Play，它们操作的是「当前选中的那个槽位」。如果三个槽位的 Select 都能同时处于选中态，`SelectedSlot` 该指向谁？玩家点 Play 到底进哪个存档？

所以规则必须是：**同一时刻只能有一个槽位处于选中态**。

槽位之间互相不认识——槽位 0 的 VM 里没有槽位 1 的指针。只有 ScreenVM 握着 `LoadSlots` 全表，所以「选中新项、放掉旧项」这个动作只能由它做。

这就是为什么槽位除了自己的 SlotVM，还要额外握一个 ScreenVM。

### 88.3 `EnableSelectSlotButton` 的命名陷阱

广播的是「能不能点」，不是「是不是选中」：

| 广播值 | 含义 | 界面表现 |
|---|---|---|
| `false` | 你已经选中了，再点没意义 | 按钮变灰 |
| `true` | 你可以改选我 | 按钮恢复可点 |

一个 bool 同时承担了两件事，这是教程命名不够好的地方，也是这一块最容易读反的原因。

`LoadSlot.Key != Slot` 一行等价于教程的 if/else 两个分支：被点的那个得到 `false`，其他两个得到 `true`。

### 88.4 顺序坑第二次出现

```cpp
SelectedSlot = LoadSlots[Slot];   // 先赋值
OnSlotSelected.Broadcast();        // 再广播
```

和 `LoadData` 里 `SlotStatus` 必须先于 `InitializeSlot` 是同一类问题：

> **广播函数读的是成员变量的「此刻值」，不是「最终值」。**

教程原版把 `SlotSelected.Broadcast()` 写在最前面、`SelectedSlot = ...` 写在最后。监听者在广播那一刻读到的是旧值，第一次甚至是 `nullptr`。

这一轮已经是第二次踩到同一个模式，记一条通用规则：

**凡是「先赋值、再广播」的组合，赋值必须在广播之前。**

### 88.5 DeleteButtonPressed 的三处改进

```cpp
if (!IsValid(SelectedSlot)) return;

/* 先删磁盘上的文件，再清 VM 状态 */
AMyGameModeBase::DeleteSlot(SelectedSlot->SlotName, SelectedSlot->SlotIndex);

/* 状态回 Vacant，InitializeSlot 按它切回空档页 */
SelectedSlot->SlotStatus = EMy_SaveSlotStatus::Vacant;
SelectedSlot->SetPlayerName(FString());
SelectedSlot->InitializeSlot();

/* 它现在又是空档了，按钮恢复可点 */
SelectedSlot->OnEnableSelectSlotButton.Broadcast(true);

/* 必须清掉选中 */
SelectedSlot = nullptr;
```

比教程多三处：

**① `SetPlayerName(FString())` 清旧名字**

教程没清。删了档但 VM 里还留着上一个玩家的名字，将来任何地方直接读 VM 显示都会露出来。

**② `SelectedSlot = nullptr` 清选中**

教程漏了这行。删完之后 `SelectedSlot` 还指着那个槽位，这时点 Play 会拿一个 `Vacant` 状态、数据已清空的槽位去跳地图——进去是一张空场景，而且不报错，很难排查。

**③ 状态先于切页**

`SlotStatus` 必须在 `InitializeSlot()` 之前改，否则广播的是旧状态，界面切错页。

### 88.6 DeleteSlot 为什么是 static

```cpp
static void DeleteSlot(const FString& SlotName, int32 SlotIndex);
```

内部只调两个静态函数：

```cpp
if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
{
	UGameplayStatics::DeleteGameInSlot(SlotName, SlotIndex);
}
```

不需要 GameMode 实例，所以做成 static。好处是调用方不用先 Cast：

```cpp
AMyGameModeBase::DeleteSlot(Name, Index);   // 直接类名调用
```

`DeleteGameInSlot` 文件不存在时本来就返回 false，外面那层判断是为了让意图更明确。

### 88.7 TravelToMap 的简化版

教程版依赖一张地图表：

```cpp
void AAuraGameModeBase::TravelToMap(UMVVM_LoadSlot* Slot)
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(Slot, Maps.FindChecked(Slot->GetMapName()));
}
```

`Maps` 是 `TMap<FString, TSoftObjectPtr<UWorld>>`，用来支持多张地图。

我们的版本：

```cpp
void AMyGameModeBase::TravelToMap() const
{
	if (DefaultMap.IsNull()) return;
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, DefaultMap);
}
```

因为 `AMyGameModeBase` 继承的是 `AGameModeBase` 而不是 `AAuraGameModeBase`，教程的 `Maps` 表用不了。现在只有一张主关卡，一个 `DefaultMap` 就够。

什么时候需要扩成 Maps 表：多地图场景（进副本再回城），存档要记录「去过哪张图」。到那时候再补 `MapAssetName` 字段和查表逻辑。

两个细节：

- `OpenLevelBySoftObjectPtr` 的第一个参数是 WorldContext，传 `this`（GameMode）即可
- 关卡切换是**异步**的，GameMode 在这之后才会销毁，所以调用栈内传它是安全的

`DefaultMap.IsNull()` 那个判断必须有——没配地图时直接返回，否则会打开一个空关卡。

### 88.8 GameInstance 为什么必须跨关卡

`PlayButtonPressed` 要记「玩家选了哪个档」，但 LoadScreen 的所有对象在切关卡时都会销毁：

| 对象 | 切关卡时 |
|---|---|
| `GameInstance` | **保留** |
| `GameMode` | 销毁重建 |
| `HUD` | 销毁重建 |
| `Widget` | 随 HUD 销毁 |
| `ViewModel` | Outer 是 HUD，跟着销毁 |

只有 GameInstance 扛得住。它是进程启动时创建、退出时才销毁的唯一对象。

教程的 `UAuraGameInstance` 就是给 `UGameInstance` 加了三个字段：

| 字段 | 用途 |
|---|---|
| `LoadSlotName` | 记住选的是 `LoadSlot_0` 还是 `LoadSlot_1` |
| `LoadSlotIndex` | `SaveGameToSlot` 的第二个参数 |
| `PlayerStartTag` | 出生点 Tag，`ChoosePlayerStart_Implementation` 用 |

写入必须放在 `TravelToMap()` **之前**。新关卡的 GameMode 在 `BeginPlay` 就会读这三个值去加载存档，那时候必须已经有值。

### 88.9 这一轮把教程的 GameInstance 删掉了

`UAuraGameInstance` 是教程的类（`// Copyright Druid Mechanics`），项目里已经通过 `DefaultEngine.ini` 配成了 `GameInstanceClass`。

但我们决定不用它，后面要建自己的 `UMy_GameInstance`。所以 `PlayButtonPressed` 现在只剩：

```cpp
/* TODO: 把选中的槽位记进自己的 GameInstance，新关卡靠它读档 */
MyGameMode->TravelToMap();
```

建自己的 GameInstance 时，三件事一件都不能漏：

1. 新建 `UMy_GameInstance : UGameInstance`，加上三个字段
2. 建蓝图子类 `My_BP_GameInstance`
3. **改 Project Settings → Maps & Modes → GameInstance Class**

第 3 步最关键。不改的话运行时实例化的还是教程那个类，`Cast<UMy_GameInstance>` 直接返回 nullptr，而且不会报错。

现在的后果：点 Play 能跳进 `MyMap`，但新关卡不知道玩家选了哪个档，角色是全新的，不从存档恢复。这个缺口等 GameInstance 建好再补。

### 88.10 还缺什么

| 缺口 | 说明 |
|---|---|
| `Button_Back` 未接线 | 玩家点「新建游戏」进输入页后没有取消路径。需要单独记「正在编辑哪个槽位」，不能复用 `SelectedSlot` |
| `PlayerLevel` / `MapName` 字段 | Taken 页的等级栏现在是空的，VM 里还没有这两个三件套字段 |
| GameInstance | 见 88.9 |
| 删除后按钮不解禁 | `DeleteButtonPressed` 清了 `SelectedSlot`，但 `OnSlotSelected` 是无参委托，表达不了「没选中了」。要修得在蓝图侧手动禁用两个按钮 |

---

## 八十九、AddToViewport 为什么全屏，以及 UMG 布局面板的分工（★）

### 89.1 问题的起点

做一个确认删除的弹窗 `My_WBP_AreYouSure`，根是 SizeBox，尺寸也设了，但 `AddToViewport` 之后占满整个屏幕。

### 89.2 引擎注释直接给了答案

`UUserWidget::AddToViewport` 的定义上面写着：

```cpp
/**
 * Adds it to the game's viewport and fills the entire screen, unless SetDesiredSizeInViewport is called
 * to explicitly set the size.
 */
```

「fills the entire screen」——这是设计行为，不是 bug。

### 89.3 机制：Viewport 的槽是 Fill

`GameViewportClient.cpp:2835`：

```cpp
void UGameViewportClient::AddViewportWidgetContent(TSharedRef<SWidget> ViewportContent, const int32 ZOrder)
{
	PinnedViewportOverlayWidget->AddSlot( ZOrder )
		[ ViewportContent ];
}
```

`SOverlay.h:44`：

```cpp
FOverlaySlot(int32 InZOrder)
	: TBasicLayoutWidgetSlot<FOverlaySlot>(HAlign_Fill, VAlign_Fill)
```

`HAlign_Fill` + `VAlign_Fill` = 子控件被强制拉伸填满父级。

所以 Widget 的**根控件**一定拿到视口大小的尺寸。1920×1080 的屏幕，根就是 1920×1080。

### 89.4 为什么 SizeBox 挡不住

关键区分：

- SizeBox 的 `WidthOverride` / `HeightOverride` 控制的是「**我给内容多大**」
- 它控制不了「**我在父级里多大**」

SizeBox 被 Fill 拉满之后，自己的尺寸已经由父级决定了。它只能约束里面内容的区域，无法反抗外面的拉伸。

打个比方：SizeBox 是一个固定尺寸的盒子，但 UE 把它塞进一个会自动撑满的箱子里，盒子被撑变形了，里面的东西自然跟着变形。

### 89.5 Canvas Panel 为什么能解决

**核心概念：每个控件都活在父容器的一个「槽（Slot）」里，槽决定它怎么摆。不同容器的槽，规则完全不同。**

| 容器 | 槽的规则 | 能配置吗 |
|---|---|---|
| `Overlay` | `HAlign_Fill` + `VAlign_Fill`，写死在构造函数里 | 完全不能 |
| `SizeBox` | 只有一个子，自己不控制自己在父级的位置 | 不能 |
| `Horizontal Box` | 按 `Fill` 权重或 `Auto` 分配 | 部分 |
| `Grid Panel` | Row / Column / RowSpan | 部分 |
| **`Canvas Panel`** | **Anchors / Alignment / Position / Size / AutoSize** | **全部** |

`Canvas Panel` 是 UE 里唯一能做绝对定位的面板。

注意一个容易误解的点：**Canvas Panel 自己也被拉满全屏了。** 但这没关系，因为：

1. 它不渲染任何东西——没有背景、没有边框，全屏也看不见
2. 它是容器，它给子控件的槽是可配置的

所以加 Canvas Panel 的本质是：

> **在「不可配置的 Fill 层」和「你的内容」之间，插一层「可配置的定位层」。**



### 89.6 Anchors + Alignment 的定位公式

```
控件左上角 = 锚点位置 + Position − Alignment × 控件尺寸
锚点位置   = 父级尺寸 × Anchors
```

代入 `Anchors(0.5, 0.5)` + `Alignment(0.5, 0.5)` + `Position(0, 0)`，父级 1920×1080，控件 560×260：

```
锚点     = (1920, 1080) × (0.5, 0.5) = (960, 540)
左上角   = (960, 540) + (0, 0) − (0.5×560, 0.5×260)
         = (960, 540) − (280, 130)
         = (680, 410)

控件中心 = ((680+1240)/2, (410+670)/2) = (960, 540)   ← 正好是屏幕中心
```

`Alignment` 的含义是「**控件自身哪个点对准锚点**」：

| Alignment | 对准锚点的是 | 效果 |
|---|---|---|
| `(0, 0)` | 控件左上角 | 控件往右下方展开 |
| `(0.5, 0.5)` | 控件中心 | 以锚点为中心对称展开 |
| `(1, 1)` | 控件右下角 | 控件往左上方展开 |

所以「设了 0.5 还是没居中」的常见原因就是 `Alignment` 没跟着设成 `(0.5, 0.5)`。

一个容易混的地方：`Anchors` / `Alignment` 在 Details 面板里显示在 SizeBox 身上，但它们其实是 **Canvas Slot 的属性**，不是 SizeBox 自己的。证据是——把 SizeBox 拖到 Overlay 或 Vertical Box 下面，这两个属性就消失了。



### 89.7 教程的做法：在 Viewport 层约束

教程用的是四件套：

```cpp
Widget->AddToViewport();
Widget->SetAnchorsInViewport(FAnchors(0.5f, 0.5f));        // 锚点 → 屏幕中心
Widget->SetAlignmentInViewport(FVector2D(0.5f, 0.5f));     // 控件中心对准锚点
Widget->SetPositionInViewport(FVector2D(0.f, 0.f));        // 无偏移
Widget->SetDesiredSizeInViewport(FVector2D(600.f, 300.f)); // 真正改尺寸的那一行
```

`SetDesiredSizeInViewport` 直接改写 Widget 在 Viewport 槽里的尺寸，把根控件从 1920×1080 改成 600×300。根被改小之后，里面是 Overlay 还是 Canvas Panel 都不重要了。

两种方案对比：

| | 教程（Viewport 层） | 根改 Canvas Panel |
|---|---|---|
| 约束在哪 | Widget **外部**（Viewport 槽） | Widget **内部**（Canvas Slot） |
| 根控件尺寸 | 600×300 | 仍 1920×1080 |
| 需要改结构 | 不需要 | 需要加一层 |
| 尺寸写在哪 | 调用处（蓝图/C++） | 组件内部 |
| 适合 | 弹窗、提示框 | 尺寸固定的通用组件 |

没有优劣。教程那种改起来快，Canvas 那种复用性好。

四个 API 的分工：

| API | 对应公式里的 | 作用 |
|---|---|---|
| `SetAnchorsInViewport` | 锚点位置 = 父级 × Anchors | 锚点在哪 |
| `SetAlignmentInViewport` | Alignment × 尺寸 | 控件哪个点对准锚点 |
| `SetPositionInViewport` | + Position | 额外偏移 |
| `SetDesiredSizeInViewport` | 控件尺寸 | 控件多大 |

缺了最后一行，前三个只能让一个「全屏的控件」居中——视觉上还是全屏。



### 89.8 UMG 布局面板的分类

按职责分五类，它们不是平级的：

**定位类**

| 面板 | 特点 | 适合 |
|---|---|---|
| `Canvas Panel` | 唯一能做绝对定位，每个子控件独立设 Anchors / Alignment / Position / Size，互不影响，可以重叠 | HUD、弹窗、需要精确摆位的界面 |

**排列类**

| 面板 | 特点 | 适合 |
|---|---|---|
| `Horizontal Box` | 从左到右，子项设 `Fill`（按权重）或 `Auto`（按内容） | 按钮行、工具栏 |
| `Vertical Box` | 从上到下，规则同上 | 菜单列表、设置项 |
| `Wrap Box` | 排满一行自动换行 | 标签云、数量不定的条目 |
| `Grid Panel` | 手动指定 Row / Column / RowSpan | 不规则网格 |
| `Uniform Grid Panel` | 等分格子，按顺序自动填 | 物品栏、技能格子 |

**叠加类**

| 面板 | 特点 | 适合 |
|---|---|---|
| `Overlay` | 所有子控件叠在一起，Z 序决定前后，槽默认 Fill | 背景图 + 内容、加载遮罩 |

`Overlay` 的定位能力很弱，它的价值在「叠」不在「摆」。

**约束类**（不负责排列，只改变可用空间）

| 面板 | 特点 | 适合 |
|---|---|---|
| `Size Box` | 限制子内容的宽高（Override / Min / Max Desired） | 固定尺寸的卡片、按钮 |
| `Scale Box` | 整体等比缩放，适配不同分辨率 | 设计稿等比缩放 |
| `Safe Zone` | 避开屏幕边缘（刘海、圆角、overscan） | 主机、移动端 |

**功能类**

| 面板 | 特点 | 适合 |
|---|---|---|
| `Scroll Box` | 内容超出时出现滚动条 | 长列表、设置页 |
| `Widget Switcher` | 多页叠放，一次只显示一页 | 读档界面的切页（Vacant / EnterName / Taken） |

`Widget Switcher` 在读档界面里已经用到了——`OnSetWidgetSwitcherIndex` 广播的那个 index，就是它的 `Active Widget Index`。

选型路径：

```
需要精确指定每个控件的坐标？
  → 是：Canvas Panel
  → 否：子控件要叠在一起？
        → 是：Overlay
        → 否：要按顺序排？
              → 横向：Horizontal Box
              → 纵向：Vertical Box
              → 要换行：Wrap Box
              → 要等分格子：Uniform Grid Panel
              → 要不规则网格：Grid Panel
只是要限制大小 / 缩放 / 避让？
  → Size Box / Scale Box / Safe Zone
```

实际项目里都是**组合**的。比如那个确认删除的弹窗：

```
Canvas Panel      ← 定位：整体放屏幕中间
└─ Size Box       ← 约束：固定 560×260
   └─ Overlay     ← 叠加：背景图在下，内容在上
      ├─ Image_Background
      └─ Wrap Box ← 排列：文字和按钮自动换行
```

**一层一个职责**，这是 UMG 布局的核心思路，不要指望单个面板解决所有问题。

### 89.9 顺带：ObjectRedirector

移动或重命名资产时，UE 会在**原位置**留下一个 `ObjectRedirector`，记录新路径：

```
旧路径 /Game/MyBlueprints/LoadMenu/My_WBP_LoadMenu
    ↓
  重定向器（记录着新地址）
    ↓
新路径 /Game/MyBlueprints/UI/LoadMenu/My_WBP_LoadScreen
```

作用：让还写着旧路径的引用（蓝图、配置）自动找到新位置，不会因为移动资产就断掉。

删除空文件夹时如果弹出 `Delete Assets` 对话框，里面显示 `Class = ObjectRedirector`，说明文件夹里还有这个跳转牌——它看着空，其实不空。

**能不能直接删**，看 `Asset Referencers` 那一列：

| 该列的值 | 处理方式 |
|---|---|
| 为空 | 没有引用者，直接删 |
| 有数字 | 先右键文件夹 → Fix Up Redirectors in Folder，把引用改写成新路径，再删 |

还有一条判断依据：**C++ 里硬编码的路径不会被重定向器救**。`FSoftObjectPath` 存的是字符串，UE 不会去改它。所以移动资产前先 grep 一下 `Source/` 和 `Config/`。

养成习惯：**移动完一批资产后，先 Fix Up Redirectors，再删空文件夹。**

想全项目扫一遍漏网的，Content Browser 搜索框输入 `ObjectRedirector` 就能列出来。



### 89.10 顺带：RemoveFromParent

`RemoveFromParent` = 把自己从父容器里摘掉。对 `AddToViewport` 加进来的 Widget 来说，就是「从屏幕上消失」。

`AddToViewport` 的内部实现是 `ViewportOverlayWidget->AddSlot()[ Widget ]`，所以 Widget 的「父」就是 Viewport 那个 Overlay。

移除之后：

| 操作 | 对象状态 | 能重新显示吗 |
|---|---|---|
| `RemoveFromParent` | 活着，只是不在层级里 | 能，再 `AddToViewport` 一次 |
| 引用清空 + GC | 销毁 | 不能，要重新 `CreateWidget` |

和 `SetVisibility(Collapsed)` 的区别：

| | `RemoveFromParent` | `SetVisibility(Collapsed)` |
|---|---|---|
| 在层级里 | 不在 | 还在 |
| 占布局空间 | 不占 | 不占 |
| 参与 Tick | **不参与** | **参与** |
| 重新显示 | 要 `AddToViewport` | 改 Visibility 就行 |
| 适合 | 用完就丢的弹窗 | 频繁开关的面板 |

弹窗用 `RemoveFromParent` 更彻底——不占 Tick、不占布局、不参与绘制。

一个细节：`Bind Event to On Clicked` 默认是**追加**绑定（`Add`），不是替换。如果同一个 Widget 被移除后又 `AddToViewport` 回来，`Construct` 会再跑一次，同一个事件被绑两次。点一下「取消」会执行两次 `RemoveFromParent`。

第二次是空操作（已经不在父级里，UE 内部判空返回），不会崩，只是白跑一遍。对「创建 → 用一次 → 丢弃」的弹窗场景，实际不会触发，可以不管。

---

## 九十、存档里的地图名与多地图支持（★）

### 90.1 为什么需要两个字段

读档界面要显示地图名，但「显示的名字」和「引擎能打开的东西」是两回事：

| 字段 | 内容 | 谁在用 |
|---|---|---|
| `MapName` | `"Aura Village"` | 界面 TextBlock 显示；同时是 `Maps` 表的 key |
| `MapAssetName` | `"AuraMap"` | 跳关时定位 `.umap` 资产 |

`DefaultMapName` 是在蓝图里手打的字符串，和磁盘上的文件名**没有任何命名约定**。引擎拿到 `"Aura Village"` 推不出该打开哪个 `.umap`。

类比：`MapName` 是歌名，`MapAssetName` 是 MP3 文件名。用户只认歌名，播放器只认文件名。所以两个都得存。



### 90.2 Maps 表：显示名 → 关卡资产

```cpp
/* 显示名 -> 关卡资产 */
UPROPERTY(EditDefaultsOnly, Category="Map Defaults")
TMap<FString, TSoftObjectPtr<UWorld>> Maps;
```

拆开看：`TMap<FString, TSoftObjectPtr<UWorld>>` = 左边是名字（字符串），右边是地图的路径（也是字符串）。**两个都不是指针**。

value 为什么用 `TSoftObjectPtr` 而不是 `TObjectPtr`：

- 硬引用会让「加载 GameMode」变成「加载表里所有地图」。主菜单根本不需要地图，却要为此付出几百 MB。
- 软引用只存 `"/Game/Maps/AuraMap"` 这样的路径，点 Play 才真正打开。
- 而且这里用软引用**零代价**：`OpenLevelBySoftObjectPtr` 内部只是取包名传给 `OpenLevel`，本来就不会先把关卡加载进内存。

`BeginPlay` 里把默认图登记进表：

```cpp
void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	/* Maps 是 EditDefaultsOnly，蓝图里配的其它地图在构造时就填好了，这里只补默认图 */
	if (!DefaultMapName.IsEmpty() && !DefaultMap.IsNull())
	{
		Maps.Add(DefaultMapName, DefaultMap);
	}
}
```

教程是无条件 `Maps.Add(DefaultMapName, DefaultMap)`。`DefaultMapName` 没配时会往表里塞一个空字符串 key，所以这里加了判空。

### 90.3 TravelToMap：FindChecked 的坑

教程原版：

```cpp
UGameplayStatics::OpenLevelBySoftObjectPtr(Slot, Maps.FindChecked(Slot->GetMapName()));
```

`TMap::FindChecked` 在 key 不存在时**直接断言崩溃**。蓝图里名字打错一个字符，崩在引擎内部，报错信息还看不出是哪张图。

改成 `Find` + 兜底：

```cpp
void AMyGameModeBase::TravelToMap(UMy_MVVM_LoadSlot* Slot) const
{
	if (!IsValid(Slot)) return;

	const TSoftObjectPtr<UWorld>* Map = Maps.Find(Slot->GetMapName());
	if (Map && !Map->IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, *Map);
		return;
	}

	/* 兜底：表里没这张图就退回默认关卡，避免点 Play 没反应 */
	if (!DefaultMap.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, DefaultMap);
	}
}
```

兜底的意义：`DefaultMapName` 忘了配、或者存档里存的地图名在新版本里被改名了，点 Play 至少能进游戏，而不是静默无反应。

### 90.4 数据流：VM → SaveGame → 磁盘 → VM

写入（`NewSlotButtonPressed`，**必须在 `SaveSlotData` 之前**）：

```cpp
LoadSlots[Slot]->SetMapName(MyGameMode->DefaultMapName);
LoadSlots[Slot]->MapAssetName = MyGameMode->DefaultMap.ToSoftObjectPath().GetAssetName();
```

落盘（`SaveSlotData`）：

```cpp
LoadScreenSaveGame->MapName = LoadSlot->GetMapName();
LoadScreenSaveGame->MapAssetName = LoadSlot->MapAssetName;
```

读回（`LoadData`）：

```cpp
LoadSlot.Value->SetMapName(LoadScreenSaveGame->MapName);
LoadSlot.Value->MapAssetName = LoadScreenSaveGame->MapAssetName;
```

两者写法不同，因为用途不同：

| 字段 | 写法 | 原因 |
|---|---|---|
| `MapName` | `SetMapName()` | 走 `UE_MVVM_SET_PROPERTY_VALUE`，广播 FieldNotify 刷新界面 |
| `MapAssetName` | 直接赋值 | 界面不显示，不需要 FieldNotify，也就不需要 Setter |

### 90.5 旧存档兼容

`FPropertyTag` 按**字段名**存储。旧 `.sav` 里没有 `MapName` 这个 tag，反序列化时字段保持默认值（空串）。

表现：地图名一栏空白，但点 Play 仍然能进游戏（走 90.3 的兜底）。删档重建即可恢复。

对比第 85 章说过的：`FSaveGameHeader` 按**类名**存，改类名会让旧档直接失效；`FPropertyTag` 按字段名存，改字段名只是丢那一个字段的数据。

### 90.6 GetMapNameFromMapAssetName 的用途

世界里存盘时，`World->GetMapName()` 返回的是**资产名**（`"AuraMap"`）。要把它写回存档的 `MapName`（显示名）就得反查：

```cpp
FString AMyGameModeBase::GetMapNameFromMapAssetName(const FString& MapAssetName) const
{
	for (const TTuple<FString, TSoftObjectPtr<UWorld>>& Map : Maps)
	{
		if (Map.Value.ToSoftObjectPath().GetAssetName() == MapAssetName)
		{
			return Map.Key;
		}
	}
	return FString();
}
```

目前还没有调用者，等做 `SaveWorldState` / `PlayerDied` 时用上。这就是 90.1 里「两个字段都得存」的另一个理由：**资产名 → 显示名的反查需要遍历配置表，而显示名 → 资产名的查表只需要 `Find`**，方向不对等。

---

## 九十一、UE 的指针体系与 GC：什么时候用哪种（★）

### 91.1 GC 到底在做什么

垃圾回收 = 自动找出「再也没人用」的对象，销毁并释放内存。UE 用的是**可达性标记**：

1. **标记**：从「根集合」出发（GameInstance、World、PlayerController、关卡里所有 Actor、`AddToRoot()` 的对象），顺着引用往下走，走到的打上「活着」标记。
2. **清除**：没被标记的对象 = 没人能访问到 = 销毁。
3. 内存回收。

关键点：**GC 遍历引用图时只走 `UPROPERTY` 标记的成员变量**。普通 C++ 指针它完全看不见。

所以：

```cpp
UPROPERTY()
AAuraCharacter* A;   // 进引用图，GC 认为有人用，不会销毁

AAuraCharacter* B;   // GC 不知道它存在
```

第二种情况下 `B` 指向的对象可能被回收，而 `B` 里的地址数值一点没变——这就是野指针的来源。

### 91.2 三种持有关系

| 写法 | 含义 | 对象死了会怎样 |
|---|---|---|
| `UPROPERTY() TObjectPtr<T>` | 强引用：我活着，你就不能死 | 不会死 |
| `TWeakObjectPtr<T>` | 弱引用：我知道你在哪，但你的死活与我无关 | `IsValid()` 变 false，安全 |
| 裸 `T*`（无 UPROPERTY） | 无引用：GC 根本不知道 | 变野指针，崩溃 |

### 91.3 TObjectPtr

UE5 里 `UPROPERTY` 的 UObject 指针一律写 `TObjectPtr<T>`。

- 运行时**几乎零开销**，内部还是 8 字节地址（`ObjectPtr.h` 的 handle）
- 多出来的是编辑器能力：资产重定向、延迟加载、访问追踪
- 裸指针留给局部变量、函数参数、返回值

### 91.4 TSoftObjectPtr：它不是指针

`TSoftObjectPtr<T>` 内部**只有一个 `FSoftObjectPath`**，也就是 `"/Game/Maps/AuraMap"` 这样的路径字符串。它不存地址，谈不上「指向」谁。

常用 API：

| 方法 | 作用 |
|---|---|
| `IsNull()` | 路径是不是空（有没有配） |
| `IsValid()` | **是否已经加载在内存里**（不是「路径有效」） |
| `Get()` | 已加载才返回指针，不触发加载 |
| `LoadSynchronous()` | 同步加载，返回 `T*`，会卡主线程 |
| `ToSoftObjectPath().GetAssetName()` | `"AuraMap"` |
| `ToSoftObjectPath().GetLongPackageName()` | `"/Game/Maps/AuraMap"` |

`IsNull` 和 `IsValid` 最容易混：**`IsNull` = 有没有配路径，`IsValid` = 东西加载进来了没有**。

`TravelToMap` 里用的是 `IsNull()`，意思是「这一行没配资产」；配了但还没加载也算能跳。

### 91.5 TSubclassOf

存的是 `UClass*`，但类型受限。用在「要拿类去创建实例」的地方：

```cpp
UPROPERTY(EditDefaultsOnly)
TSubclassOf<UMy_LoadScreenSaveGame> LoadScreenSaveGameClass;

UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
```

普通 `UClass*` 能存任何类，`TSubclassOf<T>` 只能存 `T` 及其子类，编译器帮你挡掉配错类的情况。

### 91.6 TWeakObjectPtr：不阻止 GC，但知道对象死了

它内部存的**不是地址**，而是两个整数：

```cpp
int32 ObjectIndex;        // 在全局对象数组 GUObjectArray 里的下标
int32 ObjectSerialNumber; // 序列号，槽位换了新对象就 +1
```

对象销毁后槽位可能被新对象复用，这时 `ObjectIndex` 对得上、`ObjectSerialNumber` 对不上，弱指针据此判断「原来那个已经死了」。

和裸指针的对比：

| | 阻止 GC | 对象死了你知道吗 |
|---|---|---|
| 强引用 | 会 | 不需要（不会死） |
| 弱指针 | 不会 | 知道，`IsValid()` 变 false |
| 裸指针 | 不会 | 不知道，指针值原封不动 |

「不阻止 GC」两者一样，差别在第二个维度。

注意弱指针**不能**省掉 `IsValid()`：`Target->Foo()` 内部就是 `Get()`，无效时返回 `nullptr`，照样崩。它给的是**判断能力**，不是自动保护。

### 91.7 裸指针的四个阶段

| 阶段 | 状态 | 危险程度 |
|---|---|---|
| ① 对象创建 | 指针有效 | 正常 |
| ② `Destroy()` 之后、GC 之前 | 对象已标记垃圾，内存还在 | `IsValid()` 能挡住 |
| ③ GC 释放内存之后 | 内存还给系统 | 崩溃或读脏数据 |
| ④ 槽位被新对象复用 | 地址有效，但已经是**别的对象** | `IsValid()` 也挡不住，最阴险 |

阶段 ④ 是 UE 里最难查的 bug：`IsValid()` 返回 true，调用不崩，但操作的是另一个类的对象，逻辑莫名其妙全错。

**`if (Ptr)` 对 UObject 无效**，因为指针值非空，判断恒真。必须 `IsValid(Ptr)`。

想彻底避免阶段 ④：要么 `UPROPERTY()` 强引用（对象不会死），要么 `TWeakObjectPtr` 弱引用（死了自动失效）。裸指针存 UObject 属于放弃治疗。

### 91.8 选择流程

```
要存一个 UObject 引用
  → 是 UClass（要创建实例）？        → TSubclassOf<T>
  → 是资产，且可能用不上？            → TSoftObjectPtr<T>
  → 是我创建或拥有的？                → TObjectPtr<T>
  → 都不是（别人的对象）              → TWeakObjectPtr<T>
```

一句话记法：**我拥有的强引用，我观察的弱引用，可能不用的软引用，要创建实例的用 TSubclassOf。**



### 91.9 项目里弱引用的实际分布

全项目 `TWeakObjectPtr` 只有一处是手写的，其余都在委托和引擎内部：

| 位置 | 用法 | 性质 |
|---|---|---|
| `My_ProjectileActor.cpp:153` | `static TMap<TWeakObjectPtr<UWorld>, double>` | 手写，唯一一处 |
| `My_PassiveNiagaraComponent.cpp:30` | `AddWeakLambda(this, ...)` | 委托弱绑定 |
| `My_DebuffNiagaraComponent.cpp:46` | `AddWeakLambda(this, ...)` | 委托弱绑定 |
| `DebuffNiagaraComponent.cpp:27`（教程） | `AddWeakLambda(this, ...)` | 委托弱绑定 |

`My_ProjectileActor.cpp` 那处用得讲究：用 `World` 的弱指针当静态 map 的 key。World 销毁后 key 自动失效，而且 map 里存了 key 也**不会**让 World 无法回收。如果换成 `UWorld*` 做 key，PIE 多客户端反复开关会积累一堆野指针 key。

HUD 和 AI 控制器里一个弱引用都没有，因为那里存的都是**自己创建的对象**：

```cpp
// My_AuraHUD —— 都是 HUD 自己 NewObject / AddToViewport 出来的
TObjectPtr<UMy_AuraUserWidget> OverlayWidget;
TObjectPtr<UMy_OverlayWidgetController> OverlayWidgetController;

// My_AuraAIController —— 控制器自己创建的组件
TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;
```

这些用强引用完全正确，改成弱引用反而会被 GC 提前回收。



### 91.10 你其实一直在消费弱引用

四个地方是引擎内部用了弱指针，代码只是拿到结果：

**① Blackboard 的 `TargetActor`**

`UBlackboardComponent::SetValueAsObject` 内部把对象存进 `FBlackboardEntry`，对象值用的是 `TWeakObjectPtr<UObject>`。所以玩家死了，行为树里 `GetValueAsObject("TargetActor")` 自动返回 `nullptr`，AI 不会因为目标销毁而崩。

**② `ProjectileMovement->HomingTargetComponent`**

`My_ProjectileActor.h` 里那段注释就是这个机制的直接后果：

```cpp
/*
 * 【强引用成员】用来保住"追踪地面点"时临时造的那个虚拟组件，防止被GC回收。
 *
 * ProjectileMovement->HomingTargetComponent 是 TWeakObjectPtr，不构成强引用；
 * 不自己持有的话，追踪地面点时它会被回收 —— 表现为"飞一会儿突然不追踪了"。
 */
UPROPERTY()
TObjectPtr<USceneComponent> HomingTargetSceneComponent;
```

引擎故意用弱引用（追踪目标死了不该崩），代价是「你要追踪的东西得自己保住」。这是弱引用最典型的教科书案例。

**③ `FGameplayEffectContext`**

里面的 `Instigator` / `EffectCauser` 都是 `TWeakObjectPtr`。敌人死了，飞行中的投射物命中时不会因为读一个已销毁的施法者而崩溃。

**④ `AddWeakLambda`**

```cpp
CombatInterface->GetOnASCRegistered().AddWeakLambda(this, [this](UAbilitySystemComponent* InASC) { ... });
```

内部存一个 `TWeakObjectPtr<UObject>`，广播时先 `IsValid()` 再执行。换成 `AddLambda` 的话，组件销毁后委托还挂着，一广播就崩。

结论：**游戏逻辑层本来就很少出现弱引用**。它主要活在引擎内部（GAS、AI、动画、Slate）、委托绑定、跨系统的观察关系里。不要为了用而用。

### 91.11 TWeakObjectPtr 与 TWeakPtr 别搞混

| | 配对谁 | 管什么 |
|---|---|---|
| `TWeakObjectPtr<T>` | `TObjectPtr<T>` / `UPROPERTY` | UE 的 GC |
| `TWeakPtr<T>` | `TSharedPtr<T>` | 引用计数 |

前者是「UObject 世界」的弱引用，后者是「普通 C++ 世界」的弱引用，**互不通用**：`TWeakObjectPtr` 只能装 UObject 派生类，`TWeakPtr` 只能配 `TSharedPtr`。

普通 C++ 类（非 UObject）在 UE 里的对应关系：

```cpp
TUniquePtr<FMyThing> A;   // 约等于 std::unique_ptr，独占，不能拷贝
TSharedPtr<FMyThing> B;   // 约等于 std::shared_ptr，引用计数，共享
TWeakPtr<FMyThing>   C;   // 配 TSharedPtr 用，不增加计数
```

UObject 及其子类**禁止** `new` / `delete`：用 `NewObject<>()` / `SpawnActor<>()` 创建，交给 GC 销毁。手动 `delete` 一个 UObject 会破坏 GC 的内部记录，直接崩。

---

## 九十二、GameInstance 与出生点：跨关卡状态怎么传（★）

### 92.1 切关卡会销毁什么

`OpenLevel` 做的事：销毁当前 `UWorld`（连同 GameMode、HUD、PlayerController、所有 Actor、所有 Widget），加载新 World，按配置 spawn 新 GameMode。

旧的 GameMode 是被**销毁**的，新的是**凭空创建**的，两者之间没有调用栈相连。所以「玩家选了哪个档」这件事，如果不提前存起来，切关卡那一刻就永久丢失。

| 对象 | 切关卡后 |
|---|---|
| GameMode / HUD / Widget / ViewModel | 销毁 |
| `SelectedSlot` 指针 | 悬空 |
| `.sav` 文件 | 还在（磁盘） |
| `UGameInstance` | **原地不动** |

函数调用是递纸条，关卡切换是搬办公室。旧办公室清空，新办公室全新装修，东西只能提前放进公共仓库。

### 92.2 UGameInstance 的定位

引擎在游戏启动时创建，退出游戏才销毁。一个进程一份（PIE 多客户端各一份）。它不是 Actor，不挂在任何 World 上，所以切关卡时不受影响。

`UMy_AuraGameInstance` 只放三个字段：

```cpp
UPROPERTY() FString LoadSlotName = FString();
UPROPERTY() int32   LoadSlotIndex = 0;
UPROPERTY() FName   PlayerStartTag = FName();
```

三个都是「跨关卡必须记住的坐标」。游戏数据（等级、属性、位置）一个都不放——那些属于 SaveGame。

### 92.3 为什么坐标不能放进存档

因为循环依赖：

```
要读 PlayerStartTag  →  要先打开 .sav
                     →  要先知道 SlotName
                     →  SlotName 只能来自 GameInstance
```

存档文件**不可能记录自己的文件名**——读取它之前就得先知道文件名。这是逻辑上的自指。

所以 `LoadSlotName` / `LoadSlotIndex` 在架构上只能放 GI。把 Tag 塞进 SaveGame 并不能消除对 GI 的依赖，只是把「读一个字段」变成「一次文件 IO + 反序列化」。

### 92.4 为什么 PlayerStartTag 也放 GI，而不是只放磁盘

`PlayerStartTag` 确实是玩家进度，必须进存档。但它的**读取时机**很特殊：`ChoosePlayerStart` 每次 `RestartPlayer` 都调（进关卡 1 次 + 每次死亡重生 1 次）。

| | GI 缓存 | 每次读盘 |
|---|---|---|
| 取值成本 | 读一个 `FName`，纳秒级 | `DoesSaveGameExist` + `LoadGameFromSlot` 全量反序列化，毫秒级 |
| 需要同步 | 要（存盘时回填） | 不要 |
| 文件损坏 | 不受影响 | 取不到值 |

教程选了前者：**多维护一个字段，换热路径不碰 IO**。

还有一个硬约束：`ChoosePlayerStart` 早于 `GameMode::BeginPlay`。因为 PlayerController 的 `Login` / `PostLogin` 在 `World->BeginPlay()` 之前就完成了。所以「让 GameMode 在 BeginPlay 里读一次存成成员」这条路走不通——需要它的时候它还没初始化。

能跨过这个时序、又能在 spawn 瞬间零成本取值的对象，只有 GameInstance。

### 92.5 三条写入路径

| 时机 | 谁写 | 写入的值 |
|---|---|---|
| 新建存档 | `NewSlotButtonPressed` | `DefaultPlayerStartTag` |
| 点 Play | `PlayButtonPressed` | `SelectedSlot->PlayerStartTag`（来自磁盘） |
| **游戏内存档点** | `SaveInGameProgressData` | 新存档点的 Tag，**同时回填 GI** |

第三条是关键。没有它，玩家在 CP2 存档后死亡，GI 里还是进游戏时的 CP1，重生会退回起点。

```cpp
// 教程 AuraGameModeBase.cpp:73
AuraGameInstance->PlayerStartTag = SaveObject->PlayerStartTag;
```

这一行让 GI 成为磁盘的镜像。它存在的唯一意义，就是让 `ChoosePlayerStart` 不必读盘。

### 92.6 SlotVM 是中间站

`PlayerStartTag` 在三个地方各有一份：`.sav`、`SlotVM`、`GI`。VM 那份不是冗余：

1. `LoadData` 读盘时的落点（`.sav` → VM）
2. `SaveSlotData` 存盘时的源（VM → `.sav`）
3. `PlayButtonPressed` 抄给 GI（VM → GI）

缺了 VM 这份，「从主菜单读已有存档进游戏」的出生点会永远错——`LoadData` 读出来的 Tag 没地方放，`Play` 时只能写默认值。

这也解释了为什么 `My_LoadScreenSaveGame` 和 `My_MVVM_LoadSlot` 的字段几乎一模一样：**同一份数据在磁盘世界和内存世界的两份拷贝**。

字段写法由「要不要驱动 UI」决定，不由重要程度决定：

| 字段 | 写法 | 原因 |
|---|---|---|
| `PlayerName` / `MapName` | private + `FieldNotify` + `Setter/Getter` | 显示在界面上，值变化要广播 |
| `PlayerStartTag` / `MapAssetName` | public | 纯数据，不上界面 |

`NewSlotButtonPressed` 里 `VM->PlayerStartTag = DefaultPlayerStartTag` 之后，第四步再从 VM 读出来抄给 GI，值完全一样，只是转了一手。教程是两次都直接问 GameMode，功能等价。统一从 VM 读的好处是：GI 的值永远来自 VM，而 VM 的来源由调用方决定（新建档来自 Default，读档来自磁盘）——一个出口，两个入口。



### 92.7 ChoosePlayerStart 的四级优先级

```cpp
AActor* AMyGameModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), FoundActors);
	if (FoundActors.IsEmpty()) return nullptr;

	FName DesiredTag = DefaultPlayerStartTag;
	if (const UMy_AuraGameInstance* MyGameInstance = Cast<UMy_AuraGameInstance>(GetGameInstance()))
	{
		if (!MyGameInstance->PlayerStartTag.IsNone())
		{
			DesiredTag = MyGameInstance->PlayerStartTag;
		}
	}

	AActor* DefaultTagActor = nullptr;
	for (AActor* Actor : FoundActors)
	{
		APlayerStart* PlayerStart = Cast<APlayerStart>(Actor);
		if (!PlayerStart) continue;

		if (!DesiredTag.IsNone() && PlayerStart->PlayerStartTag == DesiredTag)
		{
			return PlayerStart;
		}

		if (DefaultTagActor == nullptr && !DefaultPlayerStartTag.IsNone()
			&& PlayerStart->PlayerStartTag == DefaultPlayerStartTag)
		{
			DefaultTagActor = PlayerStart;
		}
	}

	return DefaultTagActor ? DefaultTagActor : FoundActors[0];
}
```

四级降级：

| 级 | 条件 | 结果 |
|---|---|---|
| 1 | GI 的 Tag 命中 | 用那个点 |
| 2 | 没命中，但有 `DefaultPlayerStartTag` 对应的点 | 退回默认点 |
| 3 | 都没有 | `FoundActors[0]`，顺序不保证 |
| 4 | 关卡里一个 PlayerStart 都没有 | `nullptr` → 引擎退回 WorldSettings（0,0,0），掉虚空 |

第 2 级需要「顺手记」：循环里不 return，但把匹配 `DefaultPlayerStartTag` 的第一个点存进 `DefaultTagActor`。`DefaultTagActor == nullptr` 这个条件保证只记第一个。没有它，「GI 是 CP3、关卡里只有 CP1」时会直接掉到第 3 级的随机点。

`!DesiredTag.IsNone()` 这个前置判断是防「想要空名字」——`DesiredTag` 为 `None` 时跳过匹配，避免误选一个同样没配 Tag 的点。

四种典型场景：

| 场景 | GI 的 Tag | 走的路径 |
|---|---|---|
| 正常读档 | `CP2` | 第 1 级，命中 |
| 旧存档（无该字段） | `None` | 第 2 级，退回默认点 |
| 编辑器直接 Play | `None`（GI 没被写过） | 第 2 级，退回默认点 |
| GI 有值但关卡里没这个点 | `CP9` | 第 2 级，退回默认点 |
| GameInstance Class 配错 | Cast 失败 | 第 2 级，退回默认点（但读档信息全丢） |

注意第三种和第四种都会落到第 2 级，但原因不同：前者是「没有来源」，后者是「来源无效」。所以 `DefaultPlayerStartTag` **必须配**——没配时 `DesiredTag` 和 `DefaultTagActor` 双双为 `None`，直接掉到第 3 级的随机点。

### 92.8 为什么不直接在存档里存 FVector + FRotator

技术上可行，很多游戏就是这么做的。用 Tag 有三个理由：

1. **安全**：玩家可能在跳跃中、坠落中、被击退时存档，读档直接在那个坐标生成容易卡墙或掉进虚空。设计好的出生点不存在这个问题。
2. **朝向可控**：面朝哪里在关卡里摆好比在代码里算直观。
3. **省体积**：一个 `FName` vs 7 个 `float`。

代价是关卡设计师必须把每个点摆好、命名好。用设计师的工作量换程序的安全性。

### 92.9 ACheckpoint 继承 APlayerStart

```cpp
class ACheckpoint : public APlayerStart, public ISaveInterface, public IHighlightInterface
```

存档点**本身就是出生点**。所以：

- `GetAllActorsOfClass(APlayerStart::StaticClass())` 会把所有 Checkpoint 一起找到（子类也算）
- 摆一个存档点，同时定义了「碰到它存档」和「从这里读档」
- 不需要额外维护「存档点 ↔ 出生点」的对照表

**注意：教程的 `ACheckpoint` 在 My_ 项目里不工作**，两个原因：

1. 它 `Cast<AAuraGameModeBase>`，而 My_ 的 GameMode 是 `AMyGameModeBase`。两者都继承 `AGameModeBase`，是**兄弟不是父子** → Cast 永远失败，里面所有存档逻辑不执行
2. 它判断 `Implements<UPlayerInterface>()`，而 My_ 角色实现的是 `IMy_PlayerInterface` → 返回 false，函数第一行就退出

所以必须自己写 `AMy_Checkpoint`：继承 `APlayerStart`，Cast 到 `AMyGameModeBase`，走 `IMy_PlayerInterface::Execute_SaveProgress`。



### 92.10 ViewModel 里怎么拿 GameInstance

`GetGameInstance()` 是 `AActor` / `UUserWidget` / `UWorld` 的成员，**不是 `UObject` 的**。ViewModel 继承 `UMVVMViewModelBase` → `UObject`，直接调会编译报「无法解析符号」。

| 类 | 有 `GetGameInstance()` |
|---|---|
| `AActor`（GameMode / HUD / Character） | 有 |
| `UUserWidget` | 有 |
| `UWorld` | 有 |
| `UObject`（ViewModel / SaveGame / DataAsset） | **没有** |

三种写法：

```cpp
// ① 借已有的 Actor（推荐：不依赖 Outer 链）
Cast<UMy_AuraGameInstance>(MyGameMode->GetGameInstance())

// ② 走 GameplayStatics（内部解析 Outer 链找 World）
UGameplayStatics::GetGameInstance(this)

// ③ 从 World 拿（UObject::GetWorld() 在 ViewModel 上返回 nullptr，不推荐）
GetWorld()->GetGameInstance()
```

选 ① 的原因：`MyGameMode` 已经在手上且判过空，不用再解析 Outer 链，意图也更清楚。

`UGameplayStatics::GetGameMode(this)` 能工作，是因为它的参数是 `const UObject* WorldContextObject`，内部会顺着 Outer 链找 World——同一个机制。

### 92.11 引擎原生也支持按 Tag 出生

`FindPlayerStart` 的第一段代码：

```cpp
if (!IncomingName.IsEmpty())
{
	const FName IncomingPlayerStartTag = FName(*IncomingName);
	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		if (Start->PlayerStartTag == IncomingPlayerStartTag)
			return Start;                 // 直接返回，不进 ChoosePlayerStart
	}
}
```

`IncomingName` 来自 URL 的 `?PlayerStart=CP1` 参数。所以这一行就能实现重写 `ChoosePlayerStart` 的全部功能：

```cpp
UGameplayStatics::OpenLevel(this, FName("AuraMap"), true, TEXT("?PlayerStart=CP1"));
```

教程没这么用，是因为 `Options` 是裸字符串，参数多了要自己拼、自己转义、自己解析，容易出错。走 GameInstance 至少是类型安全的。

### 92.12 重写 ChoosePlayerStart 的两个副作用

**① PIE 的 Play From Here 失效**

引擎默认实现里：

```cpp
if (PlayerStart->IsA<APlayerStartPIE>()) { FoundPlayerStart = PlayerStart; break; }
```

`APlayerStartPIE` 是右键 **Play From Here** 时临时生成的出生点，默认实现永远优先选它。重写后这段被绕过，调试时按 Play From Here，角色还是出现在你指定的点。

**② 不能返回 nullptr**

`FindPlayerStart` 里：

```cpp
if (BestStart == nullptr)
{
	UE_LOG(LogGameMode, Log, TEXT("FindPlayerStart: PATHS NOT DEFINED or NO PLAYERSTART with positive rating"));
	BestStart = World->GetWorldSettings();   // 退回 0,0,0
}
```

所以兜底必须返回一个真实 Actor。日志里出现那条 `PATHS NOT DEFINED` 就说明关卡里一个 PlayerStart 都没有。

### 92.13 一句话总结

> **GameInstance 存「我在哪」，SaveGame 存「我到过哪」。**
> 前者是打开后者的钥匙，所以钥匙不能锁在箱子里。
> 出生点标记两头都要有：磁盘上是持久记录，GI 里是给 `ChoosePlayerStart` 的热缓存。

---

## 九十三、VM / GameInstance / SaveGame 三者的数据流（★）

这一章把存档系统里三个存储的关系画成图，配代码对照。看懂两张图，整条链路就通了。

### 93.1 三个存储的定位

一句话：**VM 是草稿纸，GI 是钥匙，SG 是保险箱。** 草稿纸用完就扔，钥匙随身带着，东西在保险箱里。

| | 全称 | 存什么 | 活多久 | 谁能读写 |
|---|---|---|---|---|
| **VM** | `UMy_MVVM_LoadSlot` | 界面正在显示的那份数据 | 一个关卡 | 双向：能读盘也能写盘 |
| **GI** | `UMy_AuraGameInstance` | 只有坐标（`LoadSlotName` / `LoadSlotIndex` / `PlayerStartTag`） | 整个游戏会话 | 单向：只从 VM 拿，只给 GameMode 读 |
| **SG** | `UMy_LoadScreenSaveGame` | 全部游戏数据 | 永久（磁盘文件） | 由 GameMode 代为读写 |

三个存储的字段几乎一模一样，这不是冗余，是**同一份数据在三个不同生命周期里各存了一份**。少任何一份，对应的场景就断链。



### 93.2 六条数据流

<svg viewBox="0 0 680 400" width="100%" xmlns="http://www.w3.org/2000/svg">
<defs>
<marker id="arrow93" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
<path d="M2 1L8 5L2 9" fill="none" stroke="context-stroke" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>
</marker>
</defs>
<rect x="40" y="70" width="170" height="250" rx="12" fill="#633806" stroke="#EF9F27" stroke-width="0.5"/>
<text x="56" y="96" font-family="sans-serif" font-size="14" font-weight="500" fill="#FAC775">存档文件 .sav</text>
<text x="56" y="118" font-family="sans-serif" font-size="12" fill="#EF9F27">磁盘上的持久数据</text>
<line x1="56" y1="134" x2="194" y2="134" stroke="#EF9F27" stroke-width="0.5" opacity="0.4"/>
<text x="56" y="158" font-family="monospace" font-size="12" fill="#FAC775">PlayerName</text>
<text x="56" y="180" font-family="monospace" font-size="12" fill="#FAC775">PlayerStartTag</text>
<text x="56" y="202" font-family="monospace" font-size="12" fill="#FAC775">MapName</text>
<text x="56" y="224" font-family="monospace" font-size="12" fill="#FAC775">SlotStatus</text>
<text x="56" y="262" font-family="sans-serif" font-size="12" fill="#EF9F27">退出游戏也不会丢</text>
<text x="56" y="284" font-family="sans-serif" font-size="12" fill="#EF9F27">下次启动靠它恢复</text>
<rect x="270" y="70" width="170" height="90" rx="10" fill="#0F6E56" stroke="#9FE1CB" stroke-width="0.5"/>
<text x="286" y="94" font-family="sans-serif" font-size="14" font-weight="500" fill="#E1F5EE">SlotVM</text>
<text x="286" y="114" font-family="sans-serif" font-size="12" fill="#9FE1CB">3 个，主菜单专用</text>
<text x="286" y="136" font-family="sans-serif" font-size="12" fill="#5DCAA5">切关卡即销毁</text>
<rect x="270" y="200" width="170" height="90" rx="10" fill="#085041" stroke="#5DCAA5" stroke-width="0.5"/>
<text x="286" y="224" font-family="sans-serif" font-size="14" font-weight="500" fill="#E1F5EE">GameInstance</text>
<text x="286" y="244" font-family="sans-serif" font-size="12" fill="#9FE1CB">全局唯一，只存坐标</text>
<text x="286" y="266" font-family="sans-serif" font-size="12" fill="#5DCAA5">跨关卡存活</text>
<rect x="490" y="200" width="150" height="90" rx="10" fill="#444441" stroke="#B4B2A9" stroke-width="0.5"/>
<text x="506" y="224" font-family="sans-serif" font-size="14" font-weight="500" fill="#D3D1C7">GameMode</text>
<text x="506" y="244" font-family="sans-serif" font-size="12" fill="#B4B2A9">每关卡一个</text>
<text x="506" y="266" font-family="sans-serif" font-size="12" fill="#888780">搬运 + 决策</text>
<rect x="490" y="320" width="150" height="56" rx="10" fill="#2C2C2A" stroke="#888780" stroke-width="0.5"/>
<text x="565" y="340" font-family="sans-serif" font-size="13" font-weight="500" fill="#D3D1C7" text-anchor="middle" dominant-baseline="central">PlayerStart</text>
<text x="565" y="358" font-family="sans-serif" font-size="12" fill="#888780" text-anchor="middle" dominant-baseline="central">角色在这里生成</text>
<path d="M214 92 L262 92" fill="none" stroke="#EF9F27" stroke-width="1.5" marker-end="url(#arrow93)"/>
<text x="238" y="80" font-family="sans-serif" font-size="12" fill="#FAC775" text-anchor="middle">①</text>
<path d="M262 130 L214 130" fill="none" stroke="#EF9F27" stroke-width="1.5" marker-end="url(#arrow93)"/>
<text x="238" y="122" font-family="sans-serif" font-size="12" fill="#FAC775" text-anchor="middle">②</text>
<path d="M355 164 L355 196" fill="none" stroke="#9FE1CB" stroke-width="1.5" marker-end="url(#arrow93)"/>
<text x="366" y="182" font-family="sans-serif" font-size="12" fill="#9FE1CB" text-anchor="middle">③</text>
<path d="M444 245 L486 245" fill="none" stroke="#9FE1CB" stroke-width="1.5" marker-end="url(#arrow93)"/>
<text x="465" y="235" font-family="sans-serif" font-size="12" fill="#9FE1CB" text-anchor="middle">④</text>
<path d="M565 294 L565 316" fill="none" stroke="#B4B2A9" stroke-width="1.5" marker-end="url(#arrow93)"/>
<text x="576" y="308" font-family="sans-serif" font-size="12" fill="#B4B2A9" text-anchor="middle">⑤</text>
<path d="M266 245 L214 245" fill="none" stroke="#EF9F27" stroke-width="1.5" stroke-dasharray="4 3" marker-end="url(#arrow93)"/>
<text x="238" y="235" font-family="sans-serif" font-size="12" fill="#EF9F27" text-anchor="middle">⑥</text>
</svg>

六条边对应的代码：

| 边 | 时机 | 函数 | 做什么 |
|---|---|---|---|
| ① | 主菜单 HUD `BeginPlay` | `LoadData()` | 读磁盘 → 填 VM 的三个字段 |
| ② | 新建存档 | `SaveSlotData()` | VM → SaveGame 对象 → `SaveGameToSlot` |
| ③ | 点 Play | `PlayButtonPressed()` | VM 的坐标 → GI 的三个字段 |
| ④ | 进关卡、`RestartPlayer` | `ChoosePlayerStart()` | 读 GI 的 Tag → 挑 PlayerStart |
| ⑤ | 引擎内部 | `SpawnDefaultPawnAtTransform` | 在选中点生成角色 |
| ⑥ | 碰存档点 | `SaveInGameProgressData()` | 用 GI 坐标读盘 → 改字段 → 写盘 + 回填 GI |

① 到 ⑤ 已经在代码里跑通，⑥ 属于「游戏内存档」那条链，需要 `IMy_PlayerInterface::SaveProgress` + `AMy_Checkpoint` 配合。

### 93.3 三个关键性质

**① 只有 VM 是双向的。** 它既能从磁盘读（①），也能往磁盘写（②），因为它是「编辑中的那份草稿」。GI 只有入（③）和出（④），它不直接碰磁盘。

**② 磁盘是唯一的真相源。** VM 和 GI 都是它的副本：

- VM 的副本 = 「界面上正在显示的那份」，切关卡就没了
- GI 的副本 = 「我现在在用哪把钥匙」，退出游戏就没了

**③ ⑥ 这条边同时做两件事，别搞混：**

```cpp
GI->PlayerStartTag = SaveObject->PlayerStartTag;                                    // 回填 GI（给死亡重生用）
UGameplayStatics::SaveGameToSlot(SaveObject, GI->LoadSlotName, GI->LoadSlotIndex);   // 写盘（给退出再进用）
```

写盘那行保证「退出游戏再进，还在 CP2」；回填那行保证「被 Boss 打死重开，也在 CP2」。少任何一行都会出问题，但表现不同（见 93.6～93.9）。

### 93.4 生命周期：谁活多久

```
启动游戏 ──────────────────────────────────────────── 退出游戏
  │                                                      │
  │  GI 诞生 ───────────────────────────────────────── GI 销毁
  │
  │  主菜单关卡        │  游戏关卡           │  回主菜单
  │  VM 诞生 → VM 销毁 │  新 VM → 销毁       │  新 VM
  │
  │  .sav ──────────────────────────────────────────── 一直在
```

- **VM 短命** → 只能当「当前界面的临时状态」，不能指望它跨关卡
- **GI 会话级** → 能跨关卡，但退出就没了，所以不能当存储
- **.sav 永久** → 唯一能跨「一次游戏运行」的东西

### 93.5 判断口诀：这个值需要活多久

写代码时问自己一句：

| 需要活到 | 放哪 |
|---|---|
| 这个界面关掉 | 局部变量 |
| 这个关卡结束 | VM / GameMode 成员 |
| 下次进关卡（死亡重生） | **GI** |
| 下次启动游戏 | **SaveGame + 磁盘** |

`PlayerStartTag` 同时需要「死亡重生」和「下次启动」两种，所以它**两处都要存**——这就是为什么在 VM、SG、GI 三个地方都看到了它，不是重复，是三个不同的生命周期各要一份。



### 93.6 写盘与回填：一条边喂两个消费者

<svg viewBox="0 0 680 410" width="100%" xmlns="http://www.w3.org/2000/svg">
<defs>
<marker id="arrow93b" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
<path d="M2 1L8 5L2 9" fill="none" stroke="context-stroke" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>
</marker>
</defs>
<rect x="250" y="40" width="180" height="44" rx="10" fill="#444441" stroke="#B4B2A9" stroke-width="0.5"/>
<text x="340" y="62" font-family="sans-serif" font-size="13" font-weight="500" fill="#D3D1C7" text-anchor="middle" dominant-baseline="central">玩家碰到 CP2 存档点</text>
<rect x="100" y="130" width="180" height="56" rx="10" fill="#633806" stroke="#EF9F27" stroke-width="0.5"/>
<text x="190" y="150" font-family="sans-serif" font-size="13" font-weight="500" fill="#FAC775" text-anchor="middle" dominant-baseline="central">写盘 SaveGameToSlot</text>
<text x="190" y="170" font-family="sans-serif" font-size="12" fill="#EF9F27" text-anchor="middle" dominant-baseline="central">文件里变成 CP2</text>
<rect x="400" y="130" width="180" height="56" rx="10" fill="#085041" stroke="#5DCAA5" stroke-width="0.5"/>
<text x="490" y="150" font-family="sans-serif" font-size="13" font-weight="500" fill="#9FE1CB" text-anchor="middle" dominant-baseline="central">回填 GI 的 Tag</text>
<text x="490" y="170" font-family="sans-serif" font-size="12" fill="#5DCAA5" text-anchor="middle" dominant-baseline="central">内存里变成 CP2</text>
<rect x="100" y="240" width="180" height="56" rx="10" fill="#412402" stroke="#BA7517" stroke-width="0.5"/>
<text x="190" y="260" font-family="sans-serif" font-size="13" font-weight="500" fill="#FAC775" text-anchor="middle" dominant-baseline="central">退出游戏再进</text>
<text x="190" y="280" font-family="sans-serif" font-size="12" fill="#EF9F27" text-anchor="middle" dominant-baseline="central">走主菜单读盘</text>
<rect x="400" y="240" width="180" height="56" rx="10" fill="#04342C" stroke="#1D9E75" stroke-width="0.5"/>
<text x="490" y="260" font-family="sans-serif" font-size="13" font-weight="500" fill="#9FE1CB" text-anchor="middle" dominant-baseline="central">被怪打死重生</text>
<text x="490" y="280" font-family="sans-serif" font-size="12" fill="#5DCAA5" text-anchor="middle" dominant-baseline="central">不走主菜单</text>
<rect x="250" y="340" width="180" height="44" rx="10" fill="#2C2C2A" stroke="#888780" stroke-width="0.5"/>
<text x="340" y="362" font-family="sans-serif" font-size="13" font-weight="500" fill="#D3D1C7" text-anchor="middle" dominant-baseline="central">两种情况下都生在 CP2</text>
<path d="M340 84 C340 110 190 104 190 126" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
<path d="M340 84 C340 110 490 104 490 126" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
<path d="M190 186 L190 236" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
<path d="M490 186 L490 236" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
<path d="M190 296 C190 322 340 312 340 336" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
<path d="M490 296 C490 322 340 312 340 336" fill="none" stroke="#888780" stroke-width="1.5" marker-end="url(#arrow93b)"/>
</svg>

关键在于：**这是两条完全不同的路。**

- **退出再进**要经过主菜单，主菜单 `LoadData` 会读盘，所以它能拿到最新数据
- **死亡重生不经过主菜单**，`PlayerDied` 直接 `OpenLevel`，没有读盘这一步，只能靠 GI

### 93.7 正确情况的时间线

```
10:00  主菜单选档 → PlayButtonPressed → GI.PlayerStartTag = "CP1"
       ↓ OpenLevel
10:30  玩家走到 CP2，碰到存档点
       SaveProgress("CP2")：
         SaveObject = RetrieveInGameSaveData();    // 读盘，拿到一份内存拷贝
         SaveObject->PlayerStartTag = "CP2";       // 改拷贝
         SaveInGameProgressData(SaveObject):
           ├─ GI.PlayerStartTag = "CP2";           // 回填
           └─ SaveGameToSlot(SaveObject, ...);     // 写盘
10:31  被 Boss 打死
       PlayerDied → OpenLevel（不经过主菜单、不读盘）
       ChoosePlayerStart 读 GI = "CP2" → 生在 CP2 ✓
```

`SaveObject` 是 `RetrieveInGameSaveData()` 刚读出来的**一份内存拷贝**，和磁盘文件、和 GI 都没有连接。改它不会自动同步到任何地方，所以两个同步动作都得手写。

### 93.8 反例 A：只写盘，不写回填

```cpp
// 删掉这行：GI->PlayerStartTag = SaveObject->PlayerStartTag;
UGameplayStatics::SaveGameToSlot(SaveObject, ...);   // 只写盘
```

```
10:31  被 Boss 打死 → GI 里还是 10:00 写进去的 "CP1"
       ChoosePlayerStart 读 GI = "CP1" → 生在 CP1 ✗
       玩家：我明明在 CP2 存的档，怎么回到起点了？
```

但这时候**退出游戏再进反而是对的**，因为主菜单 `LoadData` 会从磁盘读到 `"CP2"`，再经 VM 灌进 GI。

**表现特征：退出重进正常，一死就回到很早的点。** 这个 bug 最迷惑人，因为它一半对一半错。

### 93.9 反例 B：只回填，不写盘

```cpp
GI->PlayerStartTag = SaveObject->PlayerStartTag;   // 只回填
// 删掉 SaveGameToSlot
```

```
10:31  被 Boss 打死 → GI = "CP2" → 生在 CP2 ✓
       但磁盘上还是 "CP1"
11:00  退出游戏 → GI 销毁
11:01  重新启动 → 主菜单 LoadData 读到 "CP1" → 生在 CP1 ✗
       玩家：我明明存过 CP2，进度全没了
```

**表现特征：这一局内一切正常，一退出游戏就丢进度。** 这种更糟，因为玩家可能玩两小时才发现。

### 93.10 对照表与一句话

| 场景 | 数据从哪来 | 依赖写盘 | 依赖回填 |
|---|---|---|---|
| 退出游戏 → 重新启动 → 点 Play | 磁盘 → VM → GI | **必须** | 不需要 |
| 被怪打死 → 重开当前关卡 | 只有 GI | 不需要 | **必须** |

> **写盘管「跨进程」，回填管「跨关卡」。**
> 退出游戏是进程结束，GI 全丢，只能靠磁盘；死亡重生是关卡重建，进程还在，GI 还活着——但它里面得是最新值。

## 九十四、存档点 Checkpoint：从踩进球到写盘（★）

这一章把 `AMy_CheckPoint` 的整条链路拆开：为什么继承 `APlayerStart`、组件怎么装配、为什么要「先读再改再写」。

### 94.1 为什么继承 APlayerStart

`ChoosePlayerStart_Implementation` 里是这样捞出生点的：

```cpp
TArray<AActor*> FoundActors;
UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), FoundActors);
```

它按 `APlayerStart` 类型捞，所以**存档点只要继承 `APlayerStart`，它本身就是合法的出生点**，不用在旁边再摆一个 `PlayerStart` 跟它对位。

顺带白拿一个成员：`PlayerStartTag` 是 `APlayerStart` 自带的，正好用来当存档点的唯一标识。不用自己再声明一个 `FName`。

### 94.2 组件装配：构造期和运行期是两套 API

```cpp
CheckpointMesh = CreateDefaultSubobject<UStaticMeshComponent>("CheckpointMesh");
CheckpointMesh->SetupAttachment(GetRootComponent());
CheckpointMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
Sphere->SetupAttachment(CheckpointMesh);
```

`CreateDefaultSubobject` 只在构造函数里能调，意思是「给这个 Actor 装配一个生来就有的零件」。

| 做的事 | 构造期 | 运行期 |
|---|---|---|
| 创建对象 | `CreateDefaultSubobject` | `NewObject` |
| 挂载 | `SetupAttachment` | `AttachToComponent` |
| 改碰撞 | `SetCollisionEnabled` 直接设 | `SetCollisionProfileName` + 刷新 |

在构造函数里调运行期那套，轻则无效重则崩，因为那时组件还没注册。

注意 `Sphere->SetupAttachment(CheckpointMesh)` 挂的是**网格**而不是根组件。这样蓝图里缩放网格，球会跟着变大，不用两处分别调。

### 94.3 为什么不用 TSubclassOf

这是两类东西，区别只在**什么时候产生实例**：

| | `CreateDefaultSubobject` | `TSubclassOf<T>` |
|---|---|---|
| 时机 | 构造期，Actor 一出生就有 | 运行期，等某一步才生成 |
| 用途 | 这个 Actor 的**组成部分** | 一个**外部对象**的类 |
| 场景 | 网格、碰撞球、弹簧臂、相机 | `SpawnActor`、`GiveAbility`、`CreateWidget` |

组件是「生来就带着的部件」，不是出门再买的东西。而且 `CreateDefaultSubobject` 建出来的对象会成为 CDO 的一部分，蓝图子类继承时自动复制一份，不用在蓝图里手动添加。

项目里 `TSubclassOf` 的用法全都在「等一个实例」：

```cpp
TSubclassOf<UMy_LoadScreenSaveGame> LoadScreenSaveGameClass;  // 等 CreateSaveGameObject
TSubclassOf<UGameplayAbility> StartupAbility;                 // 等 GiveAbility
TSubclassOf<UUserWidget> WidgetClass;                         // 等 CreateWidget
```

### 94.4 UPROPERTY 的三个修饰符

```cpp
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
TObjectPtr<UStaticMeshComponent> CheckpointMesh;
```

| 修饰符 | 含义 |
|---|---|
| `UPROPERTY()` | 进反射系统：GC 认它、编辑器序列化它、蓝图看得到它 |
| `VisibleAnywhere` | 细节面板里能看到，但**不能替换成别的组件** |
| `BlueprintReadOnly` | 蓝图能读指针，不能重新赋值 |

限制是有意的：如果蓝图能把 `CheckpointMesh` 重新指到另一个组件上，构造里写的挂载和碰撞设置就全失效了。**换模型要换 StaticMesh 资产，不是换组件。**

### 94.5 碰撞：一个当实体，一个当触发器

```cpp
// 网格：实体
CheckpointMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
CheckpointMesh->SetCollisionResponseToAllChannels(ECR_Block);

// 球：只做触发
Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
```

球先全 `Ignore`，再单独把 `ECC_Pawn` 设成 `Overlap`。这样子弹（Projectile 通道）、地形查询都不会误触发。

但敌人也是 `Pawn`，光靠碰撞分不开人和鬼，所以还要在回调里过滤：

```cpp
if (!IsValid(OtherActor) || !OtherActor->Implements<UMy_PlayerInterface>()) return;
```

### 94.6 触发链路的四步

```text
玩家胶囊 Overlap 到 Sphere
  └─ OnSphereOverlap
      ├─ ① Implements<UMy_PlayerInterface> 过滤，敌人踩进来直接 return
      ├─ ② bReached = true
      ├─ ③ Execute_SaveProgress(OtherActor, PlayerStartTag)
      │      └─ 玩家那边：读档 → 改 PlayerStartTag → 写盘 + 回填 GI
      └─ ④ HandleGlowEffects()
             ├─ 关掉 Sphere 碰撞，避免站着不动反复存档
             ├─ 换动态材质
             └─ CheckpointReached(MID)   ← BlueprintImplementableEvent，表现交给蓝图
```

`bReached` 标了 `SaveGame`，但**要真的被序列化，得走 `ISaveInterface` + `SaveWorldState`/`LoadWorldState`**。项目里还没有 My_ 版的这套接口，所以读档后存档点会变回未点亮。功能不影响（再踩一次就重存），只是视觉上没记住。

### 94.7 读—改—写：为什么必须 RetrieveInGameSaveData

```cpp
UMy_LoadScreenSaveGame* SaveData = MyGameMode->RetrieveInGameSaveData();
if (!SaveData) return;
SaveData->PlayerStartTag = CheckpointTag;
MyGameMode->SaveInGameProgressData(SaveData);
```

**内存里没有常驻的存档对象。** 主菜单新建存档时那个 `LoadScreenSaveGame` 指针，写完盘就没人引用了，下一次 GC 就回收。磁盘上留下的是 `.sav`，内存里什么都没剩。GI 里只有 `LoadSlotName` / `LoadSlotIndex` 两个坐标，只告诉 GameMode 该找哪个文件，不告诉它文件里有什么。

所以省掉「读」会出大事：

```cpp
auto* SaveData = NewObject<UMy_LoadScreenSaveGame>();  // 全是默认值
SaveData->PlayerStartTag = CheckpointTag;
SaveGameToSlot(SaveData, ...);                         // 整个文件被覆盖
```

`PlayerName` 变 `"Default Name"`、`MapName` 变空、`SlotStatus` 变回 `Vacant`——**玩家的整个存档被一个空档覆盖掉**。

`RetrieveInGameSaveData()` 内部就一句：

```cpp
return GetSaveSlotData(MyGameInstance->LoadSlotName, MyGameInstance->LoadSlotIndex);
```

而 `GetSaveSlotData` 就是 `LoadGameFromSlot`，把 `.sav` 反序列化成一个新对象。**读出来的对象才带着原有数据，你只需要覆盖那一两个字段。**

不把存档对象缓存在 GI 里的理由有两条：

1. 内存和磁盘容易不一致。改了字段忘了写盘，内存里就留着一份「看起来已经保存」的假数据，调试时极难排查
2. 没必要。几个字符串和整数，读写开销可以忽略。「磁盘是唯一事实来源」这条原则更值钱

### 94.8 写盘 + 回填：一个函数干两件事

```cpp
void AMyGameModeBase::SaveInGameProgressData(UMy_LoadScreenSaveGame* SaveObject)
{
	if (!IsValid(SaveObject)) return;
	UMy_AuraGameInstance* MyGameInstance = Cast<UMy_AuraGameInstance>(GetGameInstance());
	if (!MyGameInstance || MyGameInstance->LoadSlotName.IsEmpty()) return;

	MyGameInstance->PlayerStartTag = SaveObject->PlayerStartTag;   // ← 回填
	UGameplayStatics::SaveGameToSlot(SaveObject, MyGameInstance->LoadSlotName, MyGameInstance->LoadSlotIndex);
}
```

顺序上先回填再写盘，但两件事互不依赖，谁先谁后都对。真正要记的是它们的**分工**：

> **写盘管「跨进程」，回填管「跨关卡」。**

退出游戏是进程结束，GI 全丢，只能靠磁盘；死亡重生是关卡重建，进程还在、GI 还活着，但它里面得是最新值。

### 94.9 蓝图侧配置清单

| 要配的 | 说明 |
|---|---|
| `Sphere` 的 `Sphere Radius` | 组件默认半径是 0，**不调大永远触发不了** |
| `PlayerStartTag` | 填唯一名字，如 `Checkpoint_01`。留空写进存档的是 `None`，重生退回 `DefaultPlayerStartTag` |
| `CheckpointReached` | 接材质发光 / 音效 / 粒子 |
| `CheckpointMesh` 的 StaticMesh | 雕像、篝火都行，碰撞已经全 Block |

### 94.10 三个还没补的缺口

| 缺口 | 后果 | 补法 |
|---|---|---|
| `SaveProgress` 只存 `PlayerStartTag` | 等级 / XP / 属性点 / 四维属性 / 已学技能都没进档 | 加字段 + `PossessedBy` 里 `LoadProgress` |
| `PlayerDied()` 没写 | 死亡后不会重开关卡，重生流程不完整 | `OpenLevel` 重开当前地图 |
| `bReached` 不持久化 | 读档后存档点变回未点亮 | 走 `ISaveInterface` + `SaveWorldState`/`LoadWorldState` |

第二条特别注意：**存了不读等于空壳。** 只写字段不进 `LoadProgress`，存档里躺着一堆没人用的数据。



## 九十五、接口调用：Execute_SaveProgress 到底做了什么（★）

### 95.1 直接 Cast 也能跑

```cpp
if (AAura_Character* Player = Cast<AAura_Character>(OtherActor))
{
	Player->SaveProgress(PlayerStartTag);
}
```

能编译、能跑。但有三笔账。

### 95.2 三个代价

**① 编译依赖。** 存档点只需要「调一个函数」，却得把 `Aura_Character.h` 整个 include 进来。那个头文件又 include 了 `MyCharacter_Base.h`、Niagara、Camera、SpringArm、`My_PlayerInterface.h`……以后改角色的任何一行，存档点跟着重编。两个本来互不认识的类，被编译依赖绑在一起。

**② 多态断了。** 现在只有一个玩家类没问题，但项目里已经有 `Enemy_Characte` 了。以后出现换职业、召唤物、多人模式下别人的角色，每个都得在 Checkpoint 里加一个 `Cast` 分支。接口只要求「你能存档」，加多少实现类都不用改 Checkpoint。

**③ 蓝图覆盖失效（最关键）。** `SaveProgress` 是 `BlueprintNativeEvent`，在 `BP_AuraCharacter` 里重写它（加音效、弹提示）之后：

| 调用方式 | 实际执行 |
|---|---|
| `Player->SaveProgress(Tag)` | `SaveProgress()` → `_Implementation()`，**蓝图被跳过** |
| `Execute_SaveProgress(O, Tag)` | `FindFunction` → 找到蓝图版本 → **C++ 被跳过** |

用 Cast 你会悄悄丢掉蓝图扩展能力，而且不报错、不崩溃，只是「我明明在蓝图里写了怎么没生效」。这种 bug 最难查。

### 95.3 Execute_ 不是「跳转」，是「在谁身上执行」

C++ 的多态要求「基类指针指向派生对象」，但 UE 的接口**不是真正的基类**，不跟对象共享内存布局，所以写不出 `OtherActor->SaveProgress(Tag)`。

UHT 的解法是给每个接口函数生成一个静态分发函数，把「在谁身上执行」当第一个参数：

```cpp
static void Execute_SaveProgress(UObject* O, const FName& CheckpointTag);
```

这行代码读作：**「在 `OtherActor` 这个对象上，执行它的 `SaveProgress`。」**

`Implements<>` 是在问「你有没有这个能力」，`Execute_` 是在用这个能力。**「跳到具体实现类」本来就是接口的应有之义**——接口只声明能力，实现永远在具体类里。

顺带一句：`Implements<>` 比 `Cast` 快不了多少，别当性能优化手段。它换来的是解耦 + 蓝图可覆盖，就这两点。

### 95.4 覆盖是「替换」，不是「叠加」

UHT 给 C++ 类生成的转发函数长这样（在 `.gen.cpp` 里，你看不到）：

```cpp
void AAura_Character::SaveProgress(const FName& CheckpointTag)
{
	SaveProgress_Implementation(CheckpointTag);   // 直接转发，中间没有「查蓝图」这一步
}
```

`Execute_` 内部走 `ProcessEvent`，而 `ProcessEvent` 是**按对象实际类型**查函数表。`BP_AuraCharacter` 重写之后，它 UClass 里那个叫 `SaveProgress` 的 UFunction 指向的就是蓝图字节码，`FindFunction` 自然找到这个。

**最容易翻车的写法：**

```text
Event SaveProgress (蓝图重写)
  ├─ PlaySound2D("已保存")     ← 表现
  └─ (没有 Parent: SaveProgress 节点)   ← C++ 存档逻辑整个没了
```

结果是音效响了、提示弹了，`PlayerStartTag` 根本没写进存档，玩家死了还从老地方复活，而且不报错不崩溃。

**更稳的模式：逻辑留 C++，表现拆出去。**

```cpp
void AAura_Character::SaveProgress_Implementation(const FName& CheckpointTag)
{
	// ... 写存档
	OnProgressSaved();     // BlueprintImplementableEvent，蓝图只负责表现
}
```

`BlueprintImplementableEvent` 没有 C++ 实现，蓝图**不可能**把它「覆盖掉」，也就不存在「谁盖谁」的问题。Checkpoint 里的 `CheckpointReached` 用的就是这个模式。

### 95.5 为什么数据由玩家提供，不由 GameMode 代取

假设真在 GameMode 里写：

```cpp
auto* PS  = PlayerActor->GetPlayerState<AMy_AuraPlayerState>();
auto* ASC = PlayerActor->FindComponentByClass<UMy_AuraAbilitySystemComponent>();
auto* AS  = Cast<UMy_AuraAttributeSet>(ASC->GetAttributeSet());

SaveData->PlayerLevel = PS->GetPlayerLevel();
SaveData->Strength    = AS->GetStrengthAttribute().GetNumericValue(AS);
```

三个问题立刻出现：

1. **GameMode 被迫依赖所有玩家相关的类**，改任何一个都要重编它
2. **每加一个存档字段就要改 GameMode**
3. **多人模式下会变成灾难**，N 个玩家的数据全靠 Cast 硬取，逻辑全挤在一个函数里

玩家自己写就是「自己身上的东西伸手就够」。

### 95.6 三层分工

| 角色 | 知道什么 | 负责什么 |
|---|---|---|
| `AMy_CheckPoint` | 谁踩了我、我的 Tag | **触发** |
| `AAura_Character` | 我现在的等级、属性、技能、位置 | **提供数据** |
| `AMyGameModeBase` | 存到哪个文件、怎么序列化 | **落盘** |

一句话：**GameMode 是仓库管理员，不是你的体检医生。** 它知道东西该放进哪个柜子，但不知道你身上有哪些指标。

这也是 `SaveProgress` 放在 `IMy_PlayerInterface` 而不是 GameMode 的原因——它描述的是「**玩家能存档**」这个能力。

### 95.7 判断标准

| 情况 | 用什么 |
|---|---|
| 全局唯一、类型确定、不打算多态 | **Cast 到具体类** |
| 可能有多种实现，我只关心「能不能做这件事」 | **接口** |

```cpp
// GameMode 全局就一个，Cast 完全合理
AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this));

// 玩家角色可能多种、要支持蓝图扩展，走接口
IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);
```



## 九十六、FObjectInitializer 与组件替换（★）

### 96.1 根本原因：UObject 不能用普通 new

如果 UE 对象就是普通 C++ 对象，构造函数爱怎么定义就怎么定义。但 UObject 还得维护：它属于谁（`Outer`）、是哪个 CDO 的副本、有哪些默认子对象、这次要不要建、GC 和反射里怎么登记。

这些信息**在构造函数体开始执行之前就必须确定**。而父类构造先于子类构造体执行，所以只能靠参数传进去，没法用成员变量。

### 96.2 三个用途

| 用途 | 说明 |
|---|---|
| 上下文 | 正在构造谁、`Outer` 是谁、是不是 CDO |
| **子对象替换** | `SetDefaultSubobjectClass` 改哪几个默认子对象要换成子类 |
| 跳过 | `DoNotCreateDefaultSubobject` 让某些子对象这次不建 |

`CreateDefaultSubobject` 内部就是从线程局部的构造栈顶取当前 initializer：

```cpp
FObjectInitializer* CurrentInitializer = FUObjectThreadContext::Get().TopInitializer();
// 查替换表：这个名字有没有被 SetDefaultSubobjectClass 改过
// 有 → 用替换后的类；没有 → 用 ReturnType
```

引擎每创建一个对象就压栈，构造结束弹出。所以 `AAura_Character()` 那种无参构造也能正常工作——默认参数取到的就是栈顶这份。

### 96.3 构造顺序：从里往外

```cpp
AMy_CheckPoint::AMy_CheckPoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)     // ② 触发「下潜」
{
	CheckpointMesh = CreateDefaultSubobject<...>("CheckpointMesh");   // ⑤ 最后才跑
}
```

```text
AMy_CheckPoint 构造被调用
 └─ 初始化列表 Super(...)
     └─ APlayerStart 构造被调用
         └─ 初始化列表 Super(...)
             └─ AActor 构造体执行        ← ③ 最先真正干活（建 RootComponent）
         └─ APlayerStart 构造体执行      ← ④
 └─ AMy_CheckPoint 构造体执行            ← ⑤ 最后
```

**父类的构造体先跑完，子类的最后才跑。** 跟很多人的直觉相反。

### 96.4 为什么它必须是参数

这是最能说明它作用的一点。想替换父类建的组件：

```cpp
// 错误做法：写成成员变量
AMyFancyCheckPoint::AMyFancyCheckPoint()
{
	ObjectInitializerRef.SetDefaultSubobjectClass<UMyMesh>("CheckpointMesh");   // 太晚了
}
```

这行在 ⑤ 才执行，可父类早在 ③ 就把组件建完了，改配置表已经没意义。

**唯一的窗口期是 ②，也就是初始化列表：**

```cpp
AMyFancyCheckPoint::AMyFancyCheckPoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UMyMesh>("CheckpointMesh"))
{
}
```

所以它只能是参数，跟着初始化列表一起走。

| 时刻 | 谁在执行 | 还能改父类组件吗 |
|---|---|---|
| ① | 引擎 | 能 |
| ② | 子类初始化列表 | **能，最后一次机会** |
| ③ | `AActor` 构造体 | 不能，已经在建了 |
| ④ | `APlayerStart` 构造体 | 不能 |
| ⑤ | `AMy_CheckPoint` 构造体 | 不能，早建完了 |

### 96.5 各类构造签名差异

| 类 | 签名 | 子类能写无参构造吗 |
|---|---|---|
| `AActor` | 两个版本都有 | 能 |
| `APawn` | `(const FObjectInitializer& = FObjectInitializer::Get())` | 能 |
| `ACharacter` | 同 `APawn` | 能（`AAura_Character()` 没问题） |
| `APlayerStart` | `(const FObjectInitializer&)` | **不能** |
| `AGameModeBase` | 同上 | **不能** |
| `UActorComponent` | 同上 | **不能** |
| `USaveGame` | 不声明 | 纯数据，不需要 |

差异只在「有没有给默认参数」，机制完全一样。老代码（`APlayerStart`、`AGameModeBase`）是 UE4 早期写的，那时还没推广默认参数；新一点的类都带上了。

**结论：一律写全，就不会被这些差异坑到。**

### 96.6 SetDefaultSubobjectClass 的三个场景

**场景一：换移动组件（非它不可）**

想做滑翔、爬墙，必须重写 `PhysCustom` / `CalcVelocity` / `TickComponent`——这些虚函数在 MovementComponent 上，在 Character 里怎么写都够不着。

```cpp
AMyGliderCharacter::AMyGliderCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UMyGlideMovementComponent>(
	      ACharacter::CharacterMovementComponentName))
{
}
```

`ACharacter::CharacterMovementComponentName` 是引擎常量（`"CharMoveComp"`），省得手打字符串。

**场景二：武器组件增强**

```cpp
AMyGreatSwordCharacter::AMyGreatSwordCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UMyWeaponComponent>("Weapon"))
{
}
```

`UMyWeaponComponent : USkeletalMeshComponent` 内部管拖尾材质、收刀时的 Niagara。`MyCharacter_Base` 里所有 `Weapon->...`、`GetWeapon_Implementation()` 一行都不用改，因为返回类型还是 `USkeletalMeshComponent*`。新能力要主动 Cast 才碰得到：

```cpp
if (UMyWeaponComponent* W = Cast<UMyWeaponComponent>(GetWeapon()))
{
	W->StartTrail();
}
```

**`Cast` 成功就代表「这把武器支持拖尾」。** 能力的有无由组件类型决定，不需要 `bIsGreatSword` 这种标记。

**场景三：水晶存档点的呼吸光**

`UMyCrystalMeshComponent : UStaticMeshComponent` 在 `TickComponent` 里用 `Sin` 驱动材质参数，点亮后一直明暗循环。写一次 C++，所有水晶蓝图自动有呼吸光。

但这个场景**蓝图也能做**（每个蓝图连一个 Timeline），组件方案只是更省事、更统一。

### 96.7 两个必须知道的限制

**① 只能换成子类。** 父类那句 `CreateDefaultSubobject<UStaticMeshComponent>` 的返回类型是 `UStaticMeshComponent*`，塞进去的必须是它的派生类，否则类型对不上。所以能换的是「同类但更高级的版本」，不是「完全不同的东西」。

**② 名字必须一字不差。**

```cpp
// 父类
CheckpointMesh = CreateDefaultSubobject<UStaticMeshComponent>("CheckpointMesh");
// 子类
Super(ObjectInitializer.SetDefaultSubobjectClass<UMyMesh>("CheckPointMesh"));  // 大小写错了
```

名字对不上时**不报错、不崩溃、不警告**，就是静默地什么都没替换。复制粘贴名字，别手打。

### 96.8 判断标准

| 你要的 | 用什么 |
|---|---|
| 换个模型 / 材质 | 换资产（`EditDefaultsOnly` 的 `UStaticMesh*`） |
| 一次性表现（闪光、音效、弹字） | 蓝图重写 `BlueprintImplementableEvent` |
| 持续行为，且每个实例都一样 | **换组件类型** |
| 要重写组件的虚函数 | **只能**换组件类型 |

**别为了「以后可能要用」提前替换组件。** 提前抽象是最常见的过度设计，而且换回去很麻烦——蓝图子类会残留旧的组件引用。



## 九十七、二段跳：CMC 的边界与 GA 设计（★）

### 97.1 先纠正一个常见误解

**标准二段跳不需要自定义 CMC。** 很多人（包括我一开始）把「二段跳」和「爬墙」混在一起说，但两者差得很远。

引擎里这套机制是完整的：

```cpp
int32 JumpMaxCount;        // 落地前能跳几次，默认 1
int32 JumpCurrentCount;    // 已经跳了几次

// DoJump 成功后：JumpCurrentCount++;
// CanJump 里检查：return JumpCurrentCount < JumpMaxCount;
// 落地时 ProcessLanded → ResetJumpState → JumpCurrentCount = 0
```

设成 2，第一次跳 `0→1`，空中第二次 `1→2`，落地清零。**整条链引擎都写好了。**

### 97.2 什么时候才真的要写 CMC 子类

| 需求 | 要自定义 CMC 吗 | 原因 |
|---|---|---|
| 二段跳 / 三段跳 | **不需要** | `JumpMaxCount = 2/3` |
| 每段跳高度不一样 | **需要** | `JumpZVelocity` 是固定值，`DoJump` 分不出第几段 |
| 二段跳带方向（空中冲刺） | **需要** | 要改水平速度，得进 `PhysFalling` |
| 二段跳后缓降 / 浮空 | **需要** | 改重力缩放，也在 `PhysFalling` 里 |
| 蹬墙跳 / 爬墙 | **需要** | 要新移动模式 + `PhysCustom` |
| 二段跳消耗耐力 | **不需要** | GA 里判断就行 |
| 二段跳有独立动画音效 | **不需要** | GA 里播蒙太奇 |

最后两行是关键：**表现归 GA，物理归 CMC。** 很多人以为「要加表现」就得改 CMC，其实不用。

### 97.3 为什么跳跃不能全靠 Character

`ACharacter::Jump()` 自己什么都不做：

```cpp
void ACharacter::Jump()
{
	if (CharacterMovement) CharacterMovement->DoJump(false);   // 直接转手
}
```

而 `DoJump` 第一件事是问 Character：

```cpp
if (CharacterOwner && CharacterOwner->CanJump())   // ← 这里挡住你
{
	Velocity.Z = JumpZVelocity;
	SetMovementMode(MOVE_Falling);
	CharacterOwner->JumpCurrentCount++;
	return true;
}
return false;      // 静默失败，不报错
```

所以「在 Character 里写 `if (JumpCount < 2) Jump();`」这种绕法，第二段跳**完全没反应**，代码不报错，跳就是不起来。

硬绕成 `LaunchCharacter` 也能跳，但立刻欠三笔债：`JumpCount` 谁重置、`JumpMaxHoldTime` 的按住加力失效、网络预测重放失效。

爬墙更彻底——它需要新的移动状态，而移动状态的分发在：

```cpp
switch (MovementMode)
{
case MOVE_Walking:  PhysWalking(...);  break;
case MOVE_Falling:  PhysFalling(...);  break;
case MOVE_Custom:   PhysCustom(...);   break;    // ← 默认空函数，留给继承
}
```

这段代码必须在 `TickComponent → PerformMovement → ControlledCharacterMove` 这条链里执行，Character 的 Tick 插不进去，而且两者先后顺序默认不保证——你在 Character 里改 `Velocity`，很可能被组件同一帧覆盖掉。

**Character 是驾驶员，MovementComponent 是发动机。** 驾驶员可以按按钮，但不能用手推车轮。

### 97.4 跳跃能不能做成 GA

能。Lyra 官方就是 `GA_Jump`。但注意 GA 内部还是得转手给 Character：

```cpp
void UGA_Jump::ActivateAbility(...)
{
	if (ALyraCharacter* Char = Cast<ALyraCharacter>(GetAvatarActorFromActorInfo()))
	{
		Char->Jump();          // 转手还是给 Character
	}
	EndAbility(...);
}
```

所以 GA 和 CMC 不是二选一，是**分层**：

| 层 | 决定什么 |
|---|---|
| GA / Controller | **准不准跳**：耐力、冷却、眩晕、技能栏 |
| Character / CMC | **跳起来怎么算**：初速度、重力、落地判定 |

项目里已经有 `bIsStunned`，迟早会遇到「眩晕时不能跳」。**用 GA 加一个 `BlockAbilitiesWithTag` 就完事**；直连 Character 就得在 `Jump()` 前面手写判断。所以这个项目做成 GA 更合适。

### 97.5 被动版 vs 主动版

| | 被动版 | 主动版 |
|---|---|---|
| 基类 | `UMy_AuraPassiveAbility` | `UMy_AuraGameplayAbilityBase` |
| 触发 | 获得即生效 | 每次按键 |
| 授予 | `GiveAbilityAndActivateOnce` | `GiveAbility` |
| 消耗冷却 | 没有 | `CommitAbility` |
| 特效音效 | 没有 | `ExecuteGameplayCue` |
| 按住控制 | 没有 | `WaitInputRelease` + `JumpMaxHoldTime` |
| 生命周期 | 一直 active，直到 `OnRemoveAbility` | 激活 → 结束 |
| 存档 | **必须存**，否则重进就没了 | 不用存（开局就有） |

被动版核心就两行：

```cpp
// ActivateAbility 里
Char->JumpMaxCount = 2;
// OnRemoveAbility 里
Char->JumpMaxCount = 1;      // 失去能力时还原
```

注意被动能力必须 `GiveAbilityAndActivateOnce`，`GiveAbility` 只授予不激活，`ActivateAbility` 根本不会跑。而且蓝图里 `AbilityTags` 必须有 `My.Abilities.Type.Passive`，ASC 的 `IsPassiveAbility()` 就靠它判断。

### 97.6 带冷却消耗的完整步骤

前提三个决策必须先定：**扣什么资源**（项目里只有 Health / Mana，扣蓝跳很怪，加耐力属性是另一套活）、**冷却多长**（超过 0.3 秒会挡住二段跳）、**二段跳是否也支持按住**（常见做法是第一段可按住、第二段固定高度）。

**① 加 Tag**

```text
My.Abilities.Jump            能力标识
My.Abilities.Type.Active     必须是 Active，标错会被当成被动
My.InputTag.Jump             输入绑定
My.GameplayCue.Jump          特效音效
```

**② 写 GA 类**

```cpp
void UMy_Ability_Jump::ActivateAbility(...)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))     // 扣消耗 + 进冷却
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ACharacter* Char = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (!Char) { EndAbility(...); return; }

	Char->Jump();                                              // 按住加力交给 JumpMaxHoldTime
	if (JumpCueTag.IsValid()) ExecuteGameplayCue(JumpCueTag);

	UAbilityTask_WaitInputRelease* Task =
		UAbilityTask_WaitInputRelease::WaitInputRelease(this, true);
	Task->OnRelease.AddDynamic(this, &UMy_Ability_Jump::OnInputReleased);
	Task->ReadyForActivation();
}

void UMy_Ability_Jump::OnInputReleased(float TimeHeld)
{
	if (ACharacter* Char = Cast<ACharacter>(GetAvatarActorFromActorInfo()))
	{
		Char->StopJumping();       // 高度在这一刻定死
	}
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}
```

**③ Character 侧两个参数**

```cpp
JumpMaxHoldTime = 0.25f;    // 按住最多再加力 0.25 秒
JumpMaxCount    = 2;
```

`JumpMaxHoldTime` 就是「高度取决于按住时间」的全部实现：`Jump()` 时把 `JumpForceTimeRemaining` 设成它，之后每帧在 `PhysFalling` 里按剩余时间加力，`StopJumping()` 清零。**不需要写任何逐帧代码。**

**④ 两个 GE**：`GE_Jump_Cost`（Instant，`Mana -= 10`）、`GE_Jump_Cooldown`（Has Duration，0.2 秒）。

**⑤ 蓝图配置四项，错一个就跑不起来**

```text
AbilityTags                 = My.Abilities.Jump + My.Abilities.Type.Active
CostGameplayEffectClass     = GE_Jump_Cost
CooldownGameplayEffectClass = GE_Jump_Cooldown
InstancingPolicy            = InstancedPerActor      ← 关键
```

`InstancedPerActor` 是硬要求：`WaitInputRelease` 需要能力实例在等待期间一直活着，`NonInstanced` 会崩或者 Task 立刻失效。

**⑥ 输入绑两个事件**

```cpp
AuraInputComponent->BindAction(JumpAction, ETriggerEvent::Started,   this, &AMy_Aura_Controller::JumpPressed);
AuraInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMy_Aura_Controller::JumpReleased);
```

只绑 `Started` 的话，`WaitInputRelease` 永远等不到松手，GA 一直挂着不结束，冷却也永远不开始转。

**⑦ 授予**：开局给就加进 `StartupAbility`；Boss 掉落用 `ASC->GiveAbility(FGameplayAbilitySpec(...))`。

### 97.7 WaitInputRelease 为什么不需要按键参数

它监听的是**「这个能力」的输入释放**，不是「某个按键」。

按键和能力的对应关系在**激活那一刻**就确定了。看 ASC 的 `AbilityInputTagReleased`：

```cpp
for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
{
	if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag) && AbilitySpec.IsActive())
	{
		AbilitySpecInputReleased(AbilitySpec);          // ① 标记 InputPressed = false
		InvokeReplicatedEvent(                          // ② 广播，带 Handle
			EAbilityGenericReplicatedEvent::InputReleased,
			AbilitySpec.Handle,
			AbilitySpec.ActivationInfo.GetActivationPredictionKey());
	}
}
```

注意第二个参数是 **`AbilitySpec.Handle`**。而 `WaitInputRelease` 在 `Activate()` 里注册时用的是 `GetAbilitySpecHandle()`。两边 Handle 一致才触发。**Task 只认「我所属的那个能力收到了释放信号」，不需要知道是哪个键。**

整条链：

```text
按下 Jump → 找绑了 InputTag.Jump 的能力 → 激活它
松开 Jump → 找绑了 InputTag.Jump 的能力 → 广播 InputReleased(Handle)
                                       → WaitInputRelease 按 Handle 认领
```

好处：Jump 同时绑空格和手柄 A，任何一个松开都触发，不用写两套。

**第二个参数 `true` 是 `bTestAlreadyReleased`**，解决这个时序：

```text
t=0ms    按下 Jump
t=1ms    GA 还没激活（网络延迟 / 预测重放）
t=30ms   玩家松手了
t=35ms   GA 终于激活，创建 WaitInputRelease
```

不检测的话 Task 会傻等下一次松手，这个能力就卡住了：`EndAbility` 不执行、冷却不转、下次按 Jump 也没反应。

所以 ASC 里那两条路分工是：

| 机制 | 解决什么 |
|---|---|
| ① `Spec.InputPressed` 标记 | Task 创建**之前**就松手了 |
| ② `InvokeReplicatedEvent` 广播 | Task 创建**之后**才松手 |

**什么情况下永远等不到**：能力不是通过 InputTag 激活的——`GiveAbilityAndActivateOnce`、`SendGameplayEventToActor`、手动 `TryActivateAbility(Handle)`。这些路径下 `HasTagExact(InputTag)` 匹配不到任何东西，广播永远不发。

所以这条链只对「**玩家按键激活的能力**」成立。

### 97.8 四个容易翻车的点

| 现象 | 原因 | 处理 |
|---|---|---|
| `JumpMaxCount = 2` 还是不生效 | 部分版本有 `bCanJumpWhenFalling` 拦着 | 先试一行再加第二行，别一上来两行都写 |
| 二段跳「按了没反应」 | 冷却 0.5 秒，跳起 0.3 秒就想再跳 | 冷却压到 0.2 秒 |
| 资源不够时静默失败 | `CommitAbility` 返回 false 后 GA 直接结束 | HUD 做提示，或开头先 `CheckCost` |
| 第二段跳太高 | `JumpMaxHoldTime` 对第二段也生效 | 跳前临时置 0，`OnInputReleased` 里恢复 |

最后一条的写法：

```cpp
if (Char->JumpCurrentCount >= 1)     // 已经在空中，这是第二段
{
	Char->JumpMaxHoldTime = 0.f;
}
Char->Jump();
```

改完**记得恢复原值**，否则下一次第一段跳就没有按住加力了。

## 九十八、多人存档的三种方案（★）

### 98.1 问题的起点

单机时「存档 = 我的进度」这个等式成立，因为只有一个玩家。多人之后它就不成立了：

```
主机玩家 Lv4 ──┐
               ├── 都往同一个文件里写 → 互相覆盖
客户端玩家 Lv3 ─┘
```

我一开始的代码就是这样：`SaveProgress` 只判断 `HasAuthority()`，谁碰存档点就用谁的数据覆盖。结果客户端升到 3 级碰一下存档点，主机的档就变成 3 级了。

业内有三种处理方式。

### 98.2 三种方案的文件布局

| 方案 | 磁盘上长什么样 | 特点 |
|---|---|---|
| **A. 单套存档** | `Slot01.sav` 一个文件装所有 | 最简单，多人时只能存一个人 |
| **B. 每人一个文件** | `World.sav` + `P_host.sav` + `P_guest.sav` | 世界共享、玩家独立 |
| **C. 单文件数组** | `Slot01.sav` 里装 `TArray<FPlayerRecord>` | 原子性好，但文件会变大 |

方案 B 的关键不是「给每个玩家存一份完整存档」，而是**先把数据分成两类**：

| 类型 | 例子 | 归谁 | 文件 |
|---|---|---|---|
| 世界状态 | 宝箱开了没、怪物死没死、游戏内时间 | 主机（只有一份） | `World.sav` |
| 玩家状态 | 等级、四维、背包、位置 | 每个玩家各自 | `P_<Key>.sav` |

### 98.3 方案 B 在 UE 里怎么实现

UE 天然支持，因为 `SaveGameToSlot` 的槽位名就是个字符串：

```cpp
// 世界：一份
UGameplayStatics::SaveGameToSlot(WorldData, TEXT("Slot01_World"), 0);

// 玩家：一人一份，槽位名带上唯一标识
const FString PlayerSlot = FString::Printf(TEXT("Slot01_P_%s"), *Key);
UGameplayStatics::SaveGameToSlot(PlayerData, PlayerSlot, 0);
```

数据结构要拆成两个类：

```cpp
UCLASS()
class UMy_WorldSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	FString MapName;
	FName LastCheckpointTag;
	TArray<FString> PlayerKeys;   // 这个档里来过谁（删档要用）
};

UCLASS()
class UMy_PlayerSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	FString PlayerKey;
	int32 PlayerLevel = 1;
	int32 XP = 0;
	int32 AttributePoint = 0;
	int32 SpellPoint = 0;
	float Strength = 0.f;
	float Intelligence = 0.f;
	float Resilience = 0.f;
	float Vigor = 0.f;
	bool bFirstTimeLoadIn = true;
};
```

注意：原来的 `UMy_LoadScreenSaveGame` 其实承担了**两个职责**——主菜单的槽位元数据 + 游戏内的进度数据。拆分时**只拆第二个**，第一个还要留给主菜单用。

### 98.4 读写归属：两个 Pawn 各写各的

服务器上每个玩家的 Pawn 都会被 `Possess`，也都会触发 `SaveProgress`。区别只在写哪个文件：

| Pawn | `HasAuthority()` | 写哪个文件 |
|---|---|---|
| 主机玩家 Pawn | true | `P_host.sav` |
| 客户端玩家 Pawn | **true**（它也在服务器上） | `P_guest.sav` |

```cpp
void AAura_Character::SaveProgress_Implementation(const FName& CheckpointTag)
{
	if (!HasAuthority()) return;                    // 挡客户端机器

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	AMyGameModeBase* GM = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (!GM) return;

	GM->SavePlayerProgress(PC->PlayerState, CheckpointTag);   // 自己那份
	GM->SaveWorldProgress(CheckpointTag);                      // 世界状态
}
```

**「存客户端玩家的数据」不等于「在客户端上存」。** 全程都在服务器执行，写的是主机硬盘上的文件。客户端机器上一个字节都不写。

### 98.5 方案 B 让 IsLocallyControlled 判断消失

改造前必须写：

```cpp
if (!IsLocallyControlled())
{
	Super::InitializeDefaultAttribute();
	return;   // 客户端玩家不读主机的档
}
```

改造后不需要了：

```cpp
const FString Key = GM->GetPlayerKey(PC->PlayerState);
UMy_PlayerSaveGame* Save = GM->RetrieveOrCreatePlayerSave(Key);
```

因为「读哪份文件」已经由 Key 决定了，不存在「选谁」的问题。

**用数据隔离代替条件判断**——条件判断会漏（我已经漏过一次），数据隔离不会。

### 98.6 为什么 B 是工业主流

| 游戏 | 方案 | 具体形态 |
|---|---|---|
| Minecraft | **B** | `level.dat` + `playerdata/<UUID>.dat` |
| Terraria | **B** | `.wld` + `Players/*.plr`（存在玩家自己电脑） |
| Valheim | **B** | 世界在服务器，玩家数据在玩家本机 |
| Don't Starve Together | **B** | `session/<klei_id>` 每玩家一个 |
| ARK | **B** | `.ark` + `.arkprofile` |
| Palworld | **B + C** | `Level.sav`（世界+帕鲁）+ `Players/<steamid>.sav` |
| MMO / 手游 | 都不用文件 | 数据库按账号 ID 查表 |

原因很直接：**世界文件必须共享，玩家文件必须独立。** 混在一个文件里，一个玩家存档失败可能损坏整个世界，而且玩家进出会频繁重写大文件。

方案 C 主要出现在 UE 小项目里，因为 `USaveGame` 天然是单文件，图省事全塞进去。帕鲁那种混合方案是折中：频繁变动的玩家数据拆出去，减少主文件写入。

### 98.7 改造清单（六步，有依赖顺序）

| 步 | 改哪里 | 干什么 |
|---|---|---|
| 0 | `MyGameModeBase` | 拿到玩家的唯一标识（Key） |
| 1 | 存档类 | 拆成 World + Player |
| 2 | `MyGameModeBase` | 加文件读写函数（拼槽位名） |
| 3 | `Aura_Character` | `LoadProgress` / `SaveProgress` 改成读写自己那份 |
| 4 | `MyGameModeBase` | 加 `PostLogin` / `Logout` |
| 5 | `MyGameModeBase` | 删档要删多个文件 |
| 6 | `Aura_Character` | 删掉 `IsLocallyControlled()` |

第 0 步不做完，后面全白做——Key 不稳定，重连就找不到自己的存档。

---

## 九十九、玩家身份：Key 从哪来（★）

### 99.1 为什么必须有 Key

方案 B 的所有流程都依赖一件事：**认出「这是上次那个玩家」。**

```
Slot01_P_<Key>.sav
         ↑
    这个 Key 必须每次都一样
```

Key 变了 = 文件名变了 = 读不到旧档。

### 99.2 五种来源的稳定性对比

| 来源 | 稳定吗 | 成本 | 适用 |
|---|---|---|---|
| Steam ID | ✅ 永久 | 开发者账号（约 700 元） | 上架 Steam |
| **EOS ID** | ✅ 永久 | **免费**，UE 官方插件 | **推荐** |
| 主机平台 ID | ✅ 永久 | 上主机才需要 | PS / Xbox |
| **玩家名（手动输入）** | 中（重名会撞） | 零 | **个人 Demo** |
| 本地 GUID | 中（PIE 下会撞） | 小 | 只适合单机 |
| `GetPlayerId()` | ❌ 重连就变 | 零 | 不推荐 |
| 存档槽位（选 1/2/3） | ✅ 稳定 | 零 | 单人游戏 |

**关键认知**：不是「必须 Steam」，是「必须一个稳定的唯一标识」。很多单机游戏根本不认人，只认槽位。

但**多人存档必须按身份存**，因为主机没法用「第几个连进来的人」定位——今天你先连、明天他先连，顺序就乱了。

### 99.3 `GetPlayerId()` 为什么不能当持久身份

```cpp
PS->GetPlayerId();   // 256、257、258...
```

引擎自增分配。看起来方便，但：

- 玩家断开重连 → 服务器给新 ID → 找不到原来的存档
- 连接顺序变了 → ID 也变

只能当「这一局内的临时编号」，不能当持久身份。

### 99.4 玩家名方案：名字要跨过两道坎

Minecraft 离线服务器就是这么干的——玩家名就是身份。但名字会经历两次丢失：

| 关卡 | 会丢什么 | 解决办法 |
|---|---|---|
| 主菜单 → 游戏关卡（`ClientTravel`） | Widget 被销毁 | 存到 **GameInstance**（跨关卡存活） |
| 客户端 → 服务器（网络） | 本地数据传不过去 | 通过 **URL 参数** 带过去 |

**① GameInstance 存名字**

```cpp
// My_GameInstance.h
UPROPERTY()
FString LocalPlayerName;
```

**② 加入游戏时塞进 URL**

```cpp
void UMy_MainMenu::JoinGame(const FString& Address)
{
	UMy_GameInstance* GI = GetGameInstance<UMy_GameInstance>();
	APlayerController* PC = GetOwningPlayer();
	if (!GI || !PC || GI->LocalPlayerName.IsEmpty()) return;

	const FString URL = FString::Printf(TEXT("%s?Name=%s"),
		*Address, *GI->LocalPlayerName);

	PC->ClientTravel(URL, TRAVEL_Absolute);
}
```

实际发出去的是 `192.168.1.100:17777?Name=Guest`。

**为什么用 URL 参数而不是 RPC**：URL 参数在**连接建立的最早期**就到服务器了，比任何 RPC 都早。而 `LoadProgress` 在 `Possess` 时就要用 Key，时序上必须赶在它前面。

**③ 服务器在 `InitNewPlayer` 接住**

```cpp
FString AMyGameModeBase::InitNewPlayer(APlayerController* NewPlayerController,
	const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal)
{
	const FString Name = UGameplayStatics::ParseOption(Options, TEXT("Name"));
	if (!Name.IsEmpty())
	{
		NewPlayerController->SetPlayerName(Name);
	}

	return Super::InitNewPlayer(NewPlayerController, UniqueId, Options, Portal);
}
```

`InitNewPlayer` 在 `PostLogin` **之前**调用，所以名字在准备档案时就已就绪。

### 99.5 名字必须清洗（不能省）

名字会变成**文件名**，必须去掉非法字符：

```cpp
FString SanitizeKey(const FString& In)
{
	FString Out = In;
	const FString Invalid = TEXT("/\\:*?\"<>| ");
	for (const TCHAR C : Invalid)
	{
		Out.ReplaceCharInline(C, TEXT('_'));
	}
	return Out.IsEmpty() ? TEXT("Player") : Out;
}
```

不做这一步的后果：玩家输入 `A/B`，`SaveGameToSlot` 会因为路径非法失败，而且**不报错**，存档静默丢失。

### 99.6 `GetPlayerKey` 的分层设计

```cpp
FString AMyGameModeBase::GetPlayerKey(APlayerState* PS) const
{
	if (!PS) return TEXT("Unknown");

	// ① 有平台 ID 就用平台的（以后接 EOS 走这里）
	const FUniqueNetIdRepl& Id = PS->GetUniqueId();
	if (Id.IsValid()) return SanitizeKey(Id->ToString());

	// ② 主机：切图后 PlayerState 会重建，名字从 GI 读更可靠
	if (APlayerController* PC = Cast<APlayerController>(PS->GetOwner()))
	{
		if (PC->IsLocalController())
		{
			if (const UMy_GameInstance* GI = GetGameInstance<UMy_GameInstance>())
			{
				if (!GI->LocalPlayerName.IsEmpty())
					return SanitizeKey(GI->LocalPlayerName);
			}
		}
	}

	// ③ 客户端：用 URL 传过来的名字
	return SanitizeKey(PS->GetPlayerName());
}
```

**分层的好处**：以后接 EOS，只改这一个函数，方案 B 的其他代码一行都不用动。

**注意第 ② 步**：`ServerTravel` 是非无缝的，`PlayerState` 会被销毁重建，名字回到默认值。所以主机走 GI 分支，不走 `PlayerState` 分支。

---

## 一百、连接：PIE 自动 vs 打包后手动（★）

### 100.1 PIE 替你做了什么

在 PIE 里设 `Play As Listen Server` + `Number of Players = 2`，点 Play 之后引擎做了这些：

| 步 | 谁做的 | 内容 |
|---|---|---|
| 1 | 你 | 点 Play |
| 2 | 引擎 | 起服务器世界，监听 17777 |
| 3 | **PIE 特有** | 自动起第二个客户端进程 |
| 4 | **PIE 特有** | 客户端自动连 `127.0.0.1:17777` |
| 5 | 引擎 | `PreLogin → Login → PostLogin → Possess` |

第 3、4 步只有 PIE 会做，打包后必须自己写。

### 100.2 为什么「感觉不到客户端加入」

`AGameModeBase::PostLogin` 是虚函数，**有默认实现**。不重写它，它照样执行——而且必须执行，否则客户端连角色都不会有。

所以「感觉不到」是因为没在旁边看，不是因为没发生。想看的话加一行：

```cpp
void AMyGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	const FString Msg = FString::Printf(TEXT("[PostLogin] %s 加入，当前 %d 人"),
		*GetNameSafe(NewPlayer), GetNumPlayers());

	UE_LOG(LogTemp, Warning, TEXT("%s"), *Msg);
	GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green, Msg);
}
```

### 100.3 端口监听的时机

这个必须搞清楚，否则会一直连不上：

| 阶段 | 端口状态 | 客户端能连吗 |
|---|---|---|
| 主菜单（LoadMenu 关卡） | **未监听** | ❌ |
| 主机点 Play → `ServerTravel("Dungeon?listen")` | 开始监听 17777 | ✅ |
| 客户端 `open IP:17777` | 正常 | ✅ |

**原因**：`?listen` 参数只在 `ServerTravel` 的 URL 里带。主菜单阶段服务器没在监听任何端口。

所以**客户端必须等主机进到游戏关卡之后才能连**——跟饥荒「主机先开档、世界加载完、别人才能加入」完全一样。

### 100.4 三种连接实现，按成本排序

**① 控制台命令（零代码）**

打包 Development 版，客户端按 `~`：

```
open 192.168.1.100:17777
```

`open` 内部就是 `ClientTravel`。Shipping 版没有控制台。

**② 主菜单加输入框（Demo 用这个）**

```cpp
void UMy_MainMenu::JoinGame(const FString& Address)
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->ClientTravel(Address, TRAVEL_Absolute);
	}
}
```

两行。连上之后的流程全走已有的 `PossessedBy` / `OnRep_PlayerState`，不用改任何逻辑。

**③ Session 系统（Steam / EOS，真正上线用）**

```cpp
// 主机
Session->CreateSession(0, TEXT("AuraSession"), Settings);

// 客户端
Session->FindSessions(0, SearchSettings);   // 异步
Session->JoinSession(0, TEXT("AuraSession"), Result);   // 内部自动 ClientTravel
```

配套要改 `DefaultEngine.ini`：

```ini
[OnlineSubsystem]
DefaultPlatformService=EOS

[/Script/Engine.GameEngine]
+NetDriverDefinitions=(DefName="GameNetDriver",DriverClassName="OnlineSubsystemEOS.NetDriverEOS",DriverClassNameFallback="OnlineSubsystemUtils.IpNetDriver")
```

### 100.5 四种「找地址」的方式

| 方式 | 你要做什么 | 例子 |
|---|---|---|
| 手输 IP | 知道对方 IP | 方案 ②、CS 1.6 的 `connect` |
| 局域网广播 | 什么都不做，列表自动出现 | 饥荒局域网、Minecraft 局域网 |
| 中心服务器目录 | 从列表里挑 | 饥荒「浏览世界」、Rust |
| 好友邀请 | 点邀请 | Steam 游戏几乎都有 |

**四种最后都归结为同一行代码**——`ClientTravel("某个地址", TRAVEL_Absolute)`。区别只在「地址是怎么来的」。

饥荒的「加入游戏」按钮长得像方案 ②，但里面装的是 Session（第三层）。它没有输入 IP 的入口，所有入口都是「帮你找到地址」。

### 100.6 你连的是「进程」，不是「文件」

```
主机磁盘上的 Slot01.sav   ← 只是快照，躺着不动
        ↓ 主机点「加载存档」
主机进程里的 World 实例   ← 活的，有内存状态、有网络监听
        ↓ 客户端连接
客户端加入这个世界        ← 连的是进程，不是文件
```

**主机没开游戏，你无法「加入存档」。** 文件在磁盘上，但没有进程提供服务。

准确说法：**你加入的是「一个正在运行的世界」，不是「一个存档文件」。存档只是这个世界的出生点。**

### 100.7 打包后必须检查的三件事

| 项 | 说明 |
|---|---|
| 地图一致性 | 客户端本地必须有目标地图，打包时一起打进去 |
| 防火墙 | Windows 首次监听会弹提示，必须点允许；否则连接超时且**无报错** |
| 版本 | Development 有控制台，Shipping 没有 |

---

## 一百零一、服务器与客户端的对象归属（★）

### 101.1 N 个玩家，N 套对象

以 3 个玩家（主机 + 甲 + 乙）为例。

**服务器进程：**

| 对象 | 数量 | 备注 |
|---|---|---|
| `GameMode` | 1 | 只有服务器有 |
| `GameState` | 1 | 复制给所有人 |
| `PlayerController` | 3 | 每人一个 |
| `PlayerState` | 3 | 每人一个，**权威** |
| `Pawn` | 3 | 每人一个 |
| `HUD` | **1** | 只有主机的 |
| `WidgetController` | **1** | 只有主机的 |

**客户端甲进程：**

| 对象 | 数量 | 备注 |
|---|---|---|
| `GameMode` | **0** | `GetGameMode()` 永远返回 `nullptr` |
| `GameState` | 1 | 复制品 |
| `PlayerController` | **1** | 只有自己的 |
| `PlayerState` | 3 | 全部复制品 |
| `Pawn` | 3 | 全部复制品 |
| `HUD` | 1 | 自己的 |
| `WidgetController` | 1 | 自己的，**只绑自己的 PS** |

### 101.2 最关键的不对称

```
PC：  服务器 3 个 → 客户端 1 个     ← 不复制
PS：  服务器 3 个 → 客户端 3 个     ← 全复制
Pawn：服务器 3 个 → 客户端 3 个     ← 全复制
```

客户端能看见别人的**角色**（Pawn 在动）、别人的**等级**（PS 在变），但**拿不到别人的 PlayerController**。

### 101.3 PC 为什么不复制

`PlayerController` 代表的是「一个网络连接 + 一个输入源」：

| 理由 | 说明 |
|---|---|
| 别人的输入对你没意义 | 你不需要知道他按了什么键 |
| 权限会乱 | 客户端能调别人 PC 上的 RPC 吗？ |
| 纯浪费带宽 | PC 上全是输入状态、摄像机、HUD 引用 |

你需要的两样东西（位置、数据）分别由 Pawn 和 PS 提供，PC 是多余的。

### 101.4 数据在 PlayerState，不在 Pawn

```
PlayerState（权威）
  ├─ Level / XP / 点数
  └─ ASC
       └─ AttributeSet（Health / Strength / ...）

Pawn
  └─ 位置 / 旋转 / 动画 / 移动状态
```

**为什么这个区分重要**：`Pawn` 会死、会重生、会被替换。

```
玩家死亡 → Pawn 被销毁 → 重生一个新 Pawn
```

数据存在 Pawn 上，一死全没了；存在 `PlayerState` 上，重生后还在。

**这就是教程把 ASC 挂在 PlayerState 而不是 Character 上的根本原因。**

复制也是**两条独立通道**，不是「复制 Pawn 顺便带数据」：

| 通道 | 复制什么 | 频率 |
|---|---|---|
| `PlayerState → PlayerState` | 等级、XP、四维 | 值变化时 |
| `Pawn → Pawn` | 位置、旋转、动画 | 每帧（高频） |
| `PlayerController → 别人` | **什么都不复制** | — |

### 101.5 这个不对称解释了两件事

**① 为什么客户端 UI 只显示自己的数据**

客户端甲的 `WidgetController` 是在甲的 HUD 里创建的，它绑的是甲的 PS。乙的 PS 虽然在客户端上（复制品），但**没有任何 Widget 订阅它**。

所以乙升级时，甲屏幕上不弹 UI——不是 bug，是设计。

**② 为什么客户端遍历玩家只能拿到 1 个**

```cpp
// 客户端上只执行 1 次
for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It) { }

// 想遍历所有玩家，必须走 GameState
for (APlayerState* PS : GetWorld()->GetGameState()->PlayerArray) { }
```

**这个坑很常见**：想给「所有玩家」发东西，用 PC 迭代器在客户端会漏人。

### 101.6 记法

> **服务器：N 个玩家，N 套完整对象。**
> **客户端：1 个自己 + N 份「别人的数据副本」，但没有别人的「连接」。**

**服务器管逻辑，客户端管表现。**

---

## 一百零二、升级委托的三层链路（★）

### 102.1 症状

客户端玩家打怪升级，客户端自己的屏幕上不弹升级 UI。服务器玩家升级，服务器正常弹。

### 102.2 根因：广播发到了没人听的那个对象

```cpp
void AMy_AuraPlayerState::AddToLevel(int32 number)
{
	Level += number;
	OnLevelChanged.Broadcast(Level);
	OnLevelUp.Broadcast(Level);   // ← 在服务器上的 PS A 上广播
}
```

| 对象 | 数据 | 订阅者 | 结果 |
|---|---|---|---|
| 服务器上的 PS A | ✅ 权威 | ❌ **空**（服务器上远程 PC 没有 HUD，没创建 WidgetController） | 广播空转 |
| 客户端上的 PS B | ✅ 复制品 | ✅ 有（甲的 WidgetController） | 但没人对它广播 |

**A 有数据没听众，B 有听众没数据源。**

### 102.3 「空转」的准确含义

委托在内存里就是个数组：

```cpp
struct FMy_PlayerStateChangedSignature
{
	TArray<TFunction<void(int32)>> Subscribers;
};
```

`Broadcast` 展开是：

```cpp
for (int32 i = 0; i < Subscribers.Num(); ++i)
{
	Subscribers[i](Value);
}
```

数组长度是 0，循环一次都不进，**函数正常返回，不报错**。

就像站在空房间里喊「我升级了」——嗓子确实动了，但没人听到。

### 102.4 解法：Client RPC 让客户端在自己那边喊

```cpp
void AMy_AuraPlayerState::AddToLevel(int32 number)
{
	Level += number;
	OnLevelChanged.Broadcast(Level);
	OnLevelUp.Broadcast(Level);

	// 委托跨不了机器，远程客户端要靠 RPC 收到通知
	if (const APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (!PC->IsLocalController())
		{
			ClientNotifyLevelUp(Level);
		}
	}
}

void AMy_AuraPlayerState::ClientNotifyLevelUp_Implementation(int32 NewLevel)
{
	OnLevelUp.Broadcast(NewLevel);   // ← 在 B 上广播，B 有订阅者
}
```

**RPC 干的事只有一件：把「广播」这个动作搬到客户端，在 B 身上执行。** 它不碰 UI。

### 102.5 完整链路：两层委托 + 一层 RPC

```
服务器 AddToLevel
  ├─ OnLevelUp.Broadcast()        ← 第 1 层，A 上，空转
  └─ ClientNotifyLevelUp(Level)   [RPC]
        └─ 客户端 ClientNotifyLevelUp_Implementation
              └─ OnLevelUp.Broadcast()   ← 第 1 层，B 上，有人听 ✅
                    └─ WidgetController 的 lambda
                          └─ OnPlayerLevelUp.Broadcast()   ← 第 2 层
                                └─ 蓝图 Event OnPlayerLevelUp
                                      └─ 播动画
```

| 委托 | 属于谁 | 谁订阅 | 谁广播 |
|---|---|---|---|
| `OnLevelUp` | `PlayerState` | WidgetController | 服务器（A）/ RPC（B） |
| `OnPlayerLevelUp` | `WidgetController` | 蓝图 | WidgetController 转发 |

**RPC 只解决第一层。** 第二层本来就在客户端，没跨机器。

### 102.6 为什么「计数器方案」失败了

我先试过另一种思路：加一个复制的 `LevelUpCounter`，服务器升级时 +1，客户端对比计数器变化来判断「这次是真升级还是读档」。

逻辑上没问题，但**第一次升级被吞了**。

原因：**属性值没变化时，`OnRep` 不会触发。**

```
客户端 PlayerState 创建：Level = 1（默认值）
服务器也是：             Level = 1
值相同 → 不复制 → OnRep_Level 不触发

客户端第一次升级：
服务器 Level 1 → 2       ← 这才是 OnRep_Level 的第一次调用
→ bLevelUpCounterInitialized == false
→ 走初始化分支，return
→ 升级事件被吃掉
```

我假设「首次复制会先来一次」，但实际上初始值相同根本不会复制。**第一次 `OnRep` 恰好就是升级那次，被初始化逻辑吞了。**

**教训**：依赖「属性变化」做间接推断，很脆弱。RPC 直接告诉原因，不依赖值变化、不依赖时序。

### 102.7 委托为什么跨不了机器

`DECLARE_MULTICAST_DELEGATE` 是**纯本地 C++ 事件**，`BlueprintAssignable` 只是暴露给蓝图，**都不参与复制**。

所以「一种委托 + bool 参数」的写法在客户端一样会坏：

| 场景 | 服务器调 | 客户端 `OnRep_Level` 里填什么 |
|---|---|---|
| 真升级 | `Broadcast(5, true)` | `Broadcast(5, ???)` |
| 读档 | `Broadcast(4, false)` | `Broadcast(4, ???)` |

那个 `???` 从哪来？必须从服务器复制过来。**换成一种委托，照样需要额外信号。**

拆成两种委托只是让蓝图连线更顺手：订阅者各取所需，不用写 Branch。

### 102.8 该响没响 vs 不该响所以没响

这是最容易混的地方，两者方向相反：

| 场景 | 该弹吗 | 实际 | 性质 |
|---|---|---|---|
| **甲自己打怪升级** | ✅ 该弹 | 之前不弹 → 现在弹 | **bug，已修** |
| 乙打怪升级 | ❌ 不该弹 | 不弹 | ✅ 正确 |
| 主机打怪升级 | ❌ 不该弹 | 不弹 | ✅ 正确 |
| 读档 | ❌ 不该弹 | 不弹 | ✅ 正确 |

**只有第一行是 bug。** 后三行是「根本没订阅别人」，属于设计。

### 102.9 排查三问

以后再遇到「服务器对、客户端不对」，先问三句：

1. **这段代码在哪个进程跑？**（`HasAuthority()`）
2. **广播的对象，它的订阅者在哪个进程？**（有没有 HUD / WidgetController）
3. **如果跨了进程，有没有 RPC 或复制属性做桥？**

三个问题问完，基本能定位。

### 102.10 一句话总结

> **委托是某个对象身上的订阅者数组。服务器对 A 广播，只有订阅了 A 的人能听到。客户端的 WidgetController 订阅的是 B，所以听不到 A。RPC 的作用是让服务器直接在 B 身上喊一声。**

**委托是本地事件，永远不跨机器。跨机器传「原因」，只有 RPC 一条路；跨机器传「值」，走属性复制。**

---

## 一百零三、技能存档：只存 Tag，不存 Spec（★）

### 103.1 为什么不能把 `FGameplayAbilitySpec` 存下来

`FGameplayAbilitySpec` 长这样（简化）：

```cpp
struct FGameplayAbilitySpec
{
	FGameplayAbilitySpecHandle Handle;          // 运行时分配的整数 ID
	TObjectPtr<UGameplayAbility> Ability;       // 进程内的对象指针
	int32 Level;
	FGameplayTagContainer DynamicAbilityTags;   // 槽位 / 状态
	FGameplayAbilityActivationInfo ActivationInfo;
	uint8 ActiveCount;
	bool RemoveAfterActivation;
	// ...
};
```

里面有两样东西**天生不可能跨进程、跨启动存活**：

| 字段 | 性质 | 存了会怎样 |
|---|---|---|
| `Handle` | ASC 内部数组下标式的自增 ID | 重启后重新从 0 开始分配，旧 Handle 指向别的技能 |
| `Ability` | 内存里的对象指针 | 下次启动地址完全不一样，反序列化出来是野指针 |
| `ActivationInfo` | 当前这一帧的预测窗口信息 | 只在一帧内有意义 |

**Spec 是「运行时对象」，不是「配置数据」。** 存档要存的是配置，不是对象。

### 103.2 存哪 4 个字段，每个从哪来

```cpp
USTRUCT()
struct FMy_SavedAbility
{
	GENERATED_BODY()

	UPROPERTY() FGameplayTag AbilityTag    = FGameplayTag();  // My_Abilities.Fire.FireBolt
	UPROPERTY() FGameplayTag AbilitySlot   = FGameplayTag();  // InputTag.LMB，没装配就是空
	UPROPERTY() FGameplayTag AbilityStatus = FGameplayTag();  // Eligible / Unlocked / Equipped
	UPROPERTY() int32        AbilityLevel  = 1;
};
```

| 字段 | 保存时从哪读 | 读档时塞回哪 |
|---|---|---|
| `AbilityTag` | `GetAbilityTagFromAbilitySpec()`（扫 `Spec.Ability->AbilityTags` 找 `My_Abilities.*`） | 反查 `AbilityInfo` 拿 Class |
| `AbilitySlot` | `GetInputTagFromAbilitySpec()`（扫 `DynamicAbilityTags` 找 `InputTag.*`） | `Spec.DynamicAbilityTags.AddTag()` |
| `AbilityStatus` | `GetStatusTagFromAbilitySpec()`（扫 `DynamicAbilityTags` 找 `My_Abilities.Status.*`） | 同上 |
| `AbilityLevel` | `AbilitySpec.Level` | `FGameplayAbilitySpec(Class, Level)` |

四个都是**值**，不是引用。这是能落盘的前提。

### 103.3 `AbilityInfo` 是唯一真相源

```
存档里的 Tag ──反查──> DA_AbilityInfo ──> AbilityClass
```

为什么不在存档里直接存 `TSubclassOf<UGameplayAbility>`？技术上可行（UClass 路径能序列化），但会带来两个问题：

1. **改技能表，旧存档不跟着变。** 你把火球术换成火墙术，旧存档还指着旧类。
2. **存档和 DataAsset 会互相打脸。** 谁说了算？两份数据没有主次。

只存 Tag，读档时现场查表 —— **DataAsset 永远是唯一真相源，存档只是「玩家拥有哪些、什么状态」的清单**。

代价是：AbilityInfo 里删掉的技能，旧存档里那条会被跳过（`TryFindAbilityInfoFromTag` 返回 false），静默丢失。这是可接受的降级。

### 103.4 保存时的两道过滤

```cpp
void UMy_AuraAbilitySystemComponent::SaveAbilitiesTo(TArray<FMy_SavedAbility>& OutSavedAbilities)
{
	OutSavedAbilities.Reset();

	const UMy_AbilityInfo* AbilityInfo = UMy_AuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	if (!AbilityInfo) return;

	FScopedAbilityListLock ActiveScopeLock(*this);          // 遍历期间锁住列表
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		const FGameplayTag AbilityTag = GetAbilityTagFromAbilitySpec(AbilitySpec);
		if (!AbilityTag.IsValid()) continue;                // ← 过滤 ①

		FMy_AuraAbilityInfo Info;
		if (!AbilityInfo->TryFindAbilityInfoFromTag(AbilityTag, Info) || !Info.AbilityClass) continue;  // ← 过滤 ②

		FMy_SavedAbility Saved;
		Saved.AbilityTag    = AbilityTag;
		Saved.AbilitySlot   = GetInputTagFromAbilitySpec(AbilitySpec);
		Saved.AbilityStatus = GetStatusTagFromAbilitySpec(AbilitySpec);
		Saved.AbilityLevel  = AbilitySpec.Level;
		OutSavedAbilities.Add(Saved);
	}
}
```

| 过滤 | 拦掉谁 | 为什么要拦 |
|---|---|---|
| ① 没有 `My_Abilities.*` Tag | `ListenForEvent` 类常驻被动（ManaSiphon 那种 GE 监听） | 它们不是「玩家资产」，每次进关卡由 `StartupPassiveAbility` 重新给，存下来反而会在读档时给两遍 |
| ② AbilityInfo 查不到 | 数据表里已删除的技能 | 读档时换不回 Class，存了也没用 |

注意 `TryFindAbilityInfoFromTag` 是新加的「查不到不报错」版本，原来那个 `FindAbilityInfoFromTag` 会 `UE_LOG(Error)`。存档遍历里出现「查不到」是正常情况（比如没 Tag 的常驻能力），不该刷错误日志。

### 103.5 读档重建的五步

```cpp
void UMy_AuraAbilitySystemComponent::AddCharacterAbilitiesFromSaveData(
	const TArray<FMy_SavedAbility>& SavedAbilities,
	const TArray<TSubclassOf<UGameplayAbility>>& AlwaysGivenPassives)
{
	UMy_AbilityInfo* AbilityInfo = UMy_AuraAbilitySystemLibrary::GetAbilityInfo(GetAvatarActor());
	if (!AbilityInfo) return;

	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
	TSet<UClass*> GivenClasses;                    // ← 第 2 步：去重表

	for (const FMy_SavedAbility& Saved : SavedAbilities)
	{
		// ① Tag → Class
		FMy_AuraAbilityInfo Info;
		if (!AbilityInfo->TryFindAbilityInfoFromTag(Saved.AbilityTag, Info) || !Info.AbilityClass) continue;
		if (GivenClasses.Contains(Info.AbilityClass.Get())) continue;
		GivenClasses.Add(Info.AbilityClass.Get());

		// ② 造 Spec，把 Tag 打回去
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Info.AbilityClass, FMath::Max(1, Saved.AbilityLevel));
		if (Saved.AbilityStatus.IsValid()) AbilitySpec.DynamicAbilityTags.AddTag(Saved.AbilityStatus);
		if (Saved.AbilitySlot.IsValid())   AbilitySpec.DynamicAbilityTags.AddTag(Saved.AbilitySlot);

		const bool bPassive  = Info.AbilityType.MatchesTagExact(GameplayTags.My_Abilities_Type_Passive);
		bool bEquipped = Saved.AbilityStatus.MatchesTagExact(GameplayTags.My_Abilities_Status_Equipped);

		// ③ 老存档兜底
		if (bEquipped && !Saved.AbilitySlot.IsValid())
		{
			bEquipped = false;
			AbilitySpec.DynamicAbilityTags.RemoveTag(GameplayTags.My_Abilities_Status_Equipped);
			AbilitySpec.DynamicAbilityTags.AddTag(GameplayTags.My_Abilities_Status_Unlocked);
		}

		// ④ 按类型分流
		if (bPassive && bEquipped)
		{
			const FGameplayAbilitySpecHandle Handle = GiveAbility(AbilitySpec);
			TryActivateAbility(Handle);
			MulticastActivatePassiveEffect(Saved.AbilityTag, true);   // 客户端靠它点亮
		}
		else
		{
			GiveAbility(AbilitySpec);
		}
	}

	// ⑤ 补常驻被动 + 置位广播
	TArray<TSubclassOf<UGameplayAbility>> PassivesToGive;
	for (const TSubclassOf<UGameplayAbility>& PassiveClass : AlwaysGivenPassives)
	{
		if (PassiveClass && !GivenClasses.Contains(PassiveClass.Get()))
		{
			PassivesToGive.Add(PassiveClass);
		}
	}
	AddCharacterPassiveAbilitiesFromASC(PassivesToGive);

	bStartupAbilityGiven = true;
	OnAbilityGiven.Broadcast();
}
```

| 步 | 干什么 | 不做会怎样 |
|---|---|---|
| ① | Tag → Class | 不知道要给哪个技能 |
| ② | 造 Spec、把状态和槽位 Tag 打回去 | 技能是给了，但 SpellMenu 全显示 Locked，槽位全空 |
| ③ | 纠正「Equipped 但没槽位」的脏数据 | 一个没槽的技能被当成装备中，光环会误点亮 |
| ④ | 被动+装备 → 激活并广播特效；其余 → 只给不激活 | 被动光环读档后不亮 |
| ⑤ | 补常驻被动 + 置位广播 | 常驻能力（ManaSiphon 之类）缺失；UI 和被动组件不知道「可以遍历技能了」 |

### 103.6 GAS 的 `GiveAbility` 不去重

```cpp
// AbilitySystemComponent_Abilities.cpp
FGameplayAbilitySpecHandle UAbilitySystemComponent::GiveAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	// 直接追加，不检查是否已存在
	ActivatableAbilities.Items.Add(AbilitySpec);
	// ...
}
```

**同一个技能给两次 = 两条 Spec = 能激活两次 = 伤害翻倍、冷却两份、特效两层。**

所以 `RestoreAbilities()` 必须是「二选一」，不能「先给开局的再补存档的」：

```cpp
void AAura_Character::RestoreAbilities()
{
	if (!HasAuthority()) return;
	if (bAbilitiesRestored) return;      // PossessedBy 可能被再触发
	bAbilitiesRestored = true;

	UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent);
	if (!AuraASC) return;

	const UMy_LoadScreenSaveGame* SaveData = GetInGameSaveData();

	/* 老存档（这个功能加之前存的）SavedAbilities 是空的 → 退回开局那批 */
	if (SaveData && !SaveData->bFirstTimeLoadIn && SaveData->SavedAbilities.Num() > 0)
	{
		AuraASC->AddCharacterAbilitiesFromSaveData(SaveData->SavedAbilities, StartupPassiveAbility);
		return;                          // ← 走了存档路就 return，不再给开局那批
	}

	AddCharacterAbilities();
}
```

`TSet<UClass*> GivenClasses` 的作用是另一个维度：防**存档内部**重复。存档文件被手工改过、或者早期 bug 写过两条同技能记录时，同一个 Class 只给一次。

> `TSet::Add` 本身就会去重，所以「`Contains` + `Add`」看着冗余。但这里的目的是「**拦住后面的 `GiveAbility`**」，容器去重拦不住后续语句。要单次查找可以写成：
> ```cpp
> bool bAlreadyInSet = false;
> GivenClasses.Add(Info.AbilityClass.Get(), &bAlreadyInSet);
> if (bAlreadyInSet) continue;
> ```

### 103.7 老存档兜底与脏数据兜底

| 兜底 | 触发条件 | 处理 |
|---|---|---|
| 老存档 | `SavedAbilities.Num() == 0` | 退回 `AddCharacterAbilities()`，不至于空手进游戏 |
| 脏状态 | `Status == Equipped` 但没有 `AbilitySlot` | 降回 `Unlocked` |

第二种是换槽 bug 的遗留产物：技能被顶掉槽位，`Equipped` Tag 却没被清掉。读进来如果照搬，会得到一个「没槽位却算装备中」的技能 —— 光环会误点亮，SpellMenu 显示也不对。

### 103.8 一句话总结

> **Spec 是运行时对象（Handle、指针、激活状态），存档只能存值（Tag、等级）。读档时用 Tag 去 AbilityInfo 反查 Class 现场重建 Spec。因为 `GiveAbility` 不去重，重建路径必须和开局路径严格二选一。**

---

## 一百零四、`RemoveAfterActivation`：被动「显示 Locked」的真正根因（★）

### 104.1 症状

复现步骤：

1. 新建存档，进游戏，打怪升级解锁两个被动
2. 把红色被动装进红色槽 → 存档 → 退出
3. 再进这个存档 → 把黄色被动装到红色槽（红色被顶掉）
4. 存档点保存 → 打开 SpellMenu
5. **红色被动显示 Locked，点不动，也装不回去**

### 104.2 我误判了两次

| 轮次 | 我的判断 | 改动 | 结果 |
|---|---|---|---|
| 第 1 轮 | `ClearSlot` 没把被顶掉的技能降级 | 加「当前是 Equipped 才降 Unlocked」 | 无效 |
| 第 2 轮 | 被动 GA 的 `EndAbility` 先清掉了状态 Tag，导致条件判断失效 | 改成无条件降级 | 无效 |
| **真正根因** | **Spec 被引擎整个删掉了** | 换 `GiveAbility` + `TryActivateAbility` | ✅ 修好 |

前两轮都在修「状态 Tag 对不对」，但问题根本不在 Tag —— **对象已经不在了**。

### 104.3 引擎源码：`GiveAbilityAndActivateOnce` 埋的雷

```cpp
// AbilitySystemComponent_Abilities.cpp:319 附近
FGameplayAbilitySpecHandle UAbilitySystemComponent::GiveAbilityAndActivateOnce(FGameplayAbilitySpec& AbilitySpec)
{
	// ...
	Spec->RemoveAfterActivation = true;      // ← 埋雷
	// ...
}
```

```cpp
// AbilitySystemComponent_Abilities.cpp:1046 附近
void UAbilitySystemComponent::NotifyAbilityEnded(FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability, bool bWasCancelled)
{
	// ...
	if (Spec->RemoveAfterActivation && !Spec->IsActive())
	{
		ClearAbility(Handle);                // ← 引爆：Spec 从数组里删掉
	}
}
```

完整链路：

```
GiveAbilityAndActivateOnce
  └─ Spec->RemoveAfterActivation = true
        ↓
被动 GA 被顶掉槽位 → EndAbility()
        ↓
NotifyAbilityEnded
  └─ RemoveAfterActivation && !IsActive() → ClearAbility(Handle)
        ↓
Spec 从 ActivatableAbilities 消失
        ↓
SpellMenu 里 GetSpecFromAbilityTag 返回 nullptr
  └─ !bSpecValid → 显示 Locked
```

**名字已经很诚实了：`GiveAbilityAndActivateOnce` = 「给一次，激活一次，然后别留着了」。** 它是给「一次性技能」设计的（比如发射一个投射物就结束的），不适合常驻被动。

### 104.4 为什么只有「读档后」才出事

| 技能来源 | 用的函数 | `RemoveAfterActivation` | 被顶掉槽位后 |
|---|---|---|---|
| 新建档升级解锁 | `UpdateAbilityStatuses` → `GiveAbility` | `false` | Spec 留着，降级 Unlocked ✅ |
| 读档重建 | `AddCharacterAbilitiesFromSaveData` → `GiveAbilityAndActivateOnce` | **`true`** | **Spec 被删 ❌** |

所以这个 bug 潜伏了很久 —— 只有「读档 → 换槽」这条路径才会踩到。新建档怎么折腾都没事。

### 104.5 修复

两处都改成「给 + 手动激活」：

```cpp
// AddCharacterAbilitiesFromSaveData 里
if (bPassive && bEquipped)
{
	/* 不能用 GiveAbilityAndActivateOnce：它会打 RemoveAfterActivation，
	 * 被动被顶掉槽位 EndAbility 时 Spec 会被引擎删掉（表现为 SpellMenu 变 Locked）。
	 * 特效仍走 Multicast，客户端靠它点亮 */
	const FGameplayAbilitySpecHandle Handle = GiveAbility(AbilitySpec);
	TryActivateAbility(Handle);
	MulticastActivatePassiveEffect(Saved.AbilityTag, true);
}
```

```cpp
// AddCharacterPassiveAbilitiesFromASC 里（常驻被动，同样问题）
const FGameplayAbilitySpecHandle Handle = GiveAbility(AbilitySpec);
TryActivateAbility(Handle);
```

`GiveAbility` + `TryActivateAbility` 和 `GiveAbilityAndActivateOnce` 的唯一实质区别就是**不打 `RemoveAfterActivation` 标记**。激活效果一样。

### 104.6 连带修复：UI 不知道技能被降级了

`ServerEquipAbility` 顶掉占用者时，只清了槽、停了特效，但**没告诉 UI**：

```cpp
if (FGameplayAbilitySpec* Occupant = GetSpecWithSlot(Slot))
{
	const FGameplayTag OccupantTag = GetAbilityTagFromAbilitySpec(*Occupant);
	const int32 OccupantLevel = Occupant->Level;

	if (IsPassiveAbility(*Occupant))
	{
		MulticastActivatePassiveEffect(OccupantTag, false);
		OnDeactivatePassiveAbility.Broadcast(OccupantTag);
	}
	ClearSlot(Occupant);

	/* 被顶掉的技能现在是 Unlocked 了，必须告诉 UI。
	 * 不通知的话技能球会停在"已装备"，而且存档后再读档才暴露问题 */
	if (OccupantTag.IsValid())
	{
		ClientUpdateAbilityStatus(OccupantTag, GameplayTags.My_Abilities_Status_Unlocked, OccupantLevel);
	}
}
```

注意 `OccupantTag` / `OccupantLevel` 必须在 `ClearSlot` **之前**取。`ClearSlot` 会改 `DynamicAbilityTags`，虽然不影响 `AbilityTag`（那是 `Spec.Ability->AbilityTags` 上的），但先取更安全 —— 万一以后 `ClearSlot` 内部又加了清理逻辑。

### 104.7 教训：看到「Locked」先分两种情况

| 现象 | 可能原因 | 怎么区分 |
|---|---|---|
| 显示 Locked | ① 状态 Tag 不对（Eligible / 缺失） | `GetSpecFromAbilityTag` 能拿到 Spec → 查 `DynamicAbilityTags` |
| 显示 Locked | ② **Spec 根本不存在** | `GetSpecFromAbilityTag` 返回 `nullptr` |

**先确认对象在不在，再查属性对不对。**

我前两轮直接跳到「属性对不对」，白改了两遍。正确的第一步应该是：

```
在 GetSpecFromAbilityTag 里打一行日志：找到了没有？
```

一行日志就能省两轮误判。

### 104.8 顺带补的防御

`GetSpecFromAbilityTag` 里加判空：

```cpp
for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
{
	// 客户端的技能类可能还没复制过来，这时 Ability 是空指针
	if (!Spec.Ability) continue;
	...
}
```

客户端 `ActivatableAbilities` 是复制过来的，`Spec.Ability`（UClass 指针）可能还没到，`Spec.Ability.Get()->AbilityTags` 会崩。

### 104.9 一句话总结

> **`GiveAbilityAndActivateOnce` 会给 Spec 打 `RemoveAfterActivation`，技能一结束就被引擎删掉。它只适合一次性技能，常驻被动必须用 `GiveAbility` + `TryActivateAbility`。SpellMenu 显示 Locked 有两种原因 —— 状态不对，或者对象没了，先查后者。**


---

## 一百零五、check-then-subscribe 与「丢失唤醒」（★）

### 105.1 症状

主机玩家装配了被动光环，主机屏幕上正常。客户端屏幕上，主机角色**没有光环特效**。

打日志确认：

```
LogTemp: Warning: [Passive] Multicast My_Abilities.Passive.ManaSiphon -> 1, NetMode=2
LogTemp: Warning: [Passive] Multicast My_Abilities.Passive.HaloOfProtection -> 1, NetMode=2
```

`NetMode=2` 是 ListenServer，**只有主机打出了这条日志，客户端一条都没有**。

结论：不是「RPC 到了客户端但没处理」，而是 **RPC 根本没到客户端**。

### 105.2 被动特效本来有两条通道

```
通道 A（事件 / 实时）：
  ServerEquipAbility ⑥ → MulticastActivatePassiveEffect(Tag, true)
    └─ [RPC] → 客户端 MulticastActivatePassiveEffect_Implementation
          └─ OnActivatePassiveAbility.Broadcast(Tag, true)
                └─ 被动组件 OnPassiveActivate → Activate()
  ↑ 玩家在 SpellMenu 里点「装配」时走这条，一直好用

通道 B（快照 / 迟到）：
  被动组件 BeginPlay / OnASCRegistered → ActivateIfEquipped()
    └─ 查当前状态是不是 Equipped → 是就 Activate()
  ↑ 出生时补一次，专门对付「Multicast 发的时候我不在场」
```

**通道 A 是「事件」：只通知「刚才发生了变化」，不通知「现在是什么状态」。**
**通道 B 是「快照」：不看历史，只看当前状态。**

出生读档时，`MulticastActivatePassiveEffect` 是在 `RestoreAbilities()` 里发的 —— 那一刻晚加入的客户端根本还没创建这个角色，RPC 找不到接收者就丢了。**改成 Reliable 也没用**：可靠 RPC 只保证「发给当时在场的客户端」，不在场的不补发。

所以客户端只剩通道 B。但通道 B 当时被 `bStartupAbilityGiven` 挡在门外，**空转**。

### 105.3 时序：两条时间线各自断在哪

**时间线一：服务器（主机）**

```
PossessedBy
 ① My_InitAbilityActorInfo()      绑 Owner / Avatar
 ② LoadProgress()                 等级、属性
 ③ RestoreAbilities()
      ├─ GiveAbility(被动)        列表有了
      ├─ TryActivateAbility        GA 跑起来了
      ├─ MulticastActivatePassiveEffect  ← 发给"此刻在场的客户端"
      ├─ bStartupAbilityGiven = true
      └─ OnAbilityGiven.Broadcast()      ← 主机自己的组件听得到
```

**时间线二：客户端**

```
① 服务器 SpawnDefaultPawnFor → 角色复制到客户端
② 客户端 BeginPlay → 被动组件 BeginPlay
      ├─ 订阅 OnActivatePassiveAbility
      ├─ 订阅 OnAbilityGiven
      └─ ActivateIfEquipped()
            └─ bStartupAbilityGiven == false → return   ❌ 空转
③ 稍后 ActivatableAbilities（FastArray）复制到达
      └─ OnRep_ActivateAbilities()（引擎的复制回调）
            ├─ bStartupAbilityGiven = true
            └─ OnAbilityGiven.Broadcast()
                  └─ 之前如果没订阅 → 这次通知丢失
```

关键点：**`bStartupAbilityGiven` 不是 `UPROPERTY(Replicated)`，客户端本地永远是 `false`，直到 `OnRep_ActivateAbilities` 把它改成 `true`。**

所以客户端上「技能列表就绪」的唯一信号是 `OnRep_ActivateAbilities` 里的那次广播。而被动组件的 `BeginPlay` 和这次广播的先后顺序，**不保证**。

### 105.4 这就是「丢失唤醒」（lost wakeup）

经典并发问题：

```
生产者                          消费者
  flag = true;
  cond.Signal();  ─────X────>    if (flag) { ... }   // 信号先到，还没 Wait
                                 cond.Wait();         // 等一个永远不会再来的信号
```

`Signal` 在 `Wait` 之前发出，消费者永远等下去。

游戏里没有多线程，但**「对象生命周期」和「网络复制时序」制造了同样的效果**：

- 生产者 = `OnRep_ActivateAbilities`（一次广播就过去）
- 消费者 = 被动组件（可能还没订阅）

**委托不记事。** 广播那一刻没订阅，这次通知就永久消失。

### 105.5 解法：bool + 委托，两个都要

| 只有 bool | 只有委托 | 两者配合 |
|---|---|---|
| 能防止「技能还没给就激活」<br>但「技能给了之后」没人叫它 | 能收到「以后」的通知<br>但「之前」发生的永远收不到 | 先查 bool 决定**现在**要不要做<br>同时订阅委托等**以后**的通知 |

这就是 **check-then-subscribe**（先检查，再订阅）：

```cpp
void UMy_PassiveNiagaraComponent::BeginPlay()
{
	Super::BeginPlay();

	UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(
		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()));

	if (AuraASC)                                    // 分支 A：ASC 已经有了
	{
		AuraASC->OnActivatePassiveAbility.AddUObject(this, &UMy_PassiveNiagaraComponent::OnPassiveActivate);

		CachedASC = AuraASC;
		// ① subscribe：以后技能给完会叫我
		AuraASC->OnAbilityGiven.AddUObject(this, &UMy_PassiveNiagaraComponent::OnAbilitiesGiven);
		// ② check：技能可能已经给完了（晚到者），现在就试一次
		ActivateIfEquipped(AuraASC);
	}
	else if (IMy_CombatInterface* CombatInterface = Cast<IMy_CombatInterface>(GetOwner()))
	{
		// 分支 B：ASC 还没有，等接口通知（回调里同样是 subscribe + check）
		CombatInterface->GetOnASCRegistered().AddWeakLambda(this, [this](UAbilitySystemComponent* InASC)
		{
			if (UMy_AuraAbilitySystemComponent* InAuraASC = Cast<UMy_AuraAbilitySystemComponent>(InASC))
			{
				InAuraASC->OnActivatePassiveAbility.AddUObject(this, &UMy_PassiveNiagaraComponent::OnPassiveActivate);

				CachedASC = InAuraASC;
				InAuraASC->OnAbilityGiven.AddUObject(this, &UMy_PassiveNiagaraComponent::OnAbilitiesGiven);
				ActivateIfEquipped(InAuraASC);
			}
		});
	}
}

void UMy_PassiveNiagaraComponent::OnAbilitiesGiven()
{
	ActivateIfEquipped(CachedASC.Get());
}

/* 快照对账：不问"刚才发生了什么事件"，只问"现在是什么状态" */
void UMy_PassiveNiagaraComponent::ActivateIfEquipped(UMy_AuraAbilitySystemComponent* AuraASC)
{
	if (AuraASC == nullptr || !AuraASC->bStartupAbilityGiven) return;    // ← guard 不能删

	const FGameplayTag StatusTag = AuraASC->GetStatusTagFromAbilityTag(PassiveSpellTag);
	if (StatusTag.MatchesTagExact(FMy_AuraGameplayTags::GetInstance().My_Abilities_Status_Equipped))
	{
		Activate();
	}
}
```

为什么 `CachedASC` 要用 `TWeakObjectPtr`：委托回调里需要 ASC 指针，但 Lambda 直接捕获裸指针会被 GC 坑（ASC 被销毁后回调还在）。`TWeakObjectPtr::Get()` 拿不到就是 `nullptr`，安全。

### 105.6 为什么 guard 不能删

我一度想过「既然订阅了 `OnAbilityGiven`，guard 就没用了，删掉吧」。**不能删**：

```cpp
FGameplayTag UMy_AuraAbilitySystemComponent::GetStatusTagFromAbilityTag(const FGameplayTag& AbilityTag)
{
	if (const FGameplayAbilitySpec* Spec = GetSpecFromAbilityTag(AbilityTag))   // ← 遍历整个列表
	{
		return GetStatusTagFromAbilitySpec(*Spec);
	}
	return FGameplayTag();
}
```

而 `GetSpecFromAbilityTag` 里：

```cpp
for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
{
	if (!Spec.Ability) continue;                    // 这个判空是后补的
	for (const FGameplayTag& Tag : Spec.Ability.Get()->AbilityTags)
```

`ActivatableAbilities` 在客户端是**复制**来的 FastArray。复制过程中会出现「Spec 条目到了，但 `Spec.Ability`（UClass 指针）还是空」的中间态 —— 引擎自己的 `OnRep_ActivateAbilities` 里那段 0.5 秒重试逻辑就是为这个存在的。

`bStartupAbilityGiven` 的准确含义不是「技能给了没」，而是 **「技能列表可以安全遍历了」**。它同时挡住了两种情况：

1. 技能还没给
2. 技能给了，但类还没复制过来

### 105.7 这个模式在项目里出现好几次

| 位置 | bool（状态标记） | 委托（事件） | 谁先谁后 |
|---|---|---|---|
| 被动 Niagara 组件 | `bStartupAbilityGiven` | `OnAbilityGiven` | 组件 BeginPlay vs `OnRep_ActivateAbilities` |
| **OverlayWidgetController** | `bStartupAbilityGiven` | `OnAbilityGiven` | HUD 创建 vs `GiveAbility` |
| ASC 复制回调 | `bStartupAbilityGiven` | `OnAbilityGiven` | 引擎内部 |
| 角色属性 | `bDefaultAttributesApplied` | —— | 防重复套 GE |
| 角色技能 | `bAbilitiesRestored` | —— | 防 `PossessedBy` 再触发 |

`My_OverlayWidgetController.cpp` 里那段是最教科书的一版：

```cpp
//处理OnAbilityGiven这个委托先广播brocast再绑定回调函数的问题
//因为GiveAbility()和HUD创建WidgetController的时间是不确定的
if (GetAuraASC()->bStartupAbilityGiven)
{
	BroadcastAbilityInfo();          // 已经发生过 → 现在就补一次
}
else
{
	GetAuraASC()->OnAbilityGiven.AddUObject(this, &UMy_OverlayWidgetController::BroadcastAbilityInfo);   // 还没发生 → 等
}
```

**规律：只要「数据准备好了」这个事件可能早于「订阅者创建」，就必须一对 bool + 委托。** 这个模式在 Lyra 里叫 `check-then-subscribe`，在并发编程里叫「避免丢失唤醒」。

### 105.8 一句话总结

> **委托不记事 —— 广播那一刻没订阅就永久丢失。要接住「可能已经发生过」的事件，必须 bool 记录「发生过没有」（给晚到者补做）+ 委托接「以后还会发生」（正常时序）。两者缺一不可。**


---

## 一百零六、被动特效只在读档后消失：事件与状态的分工（★）

### 106.1 症状

| 场景 | 服务器 | 客户端 |
|---|---|---|
| 新建存档 → 升级解锁 → 装配被动 | 有光环 | **有光环** |
| 存档 → 退出 → 读档 | 有光环 | **没有光环** |

同一个装配逻辑，同一份代码，只有"读档"这一条路径出事。

### 106.2 第一层原因：时间窗

被动特效的激活只有一条通路：`MulticastActivatePassiveEffect`（`NetMulticast, Unreliable`）。

| 场景 | 给技能那一刻，客户端在不在 | Multicast 能否送达 |
|---|---|---|
| 无存档 | **在**（装配是玩家在游戏内操作） | 能 |
| 读档 | **不在**（服务器先读完档，客户端后连） | 不能 |

`Multicast` 只发给"发送那一刻已经连上的连接"，**没有历史回放**。读档时那几条 RPC 早就发完了。

### 106.3 第二层原因：`COND_ReplayOrOwner`

按理说客户端可以自己查一下"这个被动装没装"，但这条路被引擎堵死了：

```cpp
// AbilitySystemComponent.cpp:1620
Params.Condition = COND_ReplayOrOwner;
DOREPLIFETIME_WITH_PARAMS_FAST(UAbilitySystemComponent, ActivatableAbilities, Params);
```

**`ActivatableAbilities`（技能列表）只复制给 Owner 自己。** 客户端看主机角色的 ASC，`GetActivatableAbilities()` 永远是空数组。

于是读档时客户端面对的是死局：

| 想做的事 | 被什么堵住 |
|---|---|
| 收 Multicast 通知 | 客户端还没连，RPC 已发完 |
| 自己查技能列表补上 | 别人的技能列表根本不复制给你 |
| 问服务器 | 不拥有那个 ASC，Server RPC 发不出去 |

**无存档时这两个问题都不存在** —— "客户端在场"这一条就绕过了全部。所以这个缺陷一直潜伏着，直到存档功能把"给技能"提前到客户端连接之前。

### 106.4 试错三次，前两次都错在同一个地方

| 轮次 | 假设 | 改法 | 结果 |
|---|---|---|---|
| 1 | "广播次数不够" | `OnRep_ActivateAbilities` 每次都广播 + 组件定时重试 20 次 | 失败 |
| 2 | "载体选错了" | 给 Niagara 组件加 `bActive` 复制 + `SetIsReplicatedByDefault(true)` | 失败，**且把新建存档也搞坏了** |
| 3 | 先查引擎源码 | 发现 `COND_ReplayOrOwner`，换载体到 Character | 成功 |

**第 1 轮的错**：假设客户端能读到技能列表。实际读不到，广播一百次也查不出状态。改的是"通知频率"，而堵点在"数据根本不在"。

**第 2 轮的错**：`UNiagaraComponent` 本身**一个复制属性都没有**（`NiagaraComponent.h` 里搜不到任何 `Replicated`）。`bReplicates = true` 对它不带来任何数据，只带来"参与复制流程"这件事本身。而参与流程意味着客户端可能在组件 `RegisterComponent` 之前就收到 `OnRep` 并调用 `Activate()`：

```cpp
OnRep_bActive(true) → Activate();        // 组件还没注册好，白调
      ↓ 但 IsActive() 已经是 true
Multicast 到达 → if (!IsActive()) Activate();   // 被跳过
```

一次无效的激活，把后面所有有效激活都挡在门外。

**教训：先确认"数据在不在客户端"，再改逻辑。** 前两轮都在"数据应该在"的错误前提上优化代码。

### 106.5 正确方案：状态复制 + 事件

既然客户端读不到技能列表，就让**状态自己走复制**，不依赖查询。

| 层 | 谁 | 干什么 |
|---|---|---|
| 权威状态 | `AMyCharacter_Base::ActivePassiveTags`（`FGameplayTagContainer` + `ReplicatedUsing`） | 记录"身上哪些被动在亮" |
| 服务器写 | `SetPassiveTagActive(Tag, bool)` | `MulticastActivatePassiveEffect` 里顺手更新 |
| 客户端读 | `OnRep_ActivePassiveTags()` | 遍历自己的 Niagara 组件，按容器内容 `SetVisualActive()` |
| 纯表现 | `UMy_PassiveNiagaraComponent::SetVisualActive()` | 只做本地 `Activate()` / `Deactivate()`，**不参与复制** |

四条路径全部收口到同一个函数：

| 场景 | 触发者 |
|---|---|
| 新建存档装配 | Multicast → `OnPassiveActivate`（原路径）+ 容器复制 → `OnRep` |
| 读档晚到 | 容器**初始复制** → `OnRep` |
| 换槽顶掉 | `SetPassiveTagActive(false)` → 复制 → `OnRep` |
| 开局直授被动 | 服务器 `ActivateIfEquipped` → 写容器 → 复制 |

**关键差别**：`Multicast` 是"喊一声"，错过就没了；**属性复制带初始快照**，晚到多久都能补上。

### 106.6 通用规则

> **"在场的人要立刻响应" → 用 RPC 事件。**
> **"晚到的人也要看到" → 用复制状态。**
> 两者都需要时，两条都得有，而且**状态那条必须是权威来源**，事件只是加速。

另外两条：

- **表现组件（Niagara / 音效 / Decal）不要为了同步状态去开 `bReplicates`**。把它们的状态放在拥有它们的 Actor 上复制，组件只做本地表现。
- 凡是"只有事件、没有状态"的设计，单机/在场时完全正常，一旦出现**晚到者**（读档重连、中途加入、断线重连）就必然暴露。

### 106.7 顺带澄清：`COND_OwnerOnly` 的 "Owner" 是谁

```cpp
// RepLayout.cpp:7136
ConditionMap[COND_OwnerOnly] = bIsOwner;
```

`bIsOwner` 来自 `RepFlags.bNetOwner`，服务器发送时按连接算：

```cpp
RepFlags.bNetOwner = (OwningActor && OwningActor->IsOwnedBy(Connection->PlayerController));
```

`OwningActor` 是顺着 **`AActor::Owner`** 链往上爬，找到带网络连接的那个 Actor。对 ASC 来说：

```
PlayerController（网络连接入口）
      ↑ Owner
PlayerState（PlayerState.cpp:235 SetOwner(C)）
      ↑ 挂着
UMy_AuraAbilitySystemComponent
      └─ ActivatableAbilities（COND_OwnerOnly）
```

**每个玩家各有一条独立的链。** 主机 PlayerState 的技能列表，只发给主机那条连接，客户端 B 的连接不是它的 Owner，所以不发。

两个容易混的 "Owner"：

| 名字 | 是什么 | 影响复制吗 |
|---|---|---|
| `AActor::Owner` | UE 内置的 Actor 拥有关系 | **是**，`COND_OwnerOnly` 就看这个 |
| `ASC->OwnerActor` | GAS 自己的字段，通常指向 PlayerState | 否，和复制条件无关 |

`COND_ReplayOrOwner` 里的 "Replay" 是**录像回放系统**（`RepFlags.bReplay`），不是"重发一遍"。

### 106.8 一句话总结

> **客户端有主机角色的 ASC，但没有它的技能列表。** 想让客户端知道"别人身上有什么状态"，只能在**结果类数据**（属性、GE、Cue、自定义复制容器）里加一项，不能去撬"能力类数据"那把锁。

## 一百零七、World 与 Level：切关卡到底换了什么（★）

今天没写代码。起因是要做世界存档，得先搞明白「世界数据存在哪」，
结果一路问到 `GetWorldContext`、PIE 多窗口、`ServerTravel`。

### 107.1 四层结构

| 层级 | 是什么 | 管什么 | 生命周期 |
|---|---|---|---|
| `FWorldContext` | 引擎的管理条目 | 记录世界是编辑器 / PIE / Game，TravelURL | 进程级，不销毁 |
| `UWorld` | 一次独立的模拟 | 物理、导航、渲染、tick 时钟、GameMode | **切图销毁重建** |
| `ULevel` | Actor 的容器 | 装 Actor，可单独加载 / 卸载 | 随 World 死，或单独卸载 |
| `AActor` | 具体游戏对象 | 怪、门、Checkpoint、玩家 | 随 Level 生灭 |

包含关系：`FWorldContext ⊃ UWorld ⊃ ULevel ⊃ AActor`

**`GetWorldContext` 返回的不是 World。** 它返回 `FWorldContext&`，里面含一个 `UWorld*`。
要拿当前世界用 `GetWorld()`。

`WorldContextObject` 参数的作用是「找 World 的锚点」——静态函数没有 `this`，
拿不到 `GetWorld()`，只能由调用方塞一个属于某个 World 的对象进来反查。
PIE 同时开 3 个窗口就有 3 个 World，不指定就不知道该拿哪个的 PlayerController。

### 107.2 World 不装 Actor，Level 才装

`UWorld` 本身不存 Actor，它管的是子系统（物理 / 导航 / 渲染 / 时钟 / GameMode）。
Actor 挂在 `ULevel` 上：

```cpp
AActor::GetLevel()   // 返回 ULevel*，不是 UWorld*
```

一个 World 必有 **1 个 Persistent Level**，可以有 **0..N 个 Streaming Level**。

编辑器里 `Window → Levels` 能看到当前 World 的所有 Level。Aura 项目只有一行：

```
Persistent Level    AuraVillage
```

所以「Level = 关卡」这个理解在 Aura 里成立，但**不完整**。
UE 的 Level 更准确是「关卡的一个可加载层」，不是关卡本身。
中文把游戏设计的 Level（一关）和引擎的 Level（场景层）都翻成「关卡」，误解就来自这里。

### 107.3 为什么同时有多个 World

**每个需要独立模拟的地方，就要一个 World。**

| World | 何时存在 | 干什么 |
|---|---|---|
| Editor World | 打开编辑器 | 编辑态，**冻结不跑游戏** |
| PIE World × N | 点 Play | 运行态，服务器 1 份 + 每个客户端 1 份 |

点 Play 是**克隆**，不是切换模式。PIE 里挪了 Actor，关掉后编辑器里还在原位——不是同一个对象。

客户端必须独立，因为**客户端不在同一台机器上**，内存没法共享。
网络同步不是「设计复杂」，是物理隔离的唯一解（云游戏除外，那是另一种取舍）。

### 107.4 换关卡的三个理由

1. **内存** —— 不换的话所有章节资产常驻，几 GB 起步，直接爆
2. **规则** —— 不同关卡可以换 GameMode（菜单图没有 Pawn，Boss 图要计时）
3. **状态清晰** —— Actor 全销毁重建，没有残留的 Timer / 委托 / 引用

**换 World ≠ 换 GameMode 类。** 同一个 `AMyGameModeBase` 重新实例化，
CDO 配置不变，但成员变量全丢。所以每次进新关卡都要重新 `RetrieveInGameSaveData()`。

`PlayerStartTag` 要同步进 GameInstance —— **GameMode 会死，GameInstance 不会。**

### 107.5 大型游戏的三种架构

| 类型 | 代表 | 结构 | 切场景 |
|---|---|---|---|
| 线性章节 | 黑神话、战神 | 每章一个 `.umap` | 换 World |
| 无缝开放世界 | 赛博朋克、巫师 3 | 1 个超大 World + Streaming / World Partition | 不换 |
| 副本制 | 魔兽、命运 2 | 主世界长期存活，副本是独立 World | 进副本才换 |

魔兽最典型：主城那个 World 在服务器上开了几年没关；点「进入副本」，
服务器创建一个新 World，打完就销毁。

### 107.6 联机切关卡：ServerTravel 与时间差

`ServerTravel` 时**每台机器各自换自己那份 World**，不是「服务器换一个、客户端指过去」。

```
服务器：销毁 World A → 加载 World B → 开始读档 → 发 Multicast
客户端：收到通知 → 销毁自己的 A → 加载自己的 B   ← 慢半拍
```

**时间差 = 客户端加载地图的耗时。** 服务器发 Multicast 时客户端还没有 World 可以接收
—— 这就是第 106 章那个 bug 的物理原因。

| | Non-Seamless（Aura 用的） | Seamless |
|---|---|---|
| PlayerState | 销毁重建 | **保留** |
| 玩家状态 | 必须自己搬 | 自动跟过去 |

所以 `MapEntrance` 必须**先存盘再切图**：切完当前 World 就访问不到了。

### 107.7 World Settings 与默认 GameMode

World Settings 是每张图一份，但**不用每张都配**：

- `Project Settings → Maps & Modes → Default GameMode` 配默认值
- 关卡里 `Game Mode Override` **留空就用默认**
- 只有特殊的图（菜单、Boss 战、过场）才覆盖

GameMode 里还配着 `PlayerControllerClass` / `DefaultPawnClass` / `HUDClass`，
所以「换 GameMode」实际是「换整套游戏形态」。

### 107.8 存档的归属：谁跟着谁走

**World 死了，只有存档记得它曾经什么样。**

| 数据 | 跟着谁走 | 放哪 |
|---|---|---|
| 玩家等级 / 技能 / 属性 | 人 | `SaveGame` 的角色字段 |
| Checkpoint 踩没踩 / 怪刷没刷 | 关卡 | `SavedMaps` 按 `MapAssetName` 分组 |
| 当前用哪个槽位 | 全局 | `GameInstance`（跨 World 存活） |

判据不是「数据量大小」，是**「角色能不能离开这个世界」**：

- 能带走（泰拉瑞亚 `.plr` + `.wld`、饥荒 DST 的 Master / Caves shard）→ 必须分文件
- 绑死在这个世界（Aura、博德之门 3、上古卷轴 5）→ 单文件

`SavedMaps` 是数组，正因为不同关卡是不同 World，各自要留一条记录。

顺带澄清：`SaveGameToSlot` 内部是 `FFileHelper::SaveArrayToFile` 直接覆盖，
**本身就不是原子写**。分文件并不能解决原子性，只是把「整档损坏（可检测）」
换成「部分成功（静默错位）」。真要原子写，得自己写 tmp + `IFileManager::Move`。

### 107.9 一句话总结

> **Level 是可加载的内容单位，World 是一次模拟。换关卡就是扔掉这次模拟、重建一次。**
> 网络同步、Seamless Travel、存档分家，全都是这一句话的衍生。
## 一百零八、世界数据存档：书签与记录是两件事（★）

今天把世界数据存档跑通了：数据结构、`SaveWorldState`、`LoadWorldState`、Checkpoint 接线。
最花时间的不是写代码，是搞清楚「三个 `MapAssetName`」的关系，以及序列化那四行到底在做什么。

### 108.1 世界数据存的是什么

一张图里**会变**的东西：Checkpoint 踩没踩、刷怪点刷没刷、门开没开。
**不会变**的东西（地形、灯光、摆好的房子）在 `.umap` 里，不进存档。

判据：只有实现了 `IMy_SaveInterface` 的 Actor 才存。

```cpp
bool ShouldLoadTransform();   // 读档时要不要恢复位置
void  LoadActor();            // 读档后的后处理（点亮、开门）
```

接口的唯一作用是**筛选**。不筛的话遍历会把特效、子弹、掉落物全存进去。

### 108.2 两层结构：书签 vs 记录

存档里有两处都叫 `MapAssetName`，回答的是不同问题。

| 位置 | 数量 | 回答什么 | 谁读它 |
|---|---|---|---|
| `SaveGame->MapName` | 一条 | 玩家在哪（显示名，如 `Aura Village`） | 读档界面、`TravelToMap` 查 `Maps` 表 |
| `SaveGame->MapAssetName` | 一条 | 玩家在哪（资产名，如 `AuraVillage`） | `PlayerDied` 的 `OpenLevel` |
| `SavedMaps[i].MapAssetName` | 每条一份 | 这条记录属于哪张图 | `LoadWorldState` 按当前关卡名查 |

**外层的是书签（只有一条，指最新），数组里的是章节号（每张去过的图一条）。**

`DestinationMapAssetName` 不是第四个名字，它是函数参数，只用来改书签。

#### 走一遍：新档 → 村庄 → 地下城 → 村庄

| 步骤 | 触发 | `WorldName` | 书签 | `SavedMaps` |
|---|---|---|---|---|
| 0 新建档 | `SaveSlotData` | — | AuraVillage | `[]` |
| 1 村庄踩点 | `SaveWorldState(World)` | AuraVillage | AuraVillage | `[AuraVillage]` |
| 2 走进传送门 | `SaveWorldState(World, "Dungeon")` | **AuraVillage** | **Dungeon** | `[AuraVillage]` |
| 3 地下城踩点 | `SaveWorldState(World)` | Dungeon | Dungeon | `[AuraVillage, Dungeon]` |
| 4 走回村庄 | `SaveWorldState(World, "AuraVillage")` | **Dungeon** | **AuraVillage** | 两条都在 |
| 5 读档 | — | — | — | 按 `WorldName` 取对应那条 |

步骤 2 最能说明问题：**书签已经指向地下城，但数组里一条地下城的记录都没有。**
因为人还在村庄，存的是村庄的数据。切图成功后两者才自然相等——那是结果，不是因果。

#### 最容易写错的一处

在 `SaveWorldState` 里想找当前图的记录，写成：

```cpp
SaveGame->GetSavedMapWithMapName(SaveGame->MapName);   // 传了显示名
```

数组里存的是资产名，**永远查不到，永远返回空**。
表现是「存了 0 个 Actor」，查半天以为是接口没实现。

### 108.3 序列化的四行代码

```cpp
FMemoryWriter Writer(SavedActor.Bytes, true);
FObjectAndNameAsStringProxyArchive Archive(Writer, false);
Archive.ArIsSaveGame = true;
Actor->Serialize(Archive);
```

| 行 | 作用 | 去掉会怎样 |
|---|---|---|
| 1 | 建一条「写出去」的通道，终点是 `Bytes` | 数据无处可写 |
| 2 | 把 `UObject*` 字段转成路径字符串 | 对象指针按索引存，读回来指向错误内存 |
| 3 | **过滤器：只放行 `UPROPERTY(SaveGame)`** | 整个 Actor 上百个属性全写进去，几十字节涨到几 KB |
| 4 | 遍历属性，逐个写进 Archive | 什么都不发生 |

第 1 行的 `true` 是 `bIsPersistent`，只影响 `FName` 的存法：
`false` 存名字表索引（跨进程失效），`true` 存字符串。**存盘必须传 `true`。**

第 2 行对 `AMy_CheckPoint` 其实什么都没干（只有一个 bool，不是对象指针）。
但只要以后存了任何 `UObject*` 字段，没有它就会崩。属于通用保险。

#### 一个 bool 为什么占 44 字节

`Serialize` 写每个属性都是 tagged 格式：

```
[属性名 "bReached"      13 字节]   FString：长度4 + 8字符 + '\0'
[类型名 "BoolProperty"  17 字节]
[长度占位 int32          4 字节]
[值 true                 1 字节]
[结束标记 "None"         9 字节]
──────────────────────────────
合计                    44 字节
```

代价换来的是**兼容性**：以后给 Checkpoint 加一个 `UPROPERTY(SaveGame) int32 VisitCount`，
老存档里没这条记录，读的时候按名字找不到就跳过，新字段保持默认值，**老存档不会崩**。

#### 读写是同一行代码

```cpp
// 写
FMemoryWriter Writer(Bytes, true);
FObjectAndNameAsStringProxyArchive A(Writer, false);
A.ArIsSaveGame = true;
Actor->Serialize(A);

// 读
FMemoryReader Reader(Bytes);
FObjectAndNameAsStringProxyArchive A(Reader, false);
A.ArIsSaveGame = true;
Actor->Serialize(A);      // ← 同一行，方向反了
```

`Serialize` 不知道自己是读还是写，**是传进去的 Archive 决定的**。
`FArchive::operator<<` 内部：Writer 就从变量拷到 `Bytes`，Reader 就从 `Bytes` 拷到变量。

### 108.4 为什么不直接存字段

现在需要存的 Actor 只有 2 种，各一个 bool：

```
ACheckpoint           → bReached
AAuraEnemySpawnVolume → bHasSpawned
```

这个规模下直接存字段确实更直观。代价是**每加一种可存 Actor 就要改三处**：
加一个 struct、加一个数组、在遍历里加一个 `else if`。

而字节流方案里这段代码永远不用改：

```cpp
for (AActor* Actor : TActorRange<AActor>(World))
{
    if (!Actor->Implements<UMy_SaveInterface>()) continue;
    FMemoryWriter Writer(SavedActor.Bytes, true);
    Archive.ArIsSaveGame = true;
    Actor->Serialize(Archive);
}
```

新加一个 `AMy_Chest`，只要写 `UPROPERTY(SaveGame) bool bIsLooted;`，存档系统一个字都不用动。
**`UPROPERTY(SaveGame)` 的意义就是让「存什么」由 Actor 自己声明。**

一个误解要澄清：`Bytes` 只在存盘和读盘两个瞬间存在。
游戏跑起来之后数据全在 Actor 的成员变量上，断点、Watch、蓝图都能直接看。
「不直观」只发生在打开 `.sav` 文件的时候。

### 108.5 保存与读取的流程

保存 `SaveWorldState`：

```
取关卡名 → 去掉 StreamingLevelsPrefix
→ 读档
→ 没这条记录就新建一条
→ 遍历 Actor，只挑实现了接口的
→ 名字 + Transform + Serialize 进 Bytes
→ 写盘
```

读取 `LoadWorldState`：

```
取关卡名 → 读档
→ 按 WorldName 找记录，找不到直接返回
→ 遍历 Actor，按 ActorName 匹配存档里的记录
→ ShouldLoadTransform 为真就 SetActorTransform
→ Bytes 反序列化回成员变量
→ LoadActor() 让 Actor 自己做后处理
```

#### StreamingLevelsPrefix 是 PIE 的克隆标记

```cpp
// 打包后
World->GetMapName()   →  "AuraVillage"
// 编辑器里点 Play
World->GetMapName()   →  "UEDPIE_0_AuraVillage"
```

不去掉的话，编辑器里存的档打包后按名字找不到记录，世界数据全丢。
`RemoveFromStart` 匹配不上时原样返回，所以打包后这两行是空操作——但你不能省。

#### 拿引用而不是副本

教程用 `GetSavedMapWithMapName()` 拿副本，改完要手动写回数组，忘了就静默失败。
改成 `FindByPredicate` 拿指针，改的就是数组本身。

**但拿到指针之后不能再 `Add`**，因为 `TArray::Add` 可能扩容，原地址失效。
所以顺序必须是「先 `Add` 后取指针」。

### 108.6 改书签的三个时机

书签只有一个真实消费者：

```cpp
// AuraGameModeBase.cpp:231
UGameplayStatics::OpenLevel(DeadCharacter, FName(SaveGame->MapAssetName));
```

教程在「切图前」改，因为 `DestinationMapAssetName` 来自 `AMapEntrance` 的配置字段，
切图后那个 Actor 就销毁了，这个信息再也拿不到。

三种做法：

| | A（现状） | B（在 LoadWorldState 改） | C（踩点也改） |
|---|---|---|---|
| 踩 Checkpoint 更新书签 | 否 | 否 | **是** |
| 切图时更新 | 是 | 是 | 是 |
| `LoadWorldState` 职责 | 纯读 | **读 + 写** | 纯读 |
| 额外读盘写盘 | 0 | +1 次 | 0 |
| 窗口期 | 有 | 无 | 有（更短） |

**方案 A 的窗口期**：切图前书签已经指向目的地，但人还在旧图。
这一刻崩溃，下次读档会进一个从没去过的图。

方案 B 能消除窗口期，但把「恢复现场」的函数变成「读改写」，职责混乱，还要多写一次盘。

方案 C 是折中：`DestinationMapAssetName` 为空时用 `WorldName` 兜底。
既让踩存档点能纠正书签，又不动 `LoadWorldState`。

**Demo 阶段先用 A。** 窗口期崩溃概率极低，而且只有一个切图入口，A 的隐含约定成立
（「所有跨图都必须经过 MapEntrance」）。

以后要换成 C，改 `SaveWorldState` 两处：

```cpp
const FString TargetMap = DestinationMapAssetName.IsEmpty() ? WorldName : DestinationMapAssetName;
SaveGame->MapAssetName = TargetMap;

const FString ResolvedMapName = GetMapNameFromMapAssetName(TargetMap);
if (!ResolvedMapName.IsEmpty())   // 查不到时保留原值，别把读档界面的文字清空
{
    SaveGame->MapName = ResolvedMapName;
}
```

### 108.7 遍历 World 里所有 Actor

```cpp
// 经典写法
for (FActorIterator It(World); It; ++It) { AActor* Actor = *It; }

// UE5 推荐
for (AActor* Actor : TActorRange<AActor>(World)) { }
```

两者底层是同一个迭代器，性能完全一样。`TActorRange` 只是暴露了 `begin()` / `end()`，
能吃范围 for，**不会写错 `++It`**。

模板参数决定返回类型，还自带类型过滤：

```cpp
for (AMy_CheckPoint* CP : TActorRange<AMy_CheckPoint>(World))   // 不用 Cast
```

三个特性：

- 默认跳过待销毁的 Actor（`PendingKill`）
- 只遍历**已加载**的 Level
- **循环里不能 Spawn / Destroy**，迭代器会失效

不能用的写法：

```cpp
for (AActor* Actor : World->GetCurrentLevel()->Actors)   // 只拿 Persistent Level，Streaming 全漏
```

### 108.8 踩坑清单

| 坑 | 表现 | 原因 |
|---|---|---|
| `UPROPERTY(SaveGame)` 忘标 | 读回来是默认值 | 不报错、不崩、不警告 |
| 用显示名查 `SavedMaps` | 存了 0 个 Actor | 数组里存的是资产名 |
| `ArIsSaveGame` 只在写的时候设 | 读出来全是垃圾 | 两遍都要设 |
| 拿到 `SavedMap` 指针后 `Add` | 数据写丢或崩 | `TArray::Add` 扩容导致指针失效 |
| `Actor->GetFName()` 对 Spawn 的 Actor | 读档对不上 | 运行时生成的名字带随机后缀 |
| `LoadWorldState` 在 `PossessedBy` 里重复调用 | Checkpoint 被反复重置 | 需要幂等 guard |

**`LoadWorldState` 的 guard 要放在 GameMode 上，不是 Character 上。**
`PossessedBy` 在服务器上每个玩家都触发一次，Character 的成员挡不住第二个玩家——
第二个玩家 Possess 时会把第一个玩家刚踩亮、还没存盘的 Checkpoint 回滚。
GameMode 每关一个实例，正好对应「世界状态每关读一次」。

### 108.9 一句话总结

> **书签记录「我要去哪」，记录记录「我此刻在哪」。**
> 书签只有 `PlayerDied` 一个消费者，记录只有 `LoadWorldState` 一个消费者，
> 两者本来不该耦合，合并进一个函数纯粹是为了省一次读盘写盘。

## 一百零九、高亮解耦：让一个判断只回答一个问题（★）

今天两件事。一件小：消掉读档时刷屏的 Mobility 警告。一件大：把「高亮」从「敌人」身上拆下来。

后者改完才想明白：教程那份 `CursorTrace` 之所以绕，不是因为它想得周全，是因为它的接口少回答了一个问题，只好拿状态枚举去补。

### 109.1 Mobility 警告不是 bug，是证据

PIE 读档时日志刷黄字：

```
Mobility of ...My_BP_CheckPoint_C_1 : CollisionCapsule has to be 'Movable' if you'd like to move.
```

这条警告本身说明 `LoadWorldState` 已经按 `ActorName` 匹配上了存档点，并且执行到了 `SetActorTransform` —— **世界存档的链路是通的**，只是位置写不进去。

原因：`AMy_CheckPoint` 继承 `APlayerStart`，根组件 `CollisionCapsule` 由 `ANavigationObjectBase` 建成 Static 移动性。Static 组件调 `SetActorTransform` 会打警告然后放弃。

| 方案 | 做法 | 代价 |
|---|---|---|
| A（采用） | `ShouldLoadTransform()` 返回 `false` | 放弃「以后做可搬动营地」这条路 |
| B | 胶囊 `SetMobility(Movable)` | 蓝图组件面板还得手动改一次，C++ 改 CDO 盖不住 BP 里存的值 |

选 A 的真正理由不是省事，是**返回值要和实现意图一致**：存档点是关卡手摆的，位置永远不变，`return true` 等于在声明「我要恢复位置」，和实现自相矛盾。留着这种矛盾，以后做可搬动营地时你会以为这段是好的。

### 109.2 高亮是两段式，C++ 只负责打标记

`SetRenderCustomDepth(true)` 不会画出任何东西。它做的是让这个组件参与引擎**额外多渲染的那一遍**，结果写进一张全屏的 `CustomDepth-Stencil` 缓冲。

| 段 | 在哪 | 干什么 |
|---|---|---|
| ① 标记 | C++ / 渲染管线 | `SetRenderCustomDepth(true)` 让组件进缓冲；`SetCustomDepthStencilValue(250)` 写 stencil 值 |
| ② 上色 | 后处理材质 `PP_Highlight` | 采样 stencil，和相邻像素比对，值不同就是边缘 → 涂色 |

用 stencil 而不是只用深度，是因为深度只能表达远近，stencil 多一个字节就能编码**类别**。250 / 251 / 252 三个宏的意义就在这：一套材质出三种颜色。

**所以「高亮不亮」由三件事共同决定**：组件有没有进缓冲、stencil 值是多少、材质里有没有这个值的分支。少一个都不亮，而且都不会报错。

### 109.3 教程为什么绕：一个接口干了两种分类

教程的 `CursorTrace` 里有三层复杂度：

1. 接口函数是 `UFUNCTION(BlueprintNativeEvent)`，不能直接调，必须 `IHighlightInterface::Execute_HighlightActor(Actor)`，调用前还要 `Implements<>()` 验一遍 —— 这就是那两个 static 辅助函数的由来
2. 状态只能存 `TObjectPtr<AActor>`（接口指针不能当 UPROPERTY），拿到 Actor 后每次都要重新判断类型
3. **`IHighlightInterface` 同时被敌人和存档点实现**，所以 `ThisActor` 只能回答「指着某个能高亮的东西」，回答不了「是不是敌人」

第 3 点是根因。为了补回这个信息，教程只好加：

```cpp
enum class ETargetingStatus : uint8
{
    TargetingEnemy,      // 是敌人 → 能攻击
    TargetingNonEnemy,   // 能高亮但不是敌人 → 只能走过去
    NotTargeting         // 什么都没指着
};
```

然后每次按键再跑一次 `ThisActor->Implements<UEnemyInterface>()` 去填它。

**这个枚举的存在本身就是接口设计缺陷的证据。** 而且它在 `AbilityInputTagHeld` 里只用到两个值 —— `TargetingNonEnemy` 和 `NotTargeting` 走同一个分支，三态实际是两态。

### 109.4 拆成两个接口，让 Cast 本身成为分类器

| 接口 | 回答什么 | 谁实现 |
|---|---|---|
| `IMy_HighlightInterface` | 要不要描边 | 敌人、存档点、传送门 |
| `IMy_Enemy_Interface` | 能不能被技能锁定 / 要不要藏光标 | 只有敌人 |

于是教程要额外算一遍的东西，在这里是 `Cast` 的返回值本身：

| 教程的枚举 | 我的等价判断 |
|---|---|
| `TargetingEnemy` | `ThisActor != nullptr` |
| `TargetingNonEnemy` | `ThisActor == nullptr && ThisHighlightActor != nullptr` |
| `NotTargeting` | 两个都 `nullptr` |

三种情况全部可推导，一个都不用存。**信息一旦编码在指针里，就不该再复制一份到枚举里** —— 两份状态只要有一次不同步，就是 bug。

控制器里就成了两次独立 Cast：

```cpp
AActor* HitActor = CursorHit.bBlockingHit ? CursorHit.GetActor() : nullptr;
UpdateHighlight(Cast<IMy_HighlightInterface>(HitActor));   // 只管描边
ThisActor = Cast<IMy_Enemy_Interface>(HitActor);           // 只管光标 / 技能
```

### 109.5 唯一需要记住的状态：上一次亮的是谁

`ThisHighlightActor` 是唯一推导不出来的信息，必须存。逻辑只有三行：

```cpp
if (NewActor == ThisHighlightActor) return;          // 没变，一个渲染指令都不发
if (ThisHighlightActor) ThisHighlightActor->UnHighlightActor();
if (NewActor) NewActor->HighlightActor();
ThisHighlightActor = NewActor;
```

教程的 `LastActor` 因此被删掉 —— 它存在的唯一用途就是给高亮记「上一个是谁」，这件事搬到 `ThisHighlightActor` 之后就是纯冗余。

**一个变量如果它的值可以从别处推导出来，它就不该存在。**

### 109.6 唯一一处行为变化：射线打空不再保留旧值

旧代码：

```cpp
else if (CursorHit.bBlockingHit)   // 打空整段不执行，ThisActor 保留上一帧的值
```

新代码：

```cpp
AActor* HitActor = CursorHit.bBlockingHit ? CursorHit.GetActor() : nullptr;
ThisActor = Cast<IMy_Enemy_Interface>(HitActor);   // 打空就置空
```

影响场景：鼠标从敌人移到地图外（射线打空）→ 按左键。

| | 结果 |
|---|---|
| 旧 | `bTargeting` 残留为 true → 攻击 |
| 新 | `bTargeting = false` → 走路 |

新的是对的，但这是**行为变化**，不是等价重写。只在「射线打空」时有差别，俯视角基本打得到地面，所以平时感觉不到。

### 109.7 踩坑清单

| 坑 | 表现 | 原因 |
|---|---|---|
| 只删接口函数、没改实现类 | `HighlightActor 不是任何基类的成员` | `override` 找不到对应基类虚函数，两步必须同批 |
| 以为纯虚函数能在蓝图里重写 | 蓝图里找不到事件 | 不加 `UFUNCTION` 就不暴露给蓝图 |
| 传送门继承父类的高亮实现 | 走过一次后永远不亮 | 父类是 `if (!bReached)`，传送门的 `bReached` 是「走过一次」不是「用完了」 |
| 材质里没有对应 stencil 分支 | 怎么都不亮，不报错 | 252 可能从来没生效过，先查材质再查代码 |
| `Edit` 工具吃掉文件开头的 BOM | 编码约定被破坏 | 改完用 python 数字节检查，缺了就补 |

### 109.8 一句话总结

> **一个判断只回答一个问题。**
> 分类交给 `Cast`，状态只留推导不出来的那一份，剩下的全是冗余。
> 教程那套不是更严谨，是接口少了半个问题，只好用枚举补上。

## 一百一十、点击走到指定位置：MoveToLocation（★）

### 110.1 目标

点一个可交互物体，人物走向**物体指定的落脚点**，而不是鼠标射线打中的那个表面点。

3A 里都这么做：存档点是块大石头，射线打中的点在石头顶上或侧面，寻路过去人会卡在模型边缘。给一个明确的落脚点，走位就干净了。

判断做没做对的标准只有一条：**点存档点，人停在石头前面，不是贴着石头，也不是站到石头上面。**

### 110.2 落脚点信息放在哪：只能通过接口问

控制器不能 `Cast<AMy_CheckPoint>` —— 那样以后加宝箱、加 NPC，控制器又得回去改，等于退回拆接口之前的状态。

所以问题变成「往哪个接口里塞」。两个候选：

- 塞进 `IMy_HighlightInterface`（实际选的）
- 新开一个 `IMy_InteractInterface`

选前者的理由：落脚点**没有独立存在的场景**。玩家看不见、点不到的东西，给它落脚点毫无意义 —— 它的前提就是「这东西可高亮、可点」。所以它不是第三个维度，是可高亮物体的一个**可选参数**。

一旦真出现「能点但不该高亮」的东西，把接口改名成 `IMy_InteractInterface` 就行。现在改是提前设计。

### 110.3 教程用 void，我用 bool

```cpp
// 教程
UFUNCTION(BlueprintNativeEvent)
void SetMoveToLocation(FVector& OutDestination);

// 我的
virtual bool GetMoveToLocation(FVector& OutLocation) { return false; }
```

差在「怎么表达我不需要」。

教程的 `void` 没有返回值，意味着**每个实现 HighlightInterface 的类都必须给出落脚点**，没有「我不在乎」这个选项。它靠调用方先 `Implements<UHighlightInterface>()` 再 `Execute_` 反射调用，把「有没有实现接口」当成「需不需要落脚点」的答案 —— 但这是两件事：实现了接口 ≠ 有落脚点。

`bool` 让「不需要」成为默认值。纯虚的话，敌人就得写一个空的 `return false`，那是噪音；给默认实现之后，「需要」才 override。

顺带一个副作用：`bool` 版本能区分「我没意见」和「我的落脚点在世界原点」，`void` 版本不能。

### 110.4 组件：USceneComponent vs UArrowComponent

两者都是「场景里一个点」，区别只在编辑器体验：

| | 教程 `USceneComponent` | 我的 `UArrowComponent` |
|---|---|---|
| 本质 | 纯变换，无渲染无碰撞 | `UPrimitiveComponent` 子类，带 SceneProxy |
| 编辑器里 | 看不见，只能在组件树选中后拖 gizmo | 一直画箭头，位置朝向一眼可见 |
| 默认位置 | 原点 (0,0,0) | 原点 (0,0,0) |
| 运行时开销 | 零 | 组件注册，但箭头只在编辑器视口绘制 |

一开始箭头默认给了 `(150,0,0)`（正前方），后来改回 `(0,0,0)` 和教程一致 —— 因为「默认值」和「实际该站哪」是两件事，默认值给个猜测值，反而会让人忘了挪。

取位置那行两边一模一样：

```cpp
OutLocation = MoveToComponent->GetComponentLocation();
```

**核心逻辑没有差别，差别只在你怎么在编辑器里看见它。**

### 110.5 调用必须在寻路之前

```cpp
if (FollowTime <= ShortPressThreshold && ControlledPawn)
{
    if (ThisHighlightActor)
    {
        FVector MoveToLocation;
        if (ThisHighlightActor->GetMoveToLocation(MoveToLocation))
            CachedDestination = MoveToLocation;
    }

    // 之后才寻路
    UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawn->GetActorLocation(), CachedDestination);
}
```

`CachedDestination` 是 `AbilityInputTagHeld` 期间每帧从 `CursorHit.Location` 攒出来的。落脚点必须在**寻路开始之前**写进去，晚一行路径就已经按射线点算完了。

没有落脚点（返回 false）就什么都不做，`CachedDestination` 保持射线命中点 —— **旧行为一行没变**。

### 110.6 踩坑：箭头不在 NavMesh 上，人不动且不报错

`FindPathToLocationSynchronously` 返回的 `PathPoints` 为空时，`if (PathPoints.Num() > 0)` 不成立，`bAutoRunning` 不会置 true —— 表现是「点了没反应」，日志干净。

三种原因，症状完全一样：

- 箭头悬空或埋在地下（不在 NavMesh 上）
- 箭头在 NavMesh 边缘外（寻路找不到投影点）
- 箭头位置被 `CheckpointMesh` 的碰撞包住

排查顺序：先开 `Show Navigation` 看箭头有没有落在绿色面上，再看碰撞。

### 110.7 一个没改的行为差异

教程用 `if (可高亮) { 问落脚点 } else if (!Block_InputPressed) { 放点击特效 }`，所以点存档点**不放点击特效**。

这里的特效判断是独立的 `if`（`My_Aura_Controller.cpp:355`），点存档点也会放一次。

先保持现状：3A 里点存档点通常是专属音效 / 光圈，而不是通用点击特效，以后换成存档点自己的表现更合理。

### 110.8 一句话总结

> **控制器只负责「鼠标指着谁」，不负责「该站哪」。**
> 该站哪由物体自己回答，接口允许它说「我不知道」—— 这就是 `bool` 相对 `void` 的全部价值。
> 落脚点绑在场景组件上，位置对不对是关卡问题，不是代码问题。

---

## 第一百一十一章 宝箱：世界存档的第二类消费者

### 111.1 目标不是「加个箱子」

宝箱在技术上是存档点的复制品：一个 `UPROPERTY(SaveGame)` 的 `bool`，加一个接口实现，半小时能写完。**它值钱的地方不在技术，在证明力。**

存档点只有一个 `bReached`，看不出这套存档机制是通用的还是为存档点量身定制的。加上宝箱，就有了两类完全不同的物体共用同一套 `IMy_SaveInterface`，演示时能说：

> 「这个箱子我开过了，退出重进，它还是开的，里面的东西不会刷新。」

这句话比「我实现了 SaveGame 序列化」有说服力，因为**它是可见的**。面试官不需要懂 GAS 也能验证。

设计上刻意和存档点**同构**：

| | 存档点 | 宝箱 |
|---|---|---|
| 存什么 | `bReached` | `bOpened` |
| 触发 | Sphere 重叠 | Sphere 重叠 |
| 读档表现 | 点亮 + 换材质 | 盖子转开 |
| 存的角度 / 位置 | 不存 | 不存 |

**「开没开」存磁盘，「转到多少度」由它推导。** 这一条是整个类的设计底线 —— 一旦想存角度，就会带来复制不同步、读档播动画、网络抖动一堆问题，而玩家根本看不出区别。

### 111.2 为什么不继承 `AMy_CheckPoint`

`AMy_CheckPoint` 的父类是 `APlayerStart`，这样存档点本身就是合法出生点，不用另外摆一个 `PlayerStart` 跟它对位。

宝箱不能这么干。`ChoosePlayerStart` 遍历的是**所有** `APlayerStart`，继承过来之后箱子也会进候选池 —— 表现是「玩家在箱子里出生」。

所以宝箱直接继承 `AActor`：

```cpp
class AURA_API AMy_Chest : public AActor,
                           public IMy_SaveInterface,
                           public IMy_HighlightInterface
```

接口是横向能力，继承是纵向身份。**「能被存档」不该要求「是个出生点」。**

### 111.3 组件结构：为什么要一个空根

```
Root (USceneComponent)          ← 空根，只提供坐标系
 ├─ ChestMesh (箱体，实体碰撞)
 ├─ LidMesh   (顶盖，无碰撞)
 └─ Sphere    (触发区)
```

两个决定各有原因：

**为什么用空根，而不是让 `ChestMesh` 当根**
盖子如果挂在箱体下面，会**继承箱体的缩放**。素材的 mesh 如果在蓝图里调过 Scale，盖子会跟着变形。平级就没这个问题。

**为什么盖子不参与碰撞**
挡人的活交给箱体。盖子只是个装饰，给它碰撞只会让玩家撞到半空中的板子。

### 111.4 `FRotator` 的 `+` 不是旋转复合

这是这一章最容易记错的一条。

`FRotator(Pitch, Yaw, Roll)` 的三个分量对应的轴是：

```
Pitch → 绕 Y 轴
Yaw   → 绕 Z 轴
Roll  → 绕 X 轴
```

**名字的顺序和 X/Y/Z 是错开的。** 名字来自飞行器语义（Pitch 抬头、Yaw 转头、Roll 侧翻），但填进 `FRotator` 时位置不对应。

盖子上翻是绕「左右方向的轴」转，也就是绕 X → **要填第三个分量 Roll**。填第一个（Pitch）会变成绕 Y 转，表现是盖子像翻书一样左右翻。

更麻烦的是**复合旋转**：

```cpp
// 错：三个分量各自相加
LidClosedRotation + LidOpenRotation

// 对：在关盖朝向的局部空间里再转
const FQuat ClosedQuat = LidClosedRotation.Quaternion();
const FQuat OpenQuat = ClosedQuat * LidOpenRotation.Quaternion();
FQuat::Slerp(ClosedQuat, OpenQuat, Alpha).Rotator();
```

`FRotator` 的 `operator+` 是**数字相加**，不是旋转叠加。欧拉角相加的结果依赖合成顺序（UE 是 Roll → Pitch → Yaw），合成出来的轴和「绕自己的铰链轴翻」根本不是一回事。

> **「绕着某个东西转」这件事，只有四元数能表达。**
> `FRotator` 适合填参数、适合显示，不适合做数学运算。
> 非要用 FRotator 的话，正确写法是 `UKismetMathLibrary::ComposeRotators(A, B)` —— 它内部也是转四元数。

用 `Slerp` 而不是 `FMath::Lerp`：后者是三个角度各自线性插值，大角度时中间路径会「绕远路」，90° 看不太出来，180° 就会翻跟头。

### 111.5 动画走 Multicast，不走 OnRep

开箱动画有三个可能的触发点，职责必须分清：

| 入口 | 时机 | 做什么 |
|---|---|---|
| `Multicast_PlayLidAnimation` | 服务器开箱，所有端 | `PlayFromStart()` |
| `OnRep_bOpened` | 客户端收到状态变化 | `SetLidInstant()`，**不播** |
| `LoadActor` | 读档，只有服务器 | `SetLidInstant()`，**不播** |

**如果在 `OnRep` 里播动画，读档时客户端收到 `bOpened=true` 会触发一次，表现是进门看到所有开过的箱子集体弹一下。**

所以：`Multicast` 是「表现层事件」，`OnRep` 是「状态同步」。**表现只由事件驱动，状态只由同步驱动。**

已知瑕疵（注释里标了）：联机时属性复制先于 RPC，客户端会先跳到开、再播一遍。单机没有复制，不会出现。等做联机优化时再处理。

### 111.6 初始化顺序：`PostInitializeComponents` 早于 Possess 早于 BeginPlay

`180°` 那个 bug 的根源，是这三者的顺序：

```
Actor Spawn
  → PostInitializeComponents    ← 组件初始化完，蓝图 Transform 已应用
  → 玩家 Login → RestartPlayer → Possess → PossessedBy
      → LoadWorldState → Serialize(数据) → LoadActor(表现)
  → World BeginPlay             ← 关卡 Actor 的 BeginPlay
```

**`BeginPlay` 是最后一个。** 而 `PossessedBy` 早于它。

原来的写法把 `LidClosedRotation = LidMesh->GetRelativeRotation()` 放在 `BeginPlay`，于是：

```
1. LoadActor 执行 → LidClosedRotation 还是默认 0 → 盖子转到 90
2. BeginPlay 执行 → 读到 90，当成「关盖基准」
3. SetLidInstant → 90 + 90 = 180
```

**一次污染，永久生效**，而且不会累积到 270（`LidClosedRotation` 只赋值一次，之后是不动点）。

修复不是「在 `LoadActor` 里加判断跳过」，而是**把赋值挪到正确的位置**：

```cpp
void AMy_Chest::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	LidClosedRotation = LidMesh->GetRelativeRotation();   // 此刻还没人动过
	bVisualInitialized = true;
}
```

挪完之后 `LoadActor` 就能正常干活了 —— 这才是接口语义该有的样子。

> **判断法则：任何「在 `BeginPlay` 里读初始值、又在别的回调里用它」的代码，都要问一句「那个回调会不会比 BeginPlay 更早」。**
> 这类 bug 的特征是「第一次正常，重进就错」，看到这个模式就该怀疑初始化顺序。

顺带记一下走过的弯路：一开始判断是 `OnRep` 早于 `BeginPlay`（联机场景确实如此），但**单机没有网络复制，`OnRep` 根本不会被调用** —— 真正早的是 `LoadWorldState`。同一个「时序」结论，两个完全不同的发起者。

### 111.7 新档为什么不会出问题

`LoadWorldState` 开头有一行：

```cpp
if (SaveGame->bFirstTimeLoadIn) return;
```

新档走这个 `return`，**`LoadActor` 一次都不会被调用**，所以那个「先表现、再读基准」的错误路径压根不存在。

只有「读档 + 已经开过」这个组合才会踩到 —— 正好是最容易漏测的那条路径。

### 111.8 顺手修掉的一个配置坑

读档跳错地图，根因不在跳图逻辑，在 `Maps` 的**存放位置**：

```
My_BP_LoadScreenGameMode（子类）   ← 配了 2 条
MY_BP_AuraGameMode（父类）         ← 0 条
```

而 `SaveWorldState` 是在**游戏内**跑的（父类），`GetMapNameFromMapAssetName` 拿 0 条的 `Maps` 查不到 → `MapName` 写成空字符串 → UI 空白 + 读档回落 `DefaultMap`。

**两个症状，同一个原因。** 修法是把配置放父类、子类继承。

更根本的判断：**`Maps` / `DefaultMap` / `DefaultPlayerStartTag` 是全局配置，不该放 GameMode。** GameMode 跟着关卡走，而且每个 GameMode 蓝图各存一份。正确位置是 GameInstance / DeveloperSettings / PrimaryDataAsset。

当前靠「配父类 + 子类继承」维持正确，风险是新增一个不继承的 GameMode 时复发。低成本加固：`TravelToMap` 里 `Maps` 查不到时用 `Slot->MapAssetName` 直接 `OpenLevel`，把「功能错误」降级成「显示瑕疵」。

### 111.9 踩坑清单

1. **`FRotator` 的 `+` 是分量相加**，不是旋转复合。盖子上翻是 Roll（第三个分量），不是 Pitch。
2. **根组件必须标 `UPROPERTY` 并存成成员**。用局部变量 `USceneComponent* Root = CreateDefaultSubobject(...)` 创建，蓝图里选中它 Details 面板是空的，连 Scale 都改不了。
3. **`OnRep` / `LoadActor` 可能早于 `BeginPlay`**。初始化值要放在 `PostInitializeComponents`。
4. **`bReplicates = true` 是 `ReplicatedUsing` 生效的前提**，漏了不报错，表现是「主机看到开了，客户端没开」。
5. **`SetRelativeRotation` 对 Static 移动性的组件无效**，只打一条警告。`UStaticMeshComponent` 默认 Static，改过 Transform 后 UE 会自动转 Movable。
6. **缩放要改根组件，不要改子组件**。改父级 = 整棵子树等比缩放；改子级 = 只有它自己变，其他组件的 Location 不动，立刻错位。
7. **蓝图默认值不会覆盖已摆进关卡的实例**。改完蓝图要重新拖，或者手动改实例。

### 111.10 一句话总结

> **存「状态」，不存「表现」。**
> `bOpened` 进磁盘，盖子的角度从它推导 —— 表现层永远可以重算，状态层只能有一份。
> 初始化顺序不是细节，是正确性的一部分：**值在哪个函数里读，决定了它在哪个函数里可用。**



---

# 第 112 章：联机存档的三个坑

## 112.1 客户端碰箱子，动画被谁掐掉了

第一次联机测试，客户端碰箱子，箱子确实开了，但**没有开盖动画**，盖子直接弹到 90°。

单机没这个问题，联机才出现。原因不在 Timeline，在**两条通道的到达顺序**。

服务端开箱那一帧做了两件事：

```cpp
bOpened = true;                 // 属性
Multicast_PlayLidAnimation();   // RPC
```

属性复制和 RPC 走的是**同一个 ActorChannel**，属性先写、RPC 后写。客户端解析时也是先处理属性、再处理 RPC。所以客户端**一定**先收到 `OnRep_bOpened`，再收到 `Multicast`。

而 `OnRep_bOpened` 里调了 `SetLidInstant()`：

```cpp
void AMy_Chest::SetLidInstant()
{
    LidTimeline->Stop();     // ← 这里
    LidMesh->SetRelativeRotation(...);
}
```

`Stop()` 把 Timeline 停了。等 `Multicast` 姗姗来迟、准备 `PlayFromStart()` 的时候，Timeline 已经是停的状态，动画播不出来。

### 修法：用时间窗区分两种来源

`OnRep_bOpened` 会被两种情况触发：

1. **进关卡时的初始复制**（读档 / 中途加入）：服务端把 `bOpened` 的当前值一次性发过来，这时没有 `Multicast`，需要自己摆终态；
2. **游戏内开箱**：服务端改值 + 发 `Multicast`，动画交给 `Multicast`。

`OnRep` 本身不带上下文，它只知道「值变了」，不知道「为什么变」。所以只能靠时间猜：

```cpp
if (GetWorld()->GetTimeSeconds() - BeginPlayTime < 1.f)
{
    SetLidInstant();   // 初始复制
}
// 超过 1 秒：游戏内开箱，交给 Multicast，这里不动
```

`BeginPlayTime` 在 `BeginPlay` 里记。初始复制一定落在 `BeginPlay` 之后几百毫秒内（客户端加载完地图才开始收网络数据），而玩家走到箱子边上至少几秒。1 秒是安全边界。

### 关键认知

**`OnRep` 是「状态同步」的回调，不是「动作」的回调。**

它不关心是谁碰了箱子、为什么 `bOpened` 变成 true，它只关心「这个值从服务端飘过来了」。所以任何依赖「动作语义」的表现（比如播动画），都不该放在 `OnRep` 里 —— 该放在 RPC 里。

## 112.2 客户端碰存档点，为什么出生点不更新

现象：客户端碰存档点，存档点亮了，但退出重进，两个角色都不在这个点出生。主机碰同一个点，出生点就更新。

原因是 `SaveProgress_Implementation` 里那两行：

```cpp
if (!HasAuthority()) return;
if (!IsLocallyControlled()) return;   // ★
```

`IsLocallyControlled()` 问的是「这个 Pawn 是不是本地玩家控制的」。在服务器上：

- 主机的 Pawn → 本地控制 → `true` → 往下走，写 `PlayerStartTag`；
- 客户端的 Pawn → 远程控制 → `false` → 直接 return。

所以客户端碰存档点，**世界状态（`bReached`）存了，玩家进度（`PlayerStartTag`）没存**。

这个检查是**故意**的：存档里只有一份玩家进度，如果客户端也能写，它就会把主机的等级、属性、出生点覆盖掉。联机时两个人共享一份存档，权限必须收在主机手里。

## 112.3 世界状态和玩家进度是两条线

之前一直没意识到，`bFirstTimeLoadIn` 被当成了两个开关用：

- `LoadProgress` 用它判断「新档还是读档」；
- `LoadWorldState` 也用它判断「要不要加载世界状态」。

单机时没问题，因为「踩存档点」和「写属性」是同一个人、同一个动作。

联机时这两件事分家了：客户端能改世界状态，但不能写玩家进度。于是出现「世界状态存了，但读档时被 `bFirstTimeLoadIn` 挡住」的怪现象。

修法是把 `LoadWorldState` 的门槛换掉：

```cpp
// 原来
if (SaveGame->bFirstTimeLoadIn) return;

// 改成
if (SaveGame->SavedMaps.IsEmpty()) return;
```

- 新档第一次进图，`SavedMaps` 空 → 不加载；
- 开过任何一个箱子 / 踩过任何一个存档点 → `SavedMaps` 非空 → 加载。

`bFirstTimeLoadIn` 回到本职，只管 `LoadProgress`。

### 两条线的分工

| | 玩家进度 | 世界状态 |
|---|---|---|
| 存什么 | 等级、XP、属性、技能、出生点 | 每张地图里 `IMy_SaveInterface` 的 `SaveGame` 字段 |
| 谁写 | 只有主机 | 服务器（客户端碰也算） |
| 何时写 | 主机踩存档点 | 碰箱子 / 存档点 / 传送门，当场落盘 |
| 何时读 | `PossessedBy → LoadProgress` | `PossessedBy → LoadWorldState` |
| 门槛 | `bFirstTimeLoadIn` | `SavedMaps.IsEmpty()` |

### 已知副作用

开箱但不踩存档点就退出，重进时箱子开着，但等级回到 1 级 —— 两条线的节奏不一致。

要消掉，可以在 `AMy_Chest::OnSphereOverlap` 里，`SaveWorldState` 之后顺便让主机玩家存一次进度。暂时没做，先看实际体验。

## 112.4 存档点为什么只能踩一次

`HandleGlowEffects` 里原来有一行：

```cpp
Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
```

点亮之后把球体碰撞关掉，避免站着不动反复触发存档。

单机没问题。联机出问题：**客户端先点亮，服务端的球体也关了，主机再走过去根本触发不了 `OnSphereOverlap`** —— 出生点永远停在旧位置。

修法是「用状态判断」代替「物理关闭」：

```cpp
void AMy_CheckPoint::OnSphereOverlap(...)
{
    ...
    if (!HasAuthority()) return;

    /* 已经点亮过：世界状态不用再写，但主机玩家重新踩一次仍要更新出生点 */
    if (bReached)
    {
        IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);
        return;
    }

    bReached = true;
    MyGameMode->SaveWorldState(GetWorld());
    IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);
    HandleGlowEffects();
}
```

`HandleGlowEffects` 里的 `SetCollisionEnabled(NoCollision)` 删掉。

这样存档点就变成 3A 游戏里那种「可以反复坐的篝火」：

- 第一次踩：点亮 + 写世界状态 + 写出生点；
- 之后再踩：不重复点亮、不重复写世界状态，只更新出生点。

## 112.5 踩坑清单

1. **属性复制先于 RPC**。同一个 ActorChannel 里，属性先写、RPC 后写，客户端解析顺序固定。依赖「动作语义」的表现要放 RPC，不要放 `OnRep`。
2. **`OnRep` 没有上下文**。它只报「值变了」，不报「为什么变」。要区分来源只能靠时间窗或额外标记。
3. **`IsLocallyControlled()` 在服务器上对客户端 Pawn 是 false**。这是 `SaveProgress` 挡住客户端的真正原因，不是 `HasAuthority`。
4. **一个变量不要当两个开关用**。`bFirstTimeLoadIn` 同时管「属性」和「世界状态」，单机看不出来，联机立刻暴露。
5. **关碰撞 = 永久失效**。用「状态判断」代替「物理关闭」，否则别人踩过之后你就再也碰不到它了。
6. **`OpenLevelBySoftObjectPtr` 在 Listen Server 上会踢掉客户端**。它内部走 `ServerTravel`，`bAbsolute` 默认 true，发给客户端的是不带 Host 的裸路径。联机切图要用 `ServerTravel(?listen)` + `ClientTravel(TRAVEL_Relative)`。

## 112.6 一句话总结

> **联机存档的本质是「谁有权写」。**
> 世界状态谁碰都算，因为它不涉及玩家身份；玩家进度只有主机能写，因为它会覆盖别人。
> 这两条线一旦共用一个开关，单机看不出问题，联机一定翻车。

---

# 113. 表现层收尾：宝箱描边与存档提示

## 113.1 宝箱描边只有下半截

现象：鼠标扫过宝箱，只有箱体变白，顶盖不亮。

原因是 `ChestMesh` 和 `LidMesh` 是两个**平级的 `UStaticMeshComponent`**，
`SetCustomDepthStencilValue` 是**每个组件各存一份**的，不会因为挂在同一个根下面
就共享。`LidMesh` 的 stencil 一直是默认的 0，后处理材质匹配不上 `252` 分支。

```cpp
LidMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
LidMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_TAN);   // ← 漏了这行
```

同时 `HighlightActor` / `UnHighlightActor` 也要各开各的：

```cpp
ChestMesh->SetRenderCustomDepth(true);
LidMesh->SetRenderCustomDepth(true);
```

**stencil 是编号，`SetRenderCustomDepth` 才是开关**，两个都得有。

## 113.2 开箱瞬间的描边残留

开箱时鼠标通常还压在箱子上。控制器 `UpdateHighlight` 里有
`if (NewActor == ThisHighlightActor) return;` 的早退，射线命中的还是同一个 Actor，
所以 `HighlightActor` 不会被重新调用 —— 而它的逻辑是「`bOpened` 就不描边」，
本来能兜住，却没机会跑。结果箱子开了、盖子翻了，白边还挂着。

修法：`Multicast_PlayLidAnimation_Implementation` 开头加 `UnHighlightActor()`。
放 Multicast 是因为它在服务器和所有客户端都执行，两端都能清干净；
而读档不会调 Multicast，不会误清。

## 113.3 存档提示 UI 放哪：HUD，不是地图

直觉是「加到地图里」，但有两个问题：

1. 每张图都要摆一份，漏一张就没提示；
2. 地图里的东西切图就销毁，状态接不上。

**正确位置是 HUD。** HUD 由 GameMode 指定，每张图进来自动创建一份，
切图不用管；而且它是**每个 PlayerController 一份**，联机时主机和客户端各有一份，
互不干扰。

但如果是「用完即弃」的一次性提示，也可以让 widget 自己管生死：
创建 → 播动画 → `Delay` → `Remove from Parent`，不需要任何外部引用管理。
代价是连续触发会叠，需要全局唯一持有者（HUD）才能挡住。

## 113.4 Visibility 管两件事

| 编辑器显示 | 代码名 | 渲染 | 占布局 | 吃鼠标 |
|---|---|---|---|---|
| `Visible` | `Visible` | ✓ | ✓ | ✓ |
| `Hidden` | `Hidden` | ✗ | ✓ | ✗ |
| `Collapsed` | `Collapsed` | ✗ | ✗ | ✗ |
| `Not Hit-Testable (Self Only)` | `HitTestInvisible` | ✓ | ✓ | 自己不吃 |
| `Not Hit-Testable (Self & All Children)` | `SelfHitTestInvisible` | ✓ | ✓ | 全都不吃 |

`Hidden` 和 `Collapsed` 只差布局：前者留着原来的位置，后者当作不存在。
收起面板一律用 `Collapsed`。

**「吃鼠标」的机制**：Slate 从最上层往下做命中测试，谁先声明要就归谁。
一个全屏的 `Canvas Panel` 如果是 `Visible`，整块屏幕都归它 ——
哪怕它完全透明、上面什么都没有，底下所有点击都收不到。

所以 toast 必须设 `Not Hit-Testable`，否则踩完存档点想点地面走路，点不动。

> 命名是反的：`Self Only` 对应 `HitTestInvisible`，
> `Self & All Children` 对应 `SelfHitTestInvisible`。认编辑器文案，别记代码名。

## 113.5 Brush 不能拖场景材质

UMG 的 `FSlateBrush.Image` 只接受 **Texture** 或 **Material Domain = User Interface**
的材质。把场景材质（Domain = Surface）拖进去会弹红框警告，
点「是」会把那个材质的 Domain 改掉 —— 如果别处还在用它，那边就废了。

Border 根本不需要贴图：`Draw As = Rounded Box` + `Tint`（黑 + Alpha 0.6）
+ `Corner Radius` 就能出半透明圆角底，不依赖任何资产。

## 113.6 从右侧滑入的动画

两条轨道，同一条时间轴：

| 时间 | Translation X | Render Opacity |
|---|---|---|
| 0.00 | 420 | 0 |
| 0.30 | 0 | 1 |
| 1.80 | 0 | 1 |
| 2.20 | 0 | 0 |

`Translation X = 420` 是把它推到屏幕右边外面。0.30 那个关键帧设 `Cubic` 插值，
滑入才有减速感；线性滑动看起来像机械臂。

用 `Render Transform` 而不是 Canvas Slot 的 `Position`：前者只是绘制层位移，
不触发布局重算；后者每帧改都会让 Canvas 重新排版。

`Delay` 要比动画总时长**长一点**（动画 2.2 就 Delay 2.3），
否则最后一帧淡出会被 `Remove from Parent` 切掉。

## 113.7 多播委托：一个信号，两个订阅者

疑问：C++ 里已经 `Sphere->OnComponentBeginOverlap.AddDynamic(...)` 绑了存档逻辑，
蓝图里再加 `On Component Begin Overlap` 会不会重复？

不会。`OnComponentBeginOverlap` 是**多播委托**，天生支持多个订阅者：

```
球体被踩
├─→ 蓝图事件（PostInitializeComponents 阶段注册，先跑）→ 判断是谁踩的 → 弹 toast
└─→ C++ OnSphereOverlap（BeginPlay 注册，后跑）      → 存档逻辑
```

是「一个信号分发给两条处理线」，不是「同一个逻辑跑两遍」。

**一个真会出问题的点**：`bBindOverlapCallback` 如果被设成 false，
C++ 那份就不绑了，存档逻辑整个失效 —— 但蓝图事件照样跑、toast 照样弹。
表现是「提示弹了，但读档发现没存上」，很难查。这个勾保持 true。

## 113.8 为什么提示要用重叠事件，不用 CheckpointReached

`CheckpointReached` 是 C++ 在 `HandleGlowEffects` 里调的，而它前面有
`if (!HasAuthority()) return;` —— 跑在服务器上，**拿不到「是谁踩的」**。
结果就是客户端踩点，服务器也调，主机屏幕上冒出一个「已保存」。

重叠事件是**每个端各自本地触发**的，`Other Actor` 天然带着踩点的角色，
可以判断它是不是本地控制 —— 这是区分「主机本人」和「远程客户端玩家」唯一可靠的依据。

```text
On Component Begin Overlap
→ Switch Has Authority → Authority        // 挡掉客户端本地那份
→ Cast To Pawn → Is Locally Controlled → True   // 挡掉服务器上的远程玩家
→ Create Widget → Add to Viewport
```

| 端 | Authority | IsLocallyControlled | 结果 |
|---|---|---|---|
| 服务器，主机角色踩 | ✓ | ✓ | 弹 |
| 服务器，客户端角色踩 | ✓ | ✗ | 不弹 |
| 客户端，自己角色踩 | ✗ | — | 不弹 |

## 113.9 Details 面板搜索不认 Category

搜索框只匹配**属性名（变量名）**，不匹配 Category 名。过滤逻辑是：
逐个属性比对 → 不匹配就隐藏 → 某个 Category 下全被隐藏 → 整个 Category 也隐藏。

所以输入 `My_Checkpoint` 这种纯 Category 名，一个属性都对不上，结果是空的。

另外，组件指针（`TObjectPtr<UStaticMeshComponent>`）在面板里会展开成自己的子分类
（`Static Mesh` / `Replication` / `Advanced`），所以即使过滤生效了，
看到的也是一堆组件内部分类，不像「按目录列出的属性」。

**可行做法**：搜变量名里共有的词（`Checkpoint`、`Chest`），
或者滚到面板最底下 —— 自定义 Category 永远排在原生分类之后。

## 113.10 一句话总结

> **表现层的问题，一半出在「谁该拥有它」，一半出在「谁该触发它」。**
> 提示 UI 该归 HUD（跨地图存在、每个玩家一份），不该归地图；
> 触发该看重叠事件（每个端本地、知道是谁），不该看服务器上的广播事件。
> 想清楚这两件事，剩下的只是连线。

---

# 114. 村庄地图：地形、材质、导航

## 114.1 不要截别人的地形

素材包带的 demo 地图里有一整块 Landscape，直觉是「抠一块出来用」。不建议，原因三条：

1. **Landscape 是一个整体 Actor**，材质层、样条、高度数据是配套的。截一块之后材质层权重会整片错位。
2. **`Resize` 是裁边缘，不是取中间**。村庄不在正中间的话会被裁掉一半。
3. **省下的时间不值得**。新建一个小地形两分钟，截一个不出错的可能要半小时。

正确路线是「新建小的，把需要的东西搬进去」，不是「从大的里面抠」。前者是组装，后者是逆向工程。

**树木同理**：`InstancedFoliageActor` 把所有树存在一个组件里，靠变换矩阵区分，没有「复制一部分」这种操作。要就自己刷。

## 114.2 Landscape 的图层系统

一块地形可以同时有「草地、碎石、石板、农田」，靠刷不同 Layer 决定每一小块地表。

每个 `Xxx_LayerInfo` 是一个图层资源，存着：图层名、物理材质（决定脚步声、粒子）、调试色。真正的贴图在 Landscape Material 里，通过 `Landscape Layer Blend` 节点按名字接进来。

**图层名必须和材质里 `Layer Blend` 节点的名字完全一致**，否则刷不上。

操作：`Landscape` 模式 → `Paint` 标签 → 选 Target Layer → 刷。`Shift + 拖` 是擦除。

几个参数：

| 参数 | 作用 |
|---|---|
| `Brush Size` | 笔刷半径，`[` / `]` 调整 |
| `Brush Falloff` | 边缘衰减。`0` = 硬边（印章），`1` = 全衰减（雾） |
| `Tool Strength` | 力度，`Ctrl + [` / `]` 调整 |

**刷材质要刷两遍才盖得住** —— 图层是权重混合的，第一遍只是掺进去，第二遍才压过底色。

## 114.3 场景布置不需要艺术细胞，需要规则

新手摆场景最大的问题是「所有东西在同一高度、同一材质、同一亮度」，眼睛找不到信息。解决办法不是学画画，是套三条规则：

**① 围合** —— 村庄必须有边界（树、土坡、围墙）。玩家一看就知道范围到哪。

**② 中心** —— 一个广场 + 一个视觉焦点（篝火、水井、摊位）。视线有落点。

**③ 动线** —— 一条主路从村口通到广场，房子沿路排、门朝路。玩家不用想就知道往哪走。

做完这三条，画面就有了三层信息：

| 层次 | 靠什么区分 |
|---|---|
| 近景 | 石板路 vs 草地，材质对比 |
| 中景 | 门统一朝广场，形成向心感 |
| 远景 | 土坡 + 树，有围合 |

**眼睛能分出层次，画面就成立。** 这跟画功无关。

## 114.4 水池必须先挖坑

把水面 `Plane` 平贴在地面上，看起来像一块塑料布 —— 因为没有高度差。

正确做法：

```text
Erase 笔刷在水池位置往下挖 150~200
水面 Plane 的 Z 调到比地面低 100
```

水面边缘被地形挡住，才有「水嵌在地里」的感觉。

## 114.5 NavMesh 从碰撞体边缘缩进 AgentRadius

`AgentRadius` 默认 35。NavMesh 会从所有标记为 `Block` 的碰撞体边缘**往里缩 35**。

后果：

- 房子墙根有一条 35cm 宽的无 NavMesh 带，玩家点进去找不到多边形
- **两个 Block 碰撞体之间的净距必须大于 70**（2 × 35），否则 NavMesh 填不进去，通道消失

「看起来能过人、实际走不过去」基本都是这一条。

**存档点自己也是实体**：`CheckpointMesh` 设了 `QueryAndPhysics` + `Block`，它周围也会被缩进 35。贴着房子放就会把那条缝堵死。

## 114.6 屋顶也有 NavMesh，这是正常的

NavMesh 在**任何可站立的表面**生成 —— 屋顶、箱子顶、平台顶都会长出一块。它是独立岛，和地面不连通（没楼梯），玩家走不上去，不影响地面寻路。

但这个特性会造成一个诡异现象：

**点地面，点击特效跑到天上去了。**

## 114.7 点击特效的位置不是「你点的位置」

`My_Aura_Controller.cpp` 里：

```cpp
if (UNavigationPath* NavigationPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, Pawn->GetActorLocation(), CachedDestination))
{
    ...
    if (NavigationPath->PathPoints.Num() > 0)
    {
        CachedDestination = NavigationPath->PathPoints.Last();   // ← 被路径终点覆盖
    }
    bAutoRunning = true;
}
UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickedNiagaraSystem, CachedDestination);
```

`PathPoints.Last()` 是 **NavMesh 上的投影点**，不是你点的位置。

所以地面那块没有 NavMesh、而屋顶有的时候，投影会找到屋顶 → 特效在天上。

**顺带发现一个 bug**：这段代码只判断了「返回对象非 null」，没判断 `IsValid()`。`FindPathToLocationSynchronously` **即使路径失败也会返回非 null 对象**，只是 `PathPoints` 为空。于是路径失败时：Spline 被清空、`bAutoRunning = true`、Tick 里对着空 Spline 取方向 —— 表现就是「点了没反应」。

正确写法应该是：

```cpp
if (NavigationPath->IsValid() && NavigationPath->PathPoints.Num() > 1)
{
    ...
    bAutoRunning = true;
}
```

## 114.8 改了地形必须 Build Paths

NavMesh 是**静态数据**，`Runtime Generation` 默认是 `Static`。改了 Landscape 的高度、移动了 `NavMeshBoundsVolume`、挪了房子 —— **都不会自动更新**。

表现就是「看起来平了，但还是走不过去」：地形已经改了，NavMesh 还停在旧状态。

`Build` → `Build Paths`，或者控制台 `RebuildNavigation`。

## 114.9 排查导航问题的顺序

```text
① Build → Build Paths（90% 的问题到这就好了）
② 按 P 显示 NavMesh，看目标点脚下有没有绿色
   ├─ 没有 → 那块没有 NavMesh（坡度 / 体积没盖到 / 碰撞被吃掉）
   └─ 有   → 继续
③ 按 ' 切 Region 模式，看颜色是否一致
   ├─ 不同色 → 孤岛，找那条窄缝（< 70）
   └─ 同色   → 连通，问题在终点投影
④ 加日志打印 IsValid() / PathPoints.Num()
   ├─ Valid=0 → 路径失败，终点投影不到 NavMesh
   └─ Valid=1 Points=1 → 只找到起点，终点被丢弃
```

**绿色连续 ≠ 连通** —— 两块绿色被一条缝隔开就是两个岛，颜色一样、都亮着，但路径过不去。

## 114.10 遗留问题

村庄地图（`Content/MyMap/Village.umap`）目前**只能导航到下半部分，上半部分点不到**。

已排除：
- GameMode / PlayerStart / 角色来源都正常（地下城同配置可跑）
- `AgentMaxSlope` 已从 44.86 调到 55
- 上半部分有绿色覆盖

待查方向：
- 上半部分 NavMesh 是否被房子切碎成多个孤岛
- 是否有 cell 因坡度被剔除（放大看绿色面有没有小洞）
- 加日志确认 `PathPoints.Num()`

**对 demo 影响有限** —— 演示动线（村口 → 广场 → 传送门）在下半部分，不影响录制。

## 114.11 一句话总结

> **导航问题的本质是「可走面」和「连通性」两件事，但它们共用一个绿色。**
> 绿色只回答「这里能不能站」，不回答「能不能从 A 走到 B」。
> 缩进（AgentRadius）决定缝隙，坡度（Max Slope）决定断裂，静态数据（Build Paths）决定你看到的是不是真的。

---

# 第 115 章 村庄导航问题排查记录（未解决，已回退）

## 115.1 现象

村庄地图（`Content/MyMap/Village.umap`）自动寻路**只能走下半部分，上半部分点不到**。

- 编辑器里按 `P` 看到「一片绿」，以为 NavMesh 是完整的
- 进游戏点上半部分，角色不动，或者偶尔能走
- 地下城地图（StaticMesh 平面）完全正常
- **每次新建地图都这样** —— 新建一块平坦 Landscape，一样是下半部分能用、上半部分不行

## 115.2 第一版日志数据（15 次点击）

在 `My_Aura_Controller.cpp` 的 `FindPathToLocationSynchronously` 之后加日志，
打印 `Click`（点击点世界坐标）、`Pawn`、`IsValid()`、`PathPoints.Num()`。

结果：8 次成功 / 7 次失败。

| # | Click (X, Y, Z) | Valid | Points |
|---|---|---|---|
| 1 | (-1527.8, -1728.0, 93.0) | 1 | 5 |
| 2 | (-210.7, -1265.1, 93.0) | 0 | 0 |
| 3 | (-401.3, -1699.5, 93.0) | 0 | 0 |
| 4 | (-837.1, -12.5, 93.0) | 0 | 0 |
| 5 | (-1530.3, -554.0, 93.0) | 1 | 2 |
| 6 | (-1835.2, 411.6, 93.0) | 1 | 2 |
| 7 | (-789.5, 1452.8, 95.4) | 0 | 0 |
| 8 | (-543.5, 636.6, 93.0) | 1 | 3 |
| 9 | (-32.4, 271.4, 93.0) | 0 | 0 |
| 10 | (-367.3, -667.8, 93.0) | 0 | 0 |
| 11 | (868.4, 101.7, 93.0) | 0 | 0 |
| 12 | (-1636.5, 1112.9, 93.0) | 1 | 3 |
| 13 | (-1876.1, 899.0, 93.0) | 1 | 2 |
| 14 | (-2214.1, 1100.7, 93.0) | 1 | 2 |
| 15 | (-2194.3, 387.1, 93.0) | 1 | 8 |

## 115.3 从日志排除掉的

**不是点到屋顶**：`Click` 的 Z 几乎全是 `93.0`（一次 `95.4`），所有点击落在同一高度。

**不是角色不在 NavMesh 上**：#9~#12 角色站位几乎没动（`(-1270, 505)` 附近），
同一站位 3 败 1 成 → 成败只跟目标点有关，跟角色位置无关。

**不是 `bAutoRunning` 的 bug**：`Valid=1` 的 8 次 `Points` 都是 2~8，路径完整。

**空间分布**：成功点 7/8 在 `X < -1500` 一侧；失败点 6/7 在 `X > -850` 一侧。
唯一破例：`(-543.5, 636.6)` 成功。

## 115.4 一个关键认知：那个「绿」是草地

在编辑器里一直以为「全是绿的 = NavMesh 铺满了」。实际上：

- `NavMeshBoundsVolume` 按 `P` 后是**半透明绿色叠加**
- 村庄的草地本身是**亮绿色** → 绿叠绿，肉眼分不出边界
- 地下城地面是**深色石头** → 绿叠上去一眼就能看见

**所以「村庄一直显示全绿」是错觉，是草地。** 勾选 `RecastNavMesh` 的 debug
选项后出现**黑色多边形边界线**，才看见真实的 NavMesh 形状 —— 大片空白。

教训：判断 NavMesh 覆盖范围**不能看颜色**，要看多边形边界线，或者勾 `Draw Failed Areas`。

## 115.5 配置里的异常值（已回退，但记下来）

`Config/DefaultEngine.ini` 的 `[/Script/NavigationSystem.RecastNavMesh]` 里，
改动前只有 5 行，且数值不是 UE 默认：

```ini
AgentRadius=29.639547        # 默认 35
AgentHeight=63.233143        # 默认 144  ← 只有角色身高的一半
AgentMaxStepHeight=38.998005 # 默认 45
AgentMaxSlope=55.000000      # 默认 44.86
```

`AgentHeight=63` 只有角色胶囊体（144）的一半高。不确定是历史遗留还是某次实验留下的，
**没来得及验证它是不是元凶就回退了**。以后排查导航问题，先把这几个值 reset 成默认。

## 115.6 尝试过但无效的

- 调 `AgentMaxSlope` 44.86 → 55
- 重置 `AgentRadius/AgentHeight/CellSize` 为默认（35 / 144 / 19）→ `Build Paths`
- 把 `NavMeshBoundsVolume` 拉到覆盖全图 → `Build Paths`
- 检查广场是不是单独的 StaticMesh → 确认是 **Landscape 刷的材质**，不是模型
- 新建一块平坦 Landscape → 问题依旧（所以不是地形起伏、不是房子、不是铺路模型）

## 115.7 当时准备做但没做的两个实验

1. **把 `NavMeshBoundsVolume` 缩到只盖住「没导航的那半块」**，`Build` 后按 `P`：
   - 出现绿色 → 覆盖/总量问题
   - 没出现 → 那块地形本身被拒
2. **检查盒子的 Z 方向高度**：`NavMeshBoundsVolume` 是长方体，Z 范围决定生成高度范围；
   只在 XY 拉大、Z 没拉 → 地形高出的部分会落在盒子外，生成不出来（可能是直线切边的原因）

另外第二版日志（加 `ProjectPointToNavigation` 的 `Proj` 列，用来区分「洞」和「孤岛」）
已经写好但**没编译跑过**，回退时一起删掉了。

## 115.8 结论与回退

**问题未解决，决定搁置。** 理由：演示动线（村口 → 广场 → 传送门 → 宝箱）全在
下半部分，上半部分走不过去不影响 demo 录制。

已回退到 `7756503`，并删除素材包目录里的重复地图
`Content/Fantastic_Village_Pack/maps/Village.umap`（及它的 `Village_BuiltData.uasset`）。
地图只保留 `Content/MyMap/Village.umap` 这一份。

如果以后还要查，从 115.7 的两个实验开始，别再从「调参数」开始。

---

# 第 116 章 死亡重生：崩溃修复、死亡 UI、敌人不再攻击尸体

## 116.1 设计目标

- 玩家死亡 → 死亡提示停留 `RespawnDelay` 秒 → 回到**最新存档点**重生，等级 / 属性 / 技能全部保留
- 主机和客户端都要能用；死亡提示只给死者自己的客户端看
- 敌人不能在玩家死后继续对着尸体平 A

## 116.2 崩溃根因：旧 Secondary GE 的 SourceObject 变空

现象：客户端玩家被打死，服务器报 `FAggregator::AddAggregatorMod` 相关崩溃（MMC 里空指针）。

完整链路：

1. ASC / AttributeSet 挂在 **PlayerState** 上，死亡重生只换 Pawn，ASC 不换
2. 旧 Pawn 身上那张 Secondary GE（`Default_My_GE_SecondAttribute_Aura_C`）的 `SourceObject`
   是**弱引用**（`AddSourceObject(this)` → `MakeWeakObjectPtr`），旧 Pawn `Destroy()` 后变 null
3. 新 Pawn 走 `LoadProgress` → 套 Primary GE → `AddAggregatorMod` **无条件 `BroadcastOnDirty()`**
4. 触发旧 Secondary GE 的 `OnMagnitudeDependencyChange` 重算
5. `UMy_MMC_MaxMana::CalculateBaseMagnitude_Implementation` 里
   `GetSourceObject()->Implements<UMy_CombatInterface>()` 解引用空指针 → 崩

为什么「主机那次没崩」：那一轮 `GetInGameSaveData()` 返回 null（GI 的 `LoadSlotName` 为空），
`if (!SaveData) return;` 提前 return，根本没套 GE。**带档的主机走同一条崩溃链**，所以修复对两者都必要。

为什么客户端必崩：服务器上客户端 Pawn `!IsLocallyControlled()` 恒真 →
`Super::InitializeDefaultAttribute()` 无条件套默认 GE → 必进上面那条链。

## 116.3 修复

**守卫从 Pawn 挪到 PlayerState**（`AMy_AuraPlayerState::bAttributesInitialized` / `bAbilitiesRestored`）：

- ASC 属于 PlayerState，重生只换 Pawn；守卫放 Pawn 上每次重生都是新对象，等于没有守卫
- 没有守卫的后果：主属性 GE 的 modifier 是 Additive，再套一遍就翻倍；技能再 Give 一遍就是双份

**`LoadProgress` 重生分支**：

```cpp
if (MyPlayerState->bAttributesInitialized)
{
    RefreshSecondaryAttributes(true);   // 摘旧 Secondary GE → 用新 Pawn 重套 → 血蓝回满
    return;
}
```

**为什么只重套 Secondary，不重套 Primary / Vital**：

| 属性 | 是否读 SourceObject | 重套的后果 |
|---|---|---|
| Primary | 否（SetByCaller 四维） | Additive 会翻倍，且会冲掉加点 |
| Vital（血/蓝当前值） | 否 | 不需要，`SetHealth(MaxHealth)` 直接回满即可 |
| Secondary（MaxHealth / MaxMana） | **是**（MMC 取 Pawn 等级） | 旧 GE 的 SourceObject 已空，必须换成新 Pawn 重套 |

等级能保留是因为 `Execute_GetPlayerLevel` 转发到 PlayerState，跨重生还在（所以 468 不变）。

**MMC 兜底**：两个 MMC 都先取 `UObject* SourceObject = Spec.GetContext().GetSourceObject();`
判空再 `Implements<UMy_CombatInterface>()`。顺手修正 `My_MMC_MaxMana` 的
`TargetTag` 原来误写成 `CapturedSourceTags`，应为 `CapturedTargetTags`。

**`My_InitAbilityActorInfo` 的 `check(AuraPlayerState)` 改判空返回**：
服务器 `UnPossess` 会把 Pawn 的 PlayerState 置空，这个空值会复制到客户端并触发
`OnRep_PlayerState` —— 重生断开旧 Pawn 那一刻客户端就会收到 nullptr。

## 116.4 重生调度：`AMyGameModeBase::ScheduleRespawn`

`AAura_Character::Die` 只上报「我死了」（`if (!HasAuthority()) return;`），
重生和死亡提示都交给 GameMode 编排。

**计时器放 GameMode，不放 Pawn**：Pawn 在延时期间会被销毁，绑在它身上的计时器会被一起取消。
捕获用 `TWeakObjectPtr` + `FTimerDelegate::CreateWeakLambda`（`this` 弱引用），5 秒内对象没了也不会悬空。

`SetTimer(Handle, Delegate, RespawnDelay, false)` 的语义：

- 第 3 参数是**延时**：t = 0 设置，**t = RespawnDelay 才触发**，0~5 秒内 lambda 一行都不跑
- `bLoop = false`：只触发一次
- 所以尸体在 0~5 秒内**仍然存在于关卡里**（这也是 116.6 的原因）

lambda 里按顺序（同一帧同步跑完）：

```cpp
if (APawn* OldPawn = WeakPawn.Get())
{
    Controller->UnPossess();
    OldPawn->Destroy();          // 尸体到这一刻才消失
}
Controller->StartSpot = nullptr; // 必须清，否则回开局点而不是存档点
RestartPlayer(Controller);       // FindPlayerStart → ChoosePlayerStart → 生成 → Possess → LoadProgress
```

**为什么清 `StartSpot`**：它是登录时 `UpdatePlayerStartSpot` 写下的开局出生点，之后一直不清。
`FindPlayerStart` 里 `ShouldSpawnAtStartSpot` 看到非空就直接返回它，`ChoosePlayerStart` 根本不会被调用。

**世界状态不重读**：`bWorldStateLoaded` 已经是 true，所以世界停在死亡那一刻。

## 116.5 死亡 UI：Client RPC → 蓝图事件

C++ 侧（`My_Aura_Controller.h/.cpp`）：

```cpp
UFUNCTION(Client, Reliable) void ClientShowDeathUI(float Duration);  // 只发给拥有者客户端
UFUNCTION(BlueprintImplementableEvent) void OnDeathUI(float Duration); // 蓝图实现
```

`ScheduleRespawn` 里 `Cast<AMy_Aura_Controller>(DeadController)->ClientShowDeathUI(RespawnDelay)`。

蓝图 `MY_BP_AuraController` 的 `OnDeathUI(Duration)`：Create Widget → Set Duration →
Add to Viewport（ZOrder 20）。`My_WBP_DeathScreen` 只狼风结构：

- 根 Canvas Panel（动画改根的 **Render Opacity** 做淡入淡出）
- `Image_Dim`：全屏 Stretch，默认白色方图 + Color and Opacity = (0,0,0,~0.55) 半透明黑遮罩
- `Img_Death`：透明底死字（保留红字红框），全屏 Stretch 或居中 640×640
- 全屏层 Visibility 设 **Not Hit-Testable (Self & All Children)**（= C++ 的 `HitTestInvisible`），
  否则遮罩会吃掉鼠标；`SelfHitTestInvisible` 是 **Not Hit-Testable (Self Only)**
- 动画流程：Construct → Play `Anim_FadeIn`(0.3s) → Delay(`Duration - 0.6`) → Play `Anim_FadeOut`(0.3s)
  → Delay(0.3) → RemoveFromParent

**`RespawnDelay` 改 `EditAnywhere, BlueprintReadWrite`**：编辑器可调，且同时控制
「尸体存在时间 / 死亡 UI 停留 / 重生时刻」三件事，想分开控制就得拆参数。

**透明贴图注意**：ImageGen 的 `background="transparent"` 实际输出无 alpha（棋盘格烘焙进像素），
透明底图是用纯 Python 按 redness = R - max(G,B) 算 alpha 重写 RGBA PNG 抠出来的；
换图后 UE 里要右键 Texture → Reimport。

## 116.6 敌人攻击尸体

现象：玩家（主机/客户端）死亡后，近战哥布林仍持续对着尸体平 A。

根因：`UMy_BTService_FindNearestPlayer::TickNode` 选目标时只判 `IsValid` + `SearchRadius`：

```cpp
UGameplayStatics::GetAllActorsWithTag(OwningPawn, TargetTag, ActorWithTag); // TargetTag = "Player"
if (IsValid(Actor) && IsValid(OwningPawn)) { ... }
```

而 `AMyCharacter_Base::MulticastHandleDeath` 只做了物理模拟、胶囊 `NoCollision`、溶解、
`bDead = true`、广播 `OnDeath` —— **Pawn 没销毁，`"Player"` 标签也没摘**。
0~5 秒内尸体依然能被 `GetAllActorsWithTag` 找到，黑板 `TargettToFollow` 一直指着它。

修复（`My_BTService_FindNearestPlayer.cpp`）：

```cpp
if (Actor->Implements<UMy_CombatInterface>() && IMy_CombatInterface::Execute_IsDead(Actor)) continue;
```

- 还有活人 → 自动改选最近的活人；全死 → `ClosestActor = nullptr` 写回黑板，
  行为树 MoveTo / 攻击分支失败，敌人待机
- 重生后是新 Pawn（`bDead = false`），自动重新锁定
- AI 只在服务器跑；`bDead` 在 Multicast 里服务器也会置 true，所以主机/客户端玩家都覆盖

**为什么不摘 `"Player"` 标签**：标签被 `My_AuraAbilitySystemLibrary` 友伤判断、
`My_AuraEffectActor` 等多处依赖，用 `IsDead` 语义更干净。

**兜底**：`My_ExeCalc_Damage` 已有 `IsDead` 过滤，尸体不吃伤害；
若攻击蓝图任务 `My_BTT_Attack_Enemy` 不读黑板目标就 `TryActivateAbilitiesByTag`，
可在任务开头加「目标为空或 IsDead → `FinishExecute(false)`」。

## 116.7 一句话总结

> **重生只换 Pawn，不换 PlayerState 上的 ASC —— 所以守卫放 PlayerState，
> 需要重套的只有 SourceObject 指着旧 Pawn 的 Secondary GE；
> 尸体在计时器到点前一直活着，选目标就必须自己过滤 IsDead。**

# 第 117 章 掉落系统落地：建表、Row Editor 空白坑、掉落物看不见

## 117.1 这一章做了什么

掉落系统 C++（掉落表 / 物品表 / RollLoot / SpawnLoot / AMy_LootPickup / PlayerState.Inventory /
ClientShowLootToast）上一轮已经写完，这一章是**把它在 UE 里跑起来**：建两张 DataTable、
建拾取物蓝图、配 Controller 提示，最后实机打死哥布林验证「掉落 → 看见 → 拾取 → 入包 → Toast」。

## 117.2 两张表怎么建

| 资产 | 行结构 | 放哪 | 内容 |
|---|---|---|---|
| `My_DT_Items` | `FMy_ItemRow` | `MyBlueprints/AbilitySystem/Data/` | 5 行：HealthPotion / ManaPotion / GoblinTooth / MagicCrystal / ShadowShard |
| `My_DT_LootTable` | `FMy_LootTableRow` | 同上 | 1 行 `Goblin_Melee`：EnemyClass = `BP_Goblin`，2 个池 |

- 物品表：药水行 `PickupClass` = 现有药水蓝图（`My_BP_HealthPotion` / `My_BP_ManaPotion`），
  材料行 `PickupClass` = `My_BP_LootPickup`（父类 `AMy_LootPickup`），`WorldMesh` 选地上模型。
- 掉落表：Pool0 必掉 1~1（GoblinTooth 数量 1~3，权重 1）；Pool1 MinRolls=1 MaxRolls=1
  （MagicCrystal 权重 20 等级 1+、ShadowShard 权重 5 等级 10+、Empty 权重 75）。
- GameMode `MY_BP_AuraGameMode` 的 `My_Loot` 分类只填两个表引用 `LootTable` / `ItemTable`。
- 注意同名敌人蓝图有好几个（`Character/` 和 `Character/Goblin/` 下各有一个 `BP_Goblin`），
  `EnemyClass` 要选**关卡里实际生成的那一个**，否则查不到行 → 不掉落。

**不想手填 → DataTable 支持 JSON 导入**（`FDataTableImporterJSON`）：

- 支持嵌套 struct / array；类、对象、软引用都写**资产路径字符串**，如
  `/Game/MyBlueprints/Actor/Loot/My_BP_LootPickup.My_BP_LootPickup_C`；
- `FDataTableRowHandle` 写 `{"DataTable": "...", "RowName": "..."}`，空值写 `"None"`；
- 枚举写枚举名（`"Common"` / `"Rare"`）；导入前会先 `EmptyTable()`，所以可以覆盖重导；
- JSON 放在 `Saved/DataTableImport/`（`Saved/` 在 .gitignore，不进仓库）。

## 117.3 DataTable Row Editor 空白：Category 里的竖杠

现象：自己建的 `My_DT_Items` 选中一行后，底部 Row Editor **一个字段都不显示**；
但引擎自带的表（如 `My_DT_PrimaryAttribute`，行结构 `FGameplayTagTableRow`）正常。

根因（查 UE5.2 PropertyEditor 源码）：

- DataTable 的 Row Editor 用的是 `SStructureDetailsView`（`bCreateCategoryNodes = false`）；
- `GenerateDetailLayout()` 会把**名字里带 `|` 的分类全部移进 `SubCategoryMap` 并从根列表移除**，
  只有挂在父分类节点下才会被画出来；
- 我们的 `FMy_ItemRow` 等结构里所有字段的 Category 都是 `My_Loot|Item` 这种两级写法，
  **没有任何一个纯根分类** → 根列表为空 → 整个面板空白。

修复：`My_LootTable.h` 里全部 Category 去掉竖杠，平铺成 `My_Loot Item` / `My_Loot Entry` /
`My_Loot Pool` / `My_Loot Table` / `My_Loot Drop`（共 20 处）。

> 普通 Actor 的 Details 面板**不受这个坑影响**（`|` 在 Actor 详情里是正常的分组语法），
> 只有 DataTable 行结构这种「结构体详情」视图会中招。

## 117.4 掉落物外观数据驱动：WorldMesh + WorldScale

需求：物品以后有几百种，不能每加一种就建一个蓝图。所以外观完全由物品表驱动：

- `FMy_ItemRow` 新增 `TSoftObjectPtr<UStaticMesh> WorldMesh` + `float WorldScale = 1.f`；
- `AMy_LootPickup` 新增两个**复制属性** `WorldMeshAsset`（`TObjectPtr<UStaticMesh>`，
  `ReplicatedUsing = OnRep_WorldMeshAsset`）与 `WorldScale`（`OnRep_WorldScale`）；
- 服务器 `InitPickup()` 里 `WorldMesh.LoadSynchronous()` 读表 → `ApplyPickupVisual()`
  （`SetStaticMesh` + `SetRelativeScale3D`）；客户端收到复制后由 OnRep 再调一次同样的函数；
- `My_BP_LootPickup` 蓝图不用写 `Switch on ItemId`，`PickupMesh` 只留个兜底网格就行。

**为什么网格和缩放要复制**：客户端没有 GameMode（`GetGameMode` 在客户端返回 null），
拿不到物品表；所以服务器查完表后必须把结果复制过去。

**为什么 Count 不需要 OnRep**：值变了客户端不需要立刻做任何动作（没有「数量变化要换表现」的需求）；
ItemId / 网格 / 缩放变化后要改显示，所以才有 OnRep。

## 117.5 掉落物「SpawnActor 执行了但看不见」

断点确认走到了 `SpawnActor`，但地上什么都没有。排查顺序：**先分清是「位置问题」还是「外观问题」**。

- 在 `SpawnLoot()` 里加调试球 `DrawDebugSphere(GetWorld(), SpawnLocation, 25.f, 12, FColor::Yellow, false, 5.f)`，
  球在 → 位置对了，是外观问题；球都不在 → 是生成逻辑/配置问题（`PickupClass` 为 None 会直接 `continue`）。

排查出来的两个真原因：

1. **生成位置太低 / 被尸体挡住**：原来固定 `Z = +40`，尸体还躺在那；改成可调高度 + 半径。
2. **近战击杀，掉落物生成在玩家脚边 60cm 拾取球内 → 当帧被吸走**：
   给 `AMy_LootPickup` 加 `PickupDelay = 0.5f`，`InitPickup` 里记
   `PickupEnableTime = GetTimeSeconds() + PickupDelay`，`OnPickupSphereOverlap` 开头时间没到直接 return。

另外两个容易踩的小坑：

- `WorldScale` 如果是 0，代码 `FMath::Max(0.01f, Row->WorldScale)` 会钳成 **0.01** → 小到看不见；
- `WorldMesh` 留空且蓝图 `PickupMesh` 也没默认网格 → 生成出来是个空的 Sphere。

**生成位置参数放哪：从 GameMode 挪进掉落表行**

- 一开始放在 `AMyGameModeBase` 的 `My_Loot` 分类（`LootSpawnRadius` / `LootSpawnHeight` / `bDebugDrawLootSpawn`），
  调起来方便，但 GameMode 已经背着存档、地图、CharacterClassInfo 一堆全局配置，再塞单只怪的掉落散布很别扭；
- 最终挪进 `FMy_LootTableRow`：`SpawnRadius = 180`、`SpawnHeight = 40`、`bDebugDrawSpawn = false`；
  每只怪自己的掉落配置（池子、等级、散布）全在掉落表一行里，加新怪只改表；
- 好处：GameMode 只剩 `LootTable` / `ItemTable` 两个表引用；结构体加字段后老数据行加载时自动取默认值，不用重导。

## 117.6 Controller 里处理 UI 正常吗

正常，而且这就是标准做法。关键是**分工**：

- **C++ 层只负责「通知某个客户端」**：`UFUNCTION(Client, Reliable) ClientShowLootToast(...)`
  → 蓝图事件 `OnLootToast`；
- **真正创建 Widget、播动画的是 Controller 蓝图（或 WBP 自己）**：Create Widget → Add to Viewport → 延时移除。

为什么用 `Client` RPC 而不是 `Multicast`：Toast 只给**捡到东西的那个玩家**看，广播给所有人就串了。
`Client` RPC 只发给 PlayerController 的拥有者客户端（和死亡 UI `ClientShowDeathUI` 同一套路）。

工业上（Lyra）会更进一步拆一层 **WidgetController**：HUD / PlayerController 上挂 WidgetController，
由它监听 ASC、AttributeSet、Inventory 的委托，再转成事件推给 Widget。
好处是 Widget 不直接碰数据源、换 UI 不用动 C++。等做背包 UI 时正好用得上这一层；
现在一个 Toast 用 Client RPC → 蓝图事件完全够。

## 117.7 一句话总结

> **DataTable 行结构的 Category 别写竖杠（结构体详情视图会把带 `|` 的分类全藏起来）；
> 掉落物看不见先画调试球分清位置还是外观 —— 脚边 0.5 秒内会被吸走、WorldScale 为 0 会被钳成 0.01；
> 掉落配置属于掉落表行，不属于 GameMode；UI 走 Client RPC + 蓝图事件，Controller 里做 UI 是正常的。**

# 第 118 章 原神式掉落反馈（光柱 + 附近拾取列表）与联机时序坑

## 118.1 这一章做了什么

上一章掉落物已经能掉、能捡、能入包。这一章做**视觉反馈**（仿原神）：
- 地上掉落物按稀有度发光柱（白/绿/蓝/紫/金，越高越稀有的越高）；
- 玩家靠近时屏幕右侧出现胶囊列表（图标 + 数量角标 + 稀有度色名字，按距离排序，第一行高亮），
  自动拾取，捡走一行就消失；
- 顺手把旧的 Toast 方案删掉、把 `ItemTable` 挪到 `GameState`、给几个大头文件加了分块注释；
- 实机联机时踩到**两个时序 bug**（服务器列表多一行 `None`、客户端 Common 物品没光柱），
  这是本章的重点。

## 118.2 ItemTable 挪到 GameState（不再复制）

- 之前：GameMode 存 `ItemTable`，`BeginPlay` 里拷给 GameState；但 GameMode 只在服务器存在，
  客户端要查表只能靠复制。
- 改成：`AMy_GameState`（`My_GameState.h`，纯头文件）持 `ItemTable`，`EditDefaultsOnly` +
  `BlueprintReadOnly`；**GameState 两端都有**，蓝图 `BP_MyGameState` 的类默认值里选表，
  所有端加载同一份类默认值，不需要 `Replicated` / `GetLifetimeReplicatedProps`。
- `MY_BP_AuraGameMode` 的 `Game State Class` 选 `BP_MyGameState`；`GetItemTable` 统一从
  `World->GetGameState<AMy_GameState>()` 取。

## 118.3 稀有度光柱：BeamMesh + MID

- `AMy_LootPickup` 加 `BeamMesh`（引擎自带 `Cylinder`，NoCollision）+ `BeamMID`（`UPROPERTY(Transient)` 防 GC）。
- 材质 `M_LootBeam`：Unlit + Additive，Vector Parameter `Color` → Multiply → Emissive。
- `ApplyRarityVisual()`：`CreateDynamicMaterialInstance(0)`（等价 Create MID + SetMaterial(0, MID)，
  返回的 MID 已挂在网格上）→ `SetVectorParameterValue("Color", GetItemRarityColor(Rarity))`；
  高度按稀有度 1.2 / 1.4 / 1.6 / 1.8 / 2.0，`SetRelativeLocation(0, 0, 高度*50)` 让底边贴地。
- `Rarity` 是复制属性（`ReplicatedUsing = OnRep_Rarity`），客户端收到后同样调 `ApplyRarityVisual()`。

## 118.4 附近拾取列表：事件驱动，全程无 RPC

- 每个拾取物自带 `NearbySphere`（半径 500，只 Overlap Pawn）：玩家进入/离开 → 只登记**本地 Controller**
  （`IsLocalController()` 过滤）→ `AddNearbyLoot` / `RemoveNearbyLoot`。
- 本地 Controller 的 `RefreshNearbyLoot()`：清失效弱引用 → 遍历 `NearbyLootActors`（`TWeakObjectPtr`）
  → 查物品表填 `FMy_NearbyLootEntry`（ItemId / DisplayName / Count / RarityColor / Icon / Distance）
  → 按距离排序 → `OnNearbyLootChanged(Entries)`（`BlueprintImplementableEvent`）→ 蓝图重建列表。
- 真正的拾取还是 `PickupSphere`（60）：服务器 `AddItem` → `Destroy()` → 客户端 `EndPlay` 时
  `RemoveNearbyLoot`。
- 删除重复的旧方案：`ClientShowLootToast` / `OnLootToast`（Client RPC 推 Toast），只保留附近列表。
  `OnPickupDataChanged` 留作扩展钩子（注释写明目前无蓝图实现）。

## 118.5 UMG 落地要点（My_WBP_LootRow / My_WBP_LootList）

- 行：`SizeBox 44` → `Border`（胶囊 Radius 22，黑 A=0.55，Content Padding 8/0）→ `Overlay`
  （Icon 36×36 + 右下角 CountBadge + 右侧 NameText Fill 1.0）。
- 列表：`ListSize 340×230`，锚点 0.78, 0.5；`ScrollBox` + `RowContainer`（VerticalBox）。
  `SetEntries`：ClearChildren → ForEachLoop（Create Row → `SetEntry(Entry, Index == 0)` → AddChild）
  → **Completed** → Branch(Length > 0) → Visible / Collapsed。
- Controller 蓝图 `MY_BP_AuraController`：BeginPlay 里先 `Branch(Is Local Controller)`，
  仅 True 才 Create Widget → Add to Viewport（ZOrder 10）→ `SET LootList`；
  `OnNearbyLootChanged → LootList.SetEntries`。
  > 不判断的话远程客户端 Controller 也会执行 → 报 `Only Local Player Controllers can be assigned to widgets`。
- 踩过的 UMG 坑：
  - `Set Color and Opacity` 要 `Slate Color`，中间得包一层 `Make Slate Color`；
  - Border 的 Slot Padding 是**外边距**，Content Padding 才是内边距；
  - Overlay 没有 Width Override，图标尺寸用 Image 的 Brush Image Size 定；
  - 高亮行底色别用实色（A≈0.9 的暖黄整行发白），**只把 alpha 压到 0.12~0.16**；
    高亮行名字再 `Multiply (1.2,1.2,1.2,1)` 提亮一档；
  - `Collapsed` 不占位；ZOrder 越大越靠前。

## 118.6 两个联机时序 bug（重点）

### bug 1：服务器列表多出一行 `None`

服务器 `SpawnLoot` 的顺序是「先 `SpawnActor`，后 `InitPickup`」：

1. `SpawnActor(My_BP_LootPickup)` —— 组件注册时**立刻**做 Overlap 检测；
2. 返回后才 `InitPickup` 写 `ItemId / Count / WorldMesh / Rarity`。

主机玩家本来就站在 `NearbySphere(500)` 内时：第 1 步里 `OnNearbyBeginOverlap` 已经触发 →
登记进主机 Controller → `RefreshNearbyLoot` 按当时的 `Pickup` 生成 Entry，此时 `ItemId = None`、
`Count = 1` → 写出 `None(1)`。第 2 步 `InitPickup` 写了真数据，但**服务器设值不触发 OnRep**，
也没人再刷列表 → 这条 None 停住。每次击杀只有**最后生成的那一个**停在 None（前面几个会被后续
掉落物的 Overlap 刷新覆盖）→ 走远再走近（重新 Overlap）就恢复正确。

客户端没这个问题：不调 `InitPickup`，Actor 生成时初始属性包就带着 `ItemId`，`OnRep_ItemId` 还会补刷。

**修复**：
- `RefreshNearbyLoot` 跳过 `GetItemId().IsNone()` 的拾取物（兜底：数据没到先不显示）；
- `InitPickup` 末尾：`NearbyController` 有效就 `RefreshNearbyLoot()`（服务器只能手动刷）。

### bug 2：客户端 Common 物品没有光柱（“小黄点”）

- 客户端外观全靠 OnRep：模型走 `OnRep_WorldMeshAsset`（默认 null，真实物品必复制 → 正常）；
  光柱走 `OnRep_Rarity`。
- 但 `Rarity` 的默认值就是 `Common`，Common 物品的值**等于 CDO 默认值** →
  **UE 不会把它放进初始复制块** → `OnRep_Rarity` 根本不触发 → `ApplyRarityVisual()` 客户端从没跑过
  → `BeamMID` 为 null，光柱停在蓝图默认状态（看不见）→ 哥布林牙只剩 `SM_SlingshotRock` 小石头。
- 非 Common（绿/蓝/紫/金）`Rarity != 默认` → 正常，所以“每次两边差的光柱数量都不一样”。

**修复**：`OnRep_ItemId` 里统一调 `ApplyPickupVisual(); ApplyRarityVisual();`。
`ItemId` 默认是 `None`，真实物品必复制必触发；初始复制时**先写完全部属性值，再依次调 OnRep**，
所以 OnRep_ItemId 里读到的 `Rarity / WorldMeshAsset / WorldScale` 已是新值；非 Common 之后
`OnRep_Rarity` 再刷一次，幂等。

### 客户端也要补刷

客户端 Actor 是复制生成的：本地 `SpawnActor` 时组件注册先触发 Overlap（`ItemId` 还是 None），
初始属性包之后才应用 → 和服务器对称。所以 `OnRep_ItemId` 里那次 `RefreshNearbyLoot()` 不能删：
客户端玩家本来站在范围内、掉落物直接复制到他身边时，就靠它补出正确行。

### 记住这几条复制规则

| 规则 | 含义 |
|---|---|
| 值 == CDO 默认值的属性不进初始复制块 | 所以 Common 的 Rarity 不触发 OnRep |
| 服务器设值不触发 OnRep | 只有客户端复制到达才调；服务器改完要手动刷新 |
| 初始复制：先写全部属性，再依次调 OnRep | OnRep 里读其它成员变量已是新值 |
| 两端各一份 Controller / UI | 服务器刷不到客户端，客户端刷不到服务器，各刷各的 |

其它三个 OnRep（WorldMeshAsset / WorldScale / Rarity）保留是为了**生成后属性再变化**时也能同步
（例如以后掉落物升级/换外观）；只做当前玩法的话，只留 `OnRep_ItemId` 一个也够。

## 118.7 测试用掉落表：五档齐全

- `My_DT_Items` 扩到 7 行：Common（生命药水/法力药水/哥布林牙）、Uncommon 翡翠碎片、
  Rare 魔法水晶、Epic 暗影碎片、Legendary 星辰核心；全部补上 `Icon`。
- `My_DT_LootTable` 的 `Goblin_Melee` 改成 3 个池：必掉白（1~5）、随机档位池（抽 2~4 次，
  五档 + Empty，全部 `MinLevel = 1`，原来 ShadowShard 配了 10 级导致 1 级怪抽不到）、
  药水池（0~1 次）。

## 118.8 代码可读性：头文件分块注释

- 只改 `.h`，不动 `.cpp`：`My_Aura_Controller.h`（7 块：输入 / Ability 转发 / 鼠标高亮 / 点击移动 /
  技能指示器 / 网络通知 / 附近拾取列表）、`MyGameModeBase.h`（4 块）、`My_AuraPlayerState.h`（3 块）、
  `MyCharacter_Base.h`（8 块）、`My_AuraAbilitySystemComponent.h`（9 块）、`My_LootPickup.h`（7 块）。

## 118.9 一句话总结

> **「生成」和「初始化」不是同一时刻：SpawnActor 里 Overlap 就可能触发，此时数据还是空的
> —— 兜底过滤空数据 + 数据写完/复制到达时各补刷一次；
> 「值等于默认值的属性不会复制」—— 外观初始化挂在必触发的 OnRep（ItemId）上，别只靠 Rarity 的 OnRep。**

# 第 119 章 掉落表现打磨：锥形光柱、统一配置、自写下落与光柱样式 DA

## 119.1 这一章做了什么

第 118 章把光柱和附近列表跑通了，但实机效果很糙：光柱像圆柱、白绿分不清、掉落物悬空不会掉、
材料模型画风不搭。这一章全是**表现层打磨 + 配置集中**：
- 光柱从 Cylinder 换 Cone、改纯色、加地面 PointLight 光晕；
- 掉落物素材换成 Tripo 生成的布袋 `SM_LootBag`（GLB 导入）；
- 模型 / 缩放 / 生成高度 / 散布统一挪到 `BP_MyGameState` 类默认值；
- 掉落物改成「射线找地面 + 自写自由落体」；
- 新增光柱全局样式 DataAsset `DA_LootBeamStyle`（按稀有度五档）；
- 删掉误建的 UI 样式面板与自动生成的 UI 基类。

## 119.2 光柱：从圆柱到锥形 + 纯色

- 换 `/Engine/BasicShapes/Cone`：**基础高 100、底面半径 50、中心在原点**。缩放
  `(BeamRadius, BeamRadius, BeamHeight)`，位置 `(0, 0, BeamHeight * 50)` 让底边贴地
  （和 Cylinder 一样是中心对齐，不是底对齐）。
- 颜色“白绿分不清”的根因：`M_LootBeam` 是 Unlit + Additive，`Color × Intensity` 超过 1
  被色调映射压成白。**颜色要纯色**（主通道 1，其余 ≤ 0.3），`Intensity` 降到 1，
  地面光 `GlowLight` 强度 900 → 350。
- `M_LootBeam` 节点链：
  - 竖直渐变：`TexCoord → ComponentMask(G) → OneMinus → Power(1.2)`（底亮顶淡）；
  - 横向柔边：`Fresnel(2.5, 0.05) → Multiply(0.8) → OneMinus`；
  - `Color × 竖直 × 横向 × Intensity → Emissive`。
  - 右键没有 `Split Struct Pin` 时用 `ComponentMask` 取通道。
- 光柱尺寸再压矮：0.9 / 1.0 / 1.1 / 1.25 / 1.4，底面半径 0.14（Legendary 0.16）。

## 119.3 掉落物素材：Nano Banana → Tripo → GLB

- 2D 生图（Nano Banana）出白布袋图 → Tripo（中国 VAST，H2.5 免费可导出）图生 3D → 下载 zip。
- 踩坑：
  - 资产名带 UUID（`tripo_convert_...`）→ `Failed to create asset`，重命名 `SM_LootBag` 即可；
  - FBX（Blender 5.0.1 导出 7.4）导入报 `all of its polygons are degenerate` →
    改导 **GLB**，启用 `glTF Importer` 插件、勾 Convert Scene → 成功。
- `My_DT_Items` 材料 5 行 `WorldMesh = SM_LootBag`，`WorldScale = 0.3`；药水两行不变。

## 119.4 统一配置放 GameState（不再每行改 5 次）

`AMy_GameState` 新增（全部 `EditDefaultsOnly`，类默认值两端一致，不复制）：

| 字段 | 默认 | 作用 |
|---|---|---|
| `bUseDefaultLootVisual` | true | 总开关：开 = 用下面统一配置，关 = 读表每行 |
| `DefaultLootMesh` | 空 | 统一地上模型 |
| `DefaultLootScale` | 0.3 | 统一缩放 |
| `LootDropHeight` | 60 | 离地生成高度（cm） |
| `LootSpawnRadius` | 180 | 水平散布半径（cm） |
| `LootBeamStyle` | 空 | 光柱全局样式 DA（见 119.6） |

- `InitPickup` 读 `DefaultLootMesh / DefaultLootScale`，没配才回退物品表行；
- `SpawnLoot` 读 `LootDropHeight / LootSpawnRadius`，关掉开关才回退 `My_DT_LootTable` 行里的
  `SpawnHeight / SpawnRadius`；
- 配置入口是 `BP_MyGameState` 类默认值 `My_Loot` 分类 —— **一次填好，所有材料共用**。

## 119.5 掉落物落地：射线找地面 + 自写自由落体

- `SpawnLoot`：从 `BaseLocation + 50cm` 向下 500cm `LineTraceSingleByChannel(ECC_WorldStatic)`
  找 `GroundZ`，生成点 = `(BaseX, BaseY, GroundZ + SpawnHeight) + 水平随机`。
- `AMy_LootPickup`：`bCanEverTick = true`、`bStartWithTickEnabled = false`（平时不开 Tick）；
  `SetReplicateMovement(false)`（位置不复制）。
  - `BeginPlay → StartFall()`：再射线找地面，高差 < 5cm 不开 Tick；
  - `Tick`：`Z = FallStartZ - 0.5 * 980 * T²`，落到地面关 Tick。
- **为什么不挂物理组件**：`CharacterMovementComponent` 只能挂 `ACharacter`，普通 Actor 没有重力；
  `ProjectileMovementComponent` 要碰撞体、要自己 `SetIsReplicated(true)` 管同步。
- 自写下落的网络思路：**两端各自确定性算**（同样的起点、同样的 980、同样的 TimeSeconds），
  不靠位置复制；只在服务器 `SpawnLoot` 生成，客户端由复制生成的 Actor 在 `BeginPlay` 自己算一遍。

## 119.6 光柱全局样式 DataAsset（DA vs DataTable）

- 新增 `My_LootBeamStyle.h`：`FMy_LootBeamRarityStyle { Color, BeamHeight, BeamRadius }` +
  `UMy_LootBeamStyle : UDataAsset`（Common/Uncommon/Rare/Epic/Legendary 五档 + `GlowIntensity`
  / `GlowRadius` + `GetStyle(Rarity)`）。
- `ApplyRarityVisual()`：先给 C++ 默认兜底 → 若 `GameState->LootBeamStyle` 有值就按稀有度取
  Color/Height/Radius 与光晕参数 → 套到 `BeamMID`、`BeamMesh` 缩放/位置、`GlowLight`。
- **为什么用 DA 不用 DataTable**：
  - DataTable 是「一行一条记录」的集合（物品表、掉落表），按 RowName 查，适合多行批量；
  - 光柱样式只有一份、五档嵌套、还有一个全局光晕字段 —— 放表里要么五行重复填全局值，
    要么再拆一个资产；而且 RowName 拼错编译期查不出、结构体改字段要重导表；
  - DataAsset 是「一份配置对象」，可直接取色器调色、拖资产、加字段旧资产自动取默认值。
  - 判断口诀：**一行一条、会不断增加、要导表 → DataTable；只有一份、嵌套结构、挂引用 → DataAsset**。
- 注意：DA 里五档 Color 默认白色，挂上 `LootBeamStyle` 就会覆盖 C++ 兜底，必须手动填五档颜色。
- 拾取列表文字颜色仍走 `GetItemRarityColor`（`My_Aura_Controller.cpp`），暂不接 DA。

## 119.7 两个小坑

- 列表滚动条滚不动：根 Canvas `Visibility = HitTestInvisible` 会让**整个子树不接鼠标** →
  改 `SelfHitTestInvisible`，`ScrollBox` 保持 `Visible`（Consume Mouse Wheel）。
- 误建的 `My_LootUIStyle.h`（UI 样式面板）不是想要的东西 → 删除；自动生成的
  `My_LootRowWidget / My_LootListWidget` 基类和 `gen_loot_ui.py` 也一并删除，WBP 父类用 `UserWidget`。

## 119.8 一句话总结

> **光柱 = Cone 缩放 (半径, 半径, 高度) + 中心抬到半高；Additive 材质颜色要纯、Intensity 压到 1 否则过曝发白；
> 全局配置放 GameState 类默认值（两端一致不复制），样式面板用 DataAsset（一份嵌套配置）而不是 DataTable（多行记录）；
> 自写落地靠两端确定性计算，不复制位置。**
# 第 120 章 物品/掉落表扩充、图标流程、召唤两 bug 与掉落弹跳动画（C++ Tick + 曲线）

## 120.1 这一章做了什么

第 119 章把掉落表现打磨了一遍，这一章先把「内容量」补齐，再回头修两个召唤 bug，
最后把掉落物弹跳动画从「自写自由落体」升级成「C++ Tick + CurveFloat 全局样式」：
- `My_DT_Items` 扩到 24 行（药水 2 + 材料/装备 22，白/绿/蓝/紫/金五档）；
- `My_DT_LootTable` 合并成**一张表 7 行**（6 种敌人 + Boss 占位），原神式分层掉落；
- Nano Banana 出图标 + Pillow 品红键抠图，14 张导入 `Content/Assets/UI/Pickups/`；
- 修远程恶魔「眩晕星星」与 `My_GA_Summon` 的 `Accessed None`；
- 新增 `UMy_LootAnimStyle`（DA）+ 三条 CurveFloat，掉落物整体弹跳 / 缩放 / 自转 / 待机浮动。

## 120.2 物品表与单张掉落表（原神式分层）

- 物品表 24 行：药水 2 行（HealthPotion / ManaPotion）沿用原样；材料 + 装备 22 行，
  `PickupClass` 统一 `My_BP_LootPickup`、`WorldMesh` 统一 `SM_LootBag`、`WorldScale 0.3`，
  装备 `MaxStack = 1`，其余 99，`Icon` 命名统一 `T_<RowName>`。
- 稀有度分布：白 4（GoblinTooth / SlingshotStone / GhoulClaw / DemonAsh）、
  绿 5（JadeShard / GoblinCharm / SlingshotLeather / CursedBone / DemonHorn）、
  蓝 5（MagicCrystal / ShamanTotem / StoneHeart / DemonEmber / GoblinSlayerDagger）、
  紫 4（ShadowShard / ShamanRitualStaff / StoneguardPlate / DemonHunterRing）、
  金 4（StarCore / GoblinKingCrown / AbyssCore / StarlightAmulet）。
- 掉落表 7 行：`Goblin_Melee` / `Goblin_Ranged` / `Goblin_Shaman` / `Ghoul_Brute` /
  `Demon_Warrior` / `Demon_Ranger` / `Boss_DemonLord`（`EnemyClass` 先填 None 占位）。
- **抽取语义（要记牢）**：每个 Roll 按 Weight **有放回**抽 1 条，同物品合并；
  `MinLevel` 是等级门槛、`MaxLevel = 0` 无上限；`ItemRow` 为空的条目 = 空奖；
  **要让每档必出，就拆成多个池、每池 `MinRolls = MaxRolls = 1`**。
- 分层思路：必掉池（低阶材料，白为主）+ 进阶池（0~1 抽，靠 `None` 权重压掉率）
  + 装备池（0~1 抽，低权重）+ 药水池；精英/Boss 提高蓝紫金权重与抽取次数。
- 等级门槛对齐：白 1 / 绿 2 / 蓝 3 / 紫 5 / 金 8（`MinLevel`）。
- 测试技巧：想一次看全五档颜色，临时把 `Goblin_Melee` 拆 5 个必掉池，每种材料各一池；
  测完再改回正式表。
- 只保留 `Saved/DataTableImport/My_DT_Items.json` 与 `My_DT_LootTable.json` 两份源文件，
  其余备份删掉（不回退）。

## 120.3 图标：Nano Banana 生图 + Pillow 品红键抠图

- 生图规格：1:1、1024×1024、**纯品红 `#FF00FF` 背景**；参考图 `Ref_GoblinTooth_white.jpg`
  （白底版，避免品红渗进描边），提示词加 `match the art style of the reference image exactly`。
- 抠图思路（品红键，比「按颜色距离」干净）：
  - `m = min(R, B) - G`：品红背景与紫边 m 极大，一刀切；前景暖色/冷色 m 都小；
  - `MinFilter(3)` 腐蚀 1px + `GaussianBlur(1)` 羽化，边缘再把品红溢色压回去；
  - 裁切居中留 8~10% 边距，缩到 512×512 PNG，`alpha < 24` 的像素清零。
- UE 贴图设置：`Texture Group = UI`、`Compression Settings = UserInterface2D (RGBA)`、
  `sRGB = true`、`Mip Gen Settings = NoMipmaps`。
- 旧 4 张别删：`T_Potion_Red / T_Potion_Blue` 仍被物品表引用；
  `T_HealthCrystal / T_ManaCrystal` 被 `My_DT_MessageWidgetData` 引用。

## 120.4 召唤的两个 bug

- **远程恶魔一生成就顶着眩晕星星**：`My_BP_Demon_Ranger` 的 `Stun Debuff` 组件把
  `bAutoActivate` 序列化成了 true。`UMy_DebuffNiagaraComponent` 的设计是
  `bAutoActivate = false`，靠 DebuffTag 变化 Activate/Deactivate → 蓝图里取消勾选即可。
- **`Accessed None trying to read property CallFunc_FinishSpawningActor_ReturnValue`
  （Node: Assign On Destroyed，`My_GA_Summon`）**：
  - 根因：`GetSpawnLocations` 用 `ECC_Visibility` 向下射线，打到了角色胶囊体本身 →
    生成点落在角色身上 → `DontSpawnIfColliding` 生成失败返回 None → 绑定 On Destroyed 报错。
  - C++ 修：射线通道改 `ECC_WorldStatic`、`FCollisionQueryParams(..., false, Avatar)` 忽略施法者、
    ±800 高度探测、没命中时用施法者脚底高度兜底、空 Avatar 保护、`Reserve(NumMinions)`。
  - 蓝图修：`Is Valid → Branch` 判空；Collision Handling Override 选第 3 项
    `Try To Adjust Location, But Always Spawn`。

## 120.5 掉落弹跳动画：C++ Tick + CurveFloat（A 方案）

- **Tick vs Timeline**：Timeline 底层也是 Tick；区别是它帮你推进时间、采样曲线、
  发 Update/Finished、播完自动停。蓝图 Event Tick 走虚拟机最慢；C++ Tick 和
  `UTimelineComponent` 性能同量级，所以不用为了性能纠结。
- **为什么选 C++**：掉落物要「整体一起动」（根节点 + 网格 + 光柱 + 光晕 + 检测球），
  蓝图 Timeline 只能写某个组件的相对 Transform；而且全局开关 / 曲线想集中在一个 DA 里。
- `My_LootAnimStyle.h`（`UMy_LootAnimStyle : UDataAsset`，挂 `GameState->LootAnimStyle`）：
  `bEnableDropAnim` 总开关、`DropDuration = 0.85`、`DropHeightCurve` / `DropScaleCurve` /
  `DropSpinCurve`、`IdleBobAmplitude = 2.5`、`IdleBobPeriod = 2.4`、`IdleSpinSpeed = 25`。
- **曲线横轴是秒，不是 0~1 比例**：`GetFloatValue(T)` 直接按秒取值；改 `DropDuration`
  必须把三条曲线的 X 关键帧按比例拉长，否则后半段浪费。
- 兜底公式（曲线留空时）：
  - 高度 `DefaultHeightAlpha(P)`：主弹跳 `4Q(1-Q)`（0~62%）+ 小回弹 `0.28·4Q(1-Q)`（62%~86%）；
  - 缩放：`TanhFast` 缓动 0.6→1.0（62% 前）+ `1 + 0.12·sin(πQ)`（62% 后）；
  - 自转：`360·P`；待机：`0.5·(1-cos)` 浮动 + 匀速慢转。
  - UE5.2 的 `FMath` 没有 `Tanh` → 匿名命名空间 `TanhFast(X) = (e^2x - 1)/(e^2x + 1)`。
- **整体驱动**（这一轮的关键修正）：`Tick` 里写根节点
  `SetActorLocation(Z = FallGroundZ + Height)`、`SetActorRotation(0, Yaw, 0)`、
  `SetActorScale3D(ScaleFactor)`；不再写 `PickupMesh->SetRelative*`。
  之前根节点贴地、只有网格弹 → 光柱不动、物品单独弹，看着很难受。
- **到点强制落地**：`T >= DropDuration` 进待机分支后 `Height` 只由 `IdleBobAmplitude * 0.5 *
  (1 - cos)` 决定、`ScaleFactor = 1`，都不读曲线 → 曲线结尾没拉回 0 也不会悬空；
  `EndYaw` 仍取曲线在 `Duration` 处的值，保证自转接得上。
- 高度有 `FMath::Max(0.f, ...)` 夹住，曲线填负数也不会穿地。
- 网络：`SetReplicateMovement(false)`，位置不复制，服务器/客户端各自用同一公式算；
  `SetActorScale3D` 缩放整个 Actor，飞行段 `NearbySphere` 半径也会跟着缩到 0.6 倍，无影响。
- 基线曲线关键帧（X 秒 / Y）：

| 曲线 | 关键帧 |
|---|---|
| 高度 `Loot_DropHeightCurve` | (0,0) (0.22,1) (0.45,0) (0.53,0) (0.62,0.28) (0.73,0) (0.85,0)，Auto |
| 缩放 `Loot_DropScaleCurve` | (0,0.6) (0.45,1.0) (0.62,1.12) (0.85,1.0)，Auto |
| 自转 `Loot_DropSpinCurve` | (0,0) (0.85,360)，Linear |

- 高度曲线开头 Auto 切线是平的 → 看起来像「飘起来」；想起跳感就把首帧切线拉陡或加 (0.03,0.25)。

## 120.6 几个坑 / 注意点

- **Rider 不显示新建的 `.h/.cpp`**：必须跑 UBT `-projectfiles` 重新生成工程文件
  （`Intermediate/ProjectFiles/Aura.vcxproj(.filters)` 才会含新文件），再 Reload All from Disk。
- 待机浮动用 `0.5·(1 - cos)` 而不是 `sin`：`sin` 从 0 开始先往负方向走，进待机瞬间会瞬移。
- 高度/缩放曲线结尾要分别压到 0 / 1.0，否则进待机那一帧会跳一下（虽然被强制落地兜住）。
- 掉落物动画逻辑全在 `My_LootPickup.cpp` 的 `StartFall` / `Tick`，`InitPickup`、光柱、
  拾取逻辑都没动。

## 120.7 一句话总结

> **掉落表按「必掉池 + 进阶池 + 装备池 + 药水池」拆池，每池 1 抽就必出；图标用纯品红底 + `min(R,B)-G` 键抠图；
> 召唤 bug 多半是射线打到自己或组件 Auto Activate；掉落动画用 C++ Tick 写根节点整体动、曲线横轴按秒、
> 到点强制落地兜底不悬空。**
# 第 121 章 获得提示 UI（Client RPC 事件链）、GameMode/GameState/GameInstance 体系与拾取音效

## 121.1 这一章做了什么

第 120 章把掉落物本体（光柱 / 弹跳 / 图标 / 掉落表）做完了，这一章做「捡起来之后」的反馈，顺带复习了 UE 网络对象体系：
- 左侧「获得」提示：捡起后固定标题「获得」+ 逐行 图标 / 名称 / ×数量，连捡累加，停 3 秒整体淡出；
- C++ 新增事件链：服务器入包 → `ClientNotifyItemGained`（Client RPC）→ `OnItemGained`（蓝图事件）；
- 新增 `FMy_ItemGainEntry` 与共用查表 helper `FillItemDisplayInfo`；
- 蓝图：`My_WBP_ItemGainRow` / `My_WBP_ItemGainPanel` / `MY_BP_AuraController::OnItemGained`（懒创建）；
- 复习 GameMode / GameState / GameInstance / PlayerController / PlayerState 的端存在性与生命周期；
- 拾取音效：新增 `UMy_LootSoundStyle`（全局 DA）+ Controller 里 `PlaySound2D`，并用 Python 合成两个 WAV 备用。

## 121.2 左侧「获得」提示：为什么不能复用附近列表委托

- 附近列表 `OnNearbyLootChanged(Entries)` 是「附近地上还剩什么」的**全量状态快照**：
  走近加条目、走远 / 捡走删条目。捡起的瞬间物品 `Destroy` → `EndPlay` → `RemoveNearbyLoot`，
  在列表里是「删掉一条」，不是「新增一条」，也分不清是谁捡的。
- 它还是 `BlueprintImplementableEvent`，只服务于 `MY_BP_AuraController` 里的列表 UI。
- 所以左侧「获得」是**另一条独立事件流**：语义是「一次获得事件」，和右边列表互不影响。
- 结构选择：新建 `FMy_ItemGainEntry`（ItemId / DisplayName / Count / RarityColor / Icon，不带 Distance）
  而不是复用 `FMy_NearbyLootEntry`：前者是「事件」，后者是「世界状态」；以后两条 UI 各自加字段
  （列表加「能否拾取」、获得加「来源」）不会互相污染，蓝图里两个事件参数类型不同也不容易接错。
  重复的「查物品表填名字 / 颜色 / 图标」抽成 `AMy_Aura_Controller::FillItemDisplayInfo`，两处共用。

## 121.3 事件链：服务器 → Client RPC → Controller 蓝图事件

链路（只有服务器能判定「捡到」，客户端本地没有这个事件）：

1. `AMy_LootPickup::OnPickupSphereOverlap`（服务器，`!HasAuthority()` 直接 return）：
   `PlayerState->AddItem(ItemId, Count)` 成功后，`OtherPawn->GetController()` 拿到该玩家的 Controller，
   调 `AuraController->ClientNotifyItemGained(ItemId, Count)`，再 `Destroy()`。
2. `AMy_Aura_Controller::ClientNotifyItemGained_Implementation`（客户端执行）：
   填 `FMy_ItemGainEntry`（`FillItemDisplayInfo`）→ 播拾取音效 → `OnItemGained(Entry)`。
3. `OnItemGained` 是 `BlueprintImplementableEvent`：`MY_BP_AuraController` 里实现，
   懒创建 `My_WBP_ItemGainPanel` → `AddItem(Entry)`。

关键声明（`My_Aura_Controller.h`）：
- `UFUNCTION(Client, Reliable) void ClientNotifyItemGained(FName ItemId, int32 Count);`
- `UFUNCTION(BlueprintImplementableEvent) void OnItemGained(const FMy_ItemGainEntry& Entry);`

## 121.4 为什么附近列表本地直调、获得提示必须 Client RPC

- **附近列表**：`NearbySphere` 的 Overlap 在服务器和每个客户端**都会触发**；回调里用
  `AuraController->IsLocalController()` 过滤，客户端上本地角色的 Controller 就是本地 Controller，
  所以本地直接 `AddNearbyLoot`。数据也在本地：掉落物 Actor 已复制、`ItemId/Count` 已复制、
  物品表挂在 GameState 客户端也能查。→ 纯本地计算，零 RPC。
- **获得提示**：`OnPickupSphereOverlap` 第一行 `if (!HasAuthority() || bPickedUp || ...) return;`，
  只有服务器执行入包和 Destroy；客户端 Overlap 直接被挡掉，本地没有「捡到」这个事件。
  而且客户端不该自己判断（`bPickedUp` 防重、`PickupDelay`、是否真的入包都是权威逻辑）。
- RPC 方向语义：
  - `Server` RPC：客户端调 → 服务器执行；
  - `Client` RPC：**服务器调 → 该 Actor 的拥有者客户端执行**（PlayerController 的 owner 就是对应玩家连接）；
  - `NetMulticast`：服务器调 → 所有客户端都执行（广播）。
- Listen Server 主机自己捡：主机自己的 Controller 是本地 Controller，`Client` RPC 本地直接执行 `_Implementation`，
  不走网络，所以不用写特殊分支；远程客户端捡时服务器上不会执行 `_Implementation`，所以不会串屏。

## 121.5 蓝图实现（UI 侧）

- `My_WBP_ItemGainRow`（根 HorizontalBox）：
  `SizeBox(32×32) → IconImage`、`NameText`（Slot：Size=Fill、Horizontal=Fill、Vertical=Center、Padding Right 6）、
  `XText`（`×`）、`CountText`；函数 `SetData(Entry: My_ItemGainEntry)`：
  `SetBrushFromTexture(Icon, false)`、`SetText(DisplayName)`、`SetColorAndOpacity(RarityColor)`、`SetText(Count)`。
- `My_WBP_ItemGainPanel`：
  - 根 Canvas → `PanelRoot`（Border）：Anchor Min/Max 都 `(0, 0.58)`（单点锚在左侧中下）、
    Alignment `(0, 0)`、Position X=40、勾 Size To Content；Brush Color 半透明黑 `0,0,0,0.35`；
    Border 的 Padding 在 `Appearance → Content → Padding`（不是 Slot）。
  - `PanelRoot` → VerticalBox → 标题 Text「获得」（固定控件，不随行重建）+ `RowsBox`（VerticalBox）。
  - 变量：`RowClass`（`WBP_ItemGainRow` Class）、`FadeOutDelay=3.0`、`MaxRows=6`、
    `FadeOutTimer`（Timer Handle）、`bFadingOut`（bool）。
  - `FadeOutAnim`：`PanelRoot` 的 Render Opacity 轨道，0s=1.0 → 0.5s=0.0。
  - `AddItem(Entry)`：
    1. `IsAnimationPlaying(FadeOutAnim)` → true：`SET bFadingOut=false` → `StopAnimation`；
    2. `PanelRoot → SetRenderOpacity(1.0)`；`Self → SetVisibility(Visible)`；
    3. `CreateWidget(RowClass, GetOwningPlayer())` → `Cast to WBP_ItemGainRow` → `SetData(Entry)` →
       `RowsBox → AddChild`；子项数 > `MaxRows` 时 `GetChildAt(0) → RemoveFromParent`；
    4. `Clear and Invalidate Timer by Handle(FadeOutTimer)` →
       `Set Timer by Event(Event=OnFadeOutTimeout, Time=FadeOutDelay, Looping=false)` → `SET FadeOutTimer`。
  - `OnFadeOutTimeout`：`SET bFadingOut=true` → `Play Animation(FadeOutAnim)`。
  - Override `OnAnimationFinished(Animation)`：`Animation == FadeOutAnim AND bFadingOut` → true：
    `SET bFadingOut=false` → `Self → SetVisibility(Collapsed)` → `RowsBox → ClearChildren`。
  - `Event Construct` → `Set Visibility(Collapsed)`（初始隐藏）。
- `MY_BP_AuraController`：变量 `ItemGainPanel`（`WBP_ItemGainPanel`）；
  `Event OnItemGained(Entry)` → `Is Valid(ItemGainPanel)`：
  false 则 `CreateWidget(WBP_ItemGainPanel, Self) → AddToViewport(ZOrder=0) → SET ItemGainPanel`；
  汇合后 `ItemGainPanel → AddItem(Entry)`。

为什么懒创建而不是 BeginPlay：获得提示要「同一个实例」持续加行，但平时不显示；
懒创建少一个 BeginPlay 节点，且 `OnItemGained` 只在本地客户端执行（Client RPC），
**不需要 `IsLocalController` 判断**。掉落列表用 BeginPlay 是因为它常驻、回调里直接 `SetEntries` 没判空；
死亡 UI 是一次性弹窗，所以每次事件新建。

## 121.6 蓝图几个坑

- `Set Timer by Event` 的红色 `Event` 引脚**不能直接选已有的自定义事件**：
  右键 → `Create Event` 会生成一个 `Create Event` 节点（Object=self、Function 下拉 `Select Function...`），
  在下拉里选已有的 `OnFadeOutTimeout` 即可。
- `Set Timer by Event` 每次返回**新句柄**，不会自动清旧定时器 → 必须先
  `Clear and Invalidate Timer by Handle(FadeOutTimer)` 再设，并且顺序不能反（Clear 在 Set 后面会把刚设的清掉，
  表现就是「3 秒后不消失」）。
- `StopAnimation` 也会触发 `OnAnimationFinished` → 用 `bFadingOut` 标志区分「正常播完」和「被打断」，
  否则淡出到一半再捡会被清空行。
- 待机浮动 / 淡出用 `Render Opacity` 动画时，轨道加在 `PanelRoot`（Border）上，不要加在 Canvas 上。
- 锚点定位：Anchor 决定「锚在屏幕哪个相对位置」，Position 是偏移，Alignment 决定哪个角对齐锚点；
  `Anchor (0,0.58) + Alignment (0,0)` = 面板左上角在屏幕左侧 58% 高度处向下长。
- `Border` 上色用 `Brush Color`（`Brush` 是画刷资源本身，不用动）；Border 的 `Padding` 在 `Appearance → Content`。

## 121.7 GameMode / GameState / GameInstance 体系复习

| 类 | 服务器 | 客户端 | 生命周期 | 放什么 |
|---|---|---|---|---|
| `UGameInstance` | 有（一份） | 有（一份，不复制） | 进程启动 → 退出，跨地图 | 跨图数据：登录/选角、设置、存档入口 |
| `UWorld` | 有 | 有 | 每张图一份，切图重建 | 装所有 Actor |
| `AGameModeBase` | **有** | **没有** | 跟 World | 服务器规则：出生、重生、胜负、掉落表 |
| `AGameSession` | 有 | 没有 | 跟 World | 登录 / 匹配 / 踢人 |
| `AGameStateBase` | 有（复制源） | 有（复制） | 跟 World | 全局状态 + 客户端要读的配置；`PlayerArray` |
| `APlayerController` | 每个玩家一个 | **仅本地自己** | 登录 → 退出（重生不换） | 输入、RPC、UI / 相机管理 |
| `APlayerState` | 每个玩家一个 | 全部（复制） | 登录 → 退出（重生不换） | 玩家数据：等级、背包、ASC |
| `APawn / ACharacter` | 所有角色 | 所有（复制） | 重生重建 | 移动、碰撞、外观、动画 |
| `AHUD / UUserWidget` | 不该创建 / 主机本地 | 本地 | 跟 PC / 按需 | 本地表现 |
| `ULocalPlayer` | Dedicated 没有 | 每个本地玩家一个 | 进程级（GameInstance 下） | 本地玩家入口 |

- 四种模式：Standalone 单机（只有服务器世界 + 本地玩家）、Listen Server（一个进程 = 服务器世界 + 主机本地客户端世界）、
  Dedicated Server（纯服务器，没有 LocalPlayer / HUD）、Client（没有 GameMode）。
- 这就是「客户端要读的配置必须放 GameState」的原因：远程客户端上没有 GameMode 实例；
  单机和主机自己跑时看不出来，一连客户端就露馅。
- 你项目现状：`LootTable` 在 GameMode（只有服务器 `RollLoot` 用）；`ItemTable` / `LootBeamStyle` /
  `LootAnimStyle` / `LootSoundStyle` 在 GameState（客户端表现要读）。
  想把配置统一到一处，可以把 `LootTable` 也挪到 GameState（改 4 处），GameMode 只留纯规则。

## 121.8 拾取音效：全局 DA + 程序合成 WAV

- 新增 `UMy_LootSoundStyle`（`My_AbilitySystem/Data/My_LootSoundStyle.h`）：
  `bEnablePickupSound` 总开关、`PickupSound`（`USoundBase`）、`PickupVolume`、`PickupPitchMin/Max`（0.95~1.05 随机音高）。
- `My_GameState.h` 加 `LootSoundStyle`（BP_MyGameState 类默认值里配一次）；
  `AMy_Aura_Controller::ClientNotifyItemGained_Implementation` 里读它并
  `UGameplayStatics::PlaySound2D(this, Sound, Volume, Pitch)` —— 客户端本地 2D 音效，只给捡到的人听，
  主机自己捡也在本地执行；DA 为空或没配音效就静默。
- 项目原有 `Content/Assets/Sounds` 只有药水类（Potion 的 Spawn / Consume / HitGround，带玻璃瓶感）
  和 UI 类（ButtonClick / Hover / Cancel / Unlock_Skills），没有材料拾取音。
- 用 Python 标准库 `wave` 合成两个 WAV（放 `D:/UE5 Project/Aura_Sounds/`，仓库外）：
  - `SW_Pickup_Chime.wav`：0.42s，E6 1318.5Hz + 五度 + 八度泛音，指数衰减 + 6ms 噪声 click，清脆「叮」；
  - `SW_Pickup_Pop.wav`：0.22s，520→1150Hz 快速上滑 + 短衰减，短促「啵」。
  用户选 Pop 导入 `Content/Assets/Sounds/Loot/` 配到 `DA_LootSoundStyle → PickupSound`。
- 以后要按稀有度分音效：DA 加按稀有度映射（或物品表加 `PickupSound` 字段），C++ 按 `Rarity` 选即可。

## 121.9 一句话总结

> **「附近列表」是本地状态快照（两端各自算、本地直调），「获得提示」是服务器权威事件（只有服务器能判定，必须 Client RPC 发给拥有者）；
> Client RPC 只能服务器调、只在拥有者客户端执行，Listen Server 主机自己捡是本地直接执行；
> UI 常驻面板用懒创建 + 一个 Timer 重置计时 + `bFadingOut` 标志防 StopAnimation 误触发；
> 客户端要读的全局配置放 GameState，GameMode 只在服务器存在；音效用 `PlaySound2D` 在客户端本地播。**

# 第 122 章 闪避跑通：Shift 输入重构、双 Commit 坑、Tag 配置与排查方法论

## 122.1 这一章做了什么

- 把旧的「Shift + 左键攻击」逻辑全删掉，Shift 只做闪避：`MY_IA_SHIFT`（Boolean，IMC 映射 LeftShift / RightShift）
  → `My_DA_InputConfig` 加 `MY_IA_SHIFT → My_InputTag.Dodge` → `My_GA_Dodge.StartUpInputTag = My_InputTag.Dodge`。
- `My_Aura_Controller` 三个输入入口重构：抽出 `IsLMBInput()` 和 `HandleClickToMove()`，
  统一成「Block 检查 → 只有左键点地走特例 → 其余一律转发 ASC」。
- 修掉闪避一直放不出来的真正原因：**`Super::ActivateAbility` 会替你 Commit 一次，导致冷却被提交两遍**。
- 修正 `My_GA_Dodge` 蓝图里填错的 `Activation Owned Tags`（`My_State.Invulnerable` → `My_State.Dodging`）。
- 验证结果：按 Shift 角色冲出，0.10s 后挂无敌帧 GE，0.6s 时间轴到点结束，冷却 0.8s。

## 122.2 Shift 闪避输入链（从按键到 GA 激活）

| 环节 | 位置 | 配的东西 |
|---|---|---|
| InputAction | `MY_IA_SHIFT` | Value Type = Boolean |
| InputMappingContext | `IMC_Aura` | `MY_IA_SHIFT` → LeftShift / RightShift |
| InputConfig | `My_DA_InputConfig` | AbilityInputActions 加一行 `MY_IA_SHIFT → My_InputTag.Dodge` |
| GA | `My_GA_Dodge` | `StartUpInputTag = My_InputTag.Dodge` |
| ASC | `AddAlwaysGivenActives` | 按 `StartUpInputTag` 给 spec 打 `DynamicAbilityTags` |

- InputTag 是「逻辑槽位名」不是「物理键名」，所以不用为了 Shift 去改 Tag 名字；以后要加手柄 RB 闪避，
  只是 IMC 里再映射一条到同一个 `MY_IA_SHIFT`。
- `AbilityInputTagPressed` 只负责标记 + 广播（技能已在跑时）；**真正尝试激活在 `AbilityInputTagHeld`**
  （每帧 TryActivateAbility，冷却一结束就自动放出来），外加 `bEnableInputBuffer` 的 0.15s 输入缓冲兜住快速点按。

## 122.3 控制器输入三入口重构

原来 Pressed / Held / Released 里各写一遍「是不是左键」的判断，现在统一：

```cpp
bool AMy_Aura_Controller::IsLMBInput(const FGameplayTag& InputTag) const
{ return InputTag.MatchesTagExact(My_InputTag_LMB); }

void AMy_Aura_Controller::AbilityInputTagPressed(FGameplayTag InputTag)
{
    if (Block_InputPressed) return;
    if (IsLMBInput(InputTag)) { bTargeting = (ThisActor != nullptr); bAutoRunning = false; }
    ASC->AbilityInputTagPressed(InputTag);          // 所有键（含左键）都转发
}
```

- `Held` / `Released` 里只有「左键 && !bTargeting」走点击移动特例，其余直接 `return` 掉不转发；
- 点地寻路那段抽成 `HandleClickToMove()`，`if (NavigationPath == nullptr) return;` 提前返回，
  `FollowTime / bTargeting` 的重置留给调用方。
- 之前删掉的东西：`ShiftAction`（UInputAction*）、`bShiftKeyDown`、`ShiftPressed()`、`ShiftRelease()`，
  以及 `SetupInputComponent` 里那两行 Shift 绑定（现在只剩 MoveAction 和 BindAbilityAction）。

## 122.4 双 Commit 坑（本章重点）

**现象**：按 Shift 有 `My_CoolDown.Dodge` 冷却标签，但角色不动、`My_State.Dodging` 看不到、
所有 `[Dodge]` 日志一条都没有。

**排查到的铁证**：

```
[Dodge] 0 Commit 失败 | CheckCooldown=0 CheckCost=1 | CooldownTags=(My_CoolDown.Dodge)
        | 剩余冷却=0.80 | CostGE=None | Owned=(My_State.Dodging, My_CoolDown.Dodge)
```

每次失败时「剩余冷却」都恰好是 0.80s（冷却时长本身），说明冷却 GE 是**这次激活刚刚挂上去的**。

**根因**：`UGameplayAbility::ActivateAbility` 的 `else` 分支（`GameplayAbility.cpp:742-752`）：

```cpp
else
{
    // Native child classes may want to override ActivateAbility and do something like this:
    // Do stuff...
    if (CommitAbility(Handle, ActorInfo, ActivationInfo))   // ← 这行不是注释，是真代码
    {
        // Then do more stuff...
    }
}
```

- 蓝图**没有实现** `ActivateAbility` 事件（`bHasBlueprintActivate == false`）时，基类走 `else`，
  **基类自己会 `CommitAbility` 一次**；有实现时走 `K2_ActivateAbility()`，不会 Commit。
- 我的 C++ 又写了一遍 `CommitAbility` → 第二次 `CheckCooldown` 发现基类刚挂的 0.8s 冷却 → 失败 →
  `EndAbility` → 位移 / 无敌帧 / 时间轴全都不执行。
- 这也解释了「之前某次能看到『过了空指针检查』」——那次蓝图 Activate 事件生效，基类走了另一个分支。

**修法**：C++ 原生 GA 的 `ActivateAbility` **不要调 `Super::ActivateAbility`**，冷却 / 消耗自己提交一次：

```cpp
void UMy_AuraDodgeAbility::ActivateAbility(...)
{
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo)) { EndAbility(...); return; }
    ...
}
```

- 其他 My_ 技能（`My_AuraProjectileSpell`、`My_AuraPassiveAbility`）虽然调了 Super，但自己没再 Commit，
  所以不受影响——它们靠蓝图 Event ActivateAbility 里的 CommitAbility 节点。
- 教训：**「调了 Super 又自己 Commit」= 双提交**；要么全交基类 / 蓝图，要么全自己来。

## 122.5 Tag 配置：Activation Owned Tags 别填错

`My_GA_Dodge` 的 Class Defaults（构造函数里读不到 native tag，只能在蓝图配）：

| 容器 | 内容 |
|---|---|
| Activation Owned Tags | `My_State.Dodging` |
| Activation Blocked Tags | `My_State.Dead`、`My_State.Dodging`、`My_State.HitStun` |
| Cancel Abilities with Tag | `My_Abilities.Fire.FireBolt`、`My_Abilities.Fire.FireBlast`、`My_Abilities.Lighting.Electrocute`、`My_Abilities.Arcane.ArcaneShards` |
| Block Abilities with Tag | 同上四个 |
| Ability Tags | 留空（`SaveAbilitiesTo` 会把带 AbilityTag 的当技能树技能存档） |

- 之前错把 `My_State.Invulnerable` 填进 `Activation Owned Tags`：那会让**整个闪避（前摇 + Active + 后摇）都无敌**，
  完美闪避的判定窗口被拉成全程。无敌帧只能由 `My_GE_Dodge_Invulnerable` 在 `OnActiveBegin()`（0.10s）挂，
  Duration 覆盖成 `ActiveTime`（0.30s），到期自动摘。
- 时间轴回顾：Startup 0.10s → Active 0.30s（无敌帧）→ Recovery 0.20s；CancelWindow 0.42s；冷却 0.8s。

## 122.6 排查方法论（这次最值钱的部分）

1. **`UE_LOG(LogTemp, Warning, ...)` 在本项目日志里不出现**，改 **Error 级**才写进 `Saved/Logs/Aura.log`。
   以后排查直接用 Error 级，或者读日志文件，别让用户反复截图。
2. **屏幕消息用固定 Key**（`GEngine->AddOnScreenDebugMessage(Key, Time, Color, Msg)`）：
   同一步独占一行、反复覆盖，**跟消息先后顺序无关**；用 `-1` 每次追加，多了以后很难判断是哪一次激活。
3. **看 DLL 时间戳**：`Source` 比 `Binaries/Win64/UnrealEditor-Aura-Win64-DebugGame.dll` 新 = 新代码没编译；
   改了 C++ 还要**关掉编辑器重开**，否则跑的还是旧 DLL（Live Coding 没生效时）。
4. `showdebug abilitysystem` 的 `Owned Tags`：开局为空可以排除「Tag 一直挂着没清」；
   激活瞬间能看到 `ActivationOwnedTags` 是否被加上。
5. 排查顺序：**先证明「有没有进这个函数」→ 再证明「哪一步的分支走偏」**，不要一上来猜业务逻辑。
6. 一个反直觉的点：`CommitAbility` 返回 false 时 `FailedTags` 可能是空的——
   `Ability.ActivateFail.Cooldown/Cost` 这两个 Tag 项目里没注册，塞不进容器；
   要自己调 `CheckCooldown` / `CheckCost` / `GetCooldownTimeRemaining` 看具体是哪一项。

## 122.7 为什么「完美闪避」很难测

- 完美闪避的判定是：**伤害已经打到你身上，但被无敌帧 GE（`My_State.Invulnerable`）挡掉了** →
  `My_ExeCalc_Damage` 的无敌帧早退分支发现目标同时有 `My_State.Dodging` → 发 `My_Event.PerfectDodge`。
- 现在闪避是 `LaunchCharacter` 位移（`DodgeDistance` 配成 600，初速 2000 cm/s），**一按就冲出长矛碰撞体**：
  根本没被命中 → 没有伤害结算 → 自然没有完美闪避事件。「闪出去了」≠「完美闪避」，只是「没被打中」。
- 所以测法要改：
  1. 临时把 `DodgeDistance` 改成 0（或把 `ActiveTime` / 无敌帧调长到 0.6s）先验证判定链路；
  2. 站在哥布林长矛攻击范围内，等它戳到的一瞬间按 Shift（无敌帧 0.10~0.40s，要在戳中前 0.1s 左右按）；
  3. 在 `My_ExeCalc_Damage` 的无敌帧早退分支打一条 Error 日志，确认是否真的进过；
  4. `My_GC_PerfectDodge` 的 `OnExecute` 现在还是空的，所以「没有提示」是正常的，接上特效 / 音效才有反馈。
- 哥布林的伤害判定在长矛尖端的碰撞体上（蒙太奇期间才开启），所以「什么时候算被打中」取决于长矛动画，
  这也是时机难卡的原因；明天先用「位移归零」把判定跑通，再调时机。

## 122.8 一句话总结

> **C++ 原生 GA 里不要同时调 `Super::ActivateAbility` 又自己 `CommitAbility`——蓝图没实现 Activate 事件时基类会替你 Commit，第二次必撞自己刚挂的冷却；`Activation Owned Tags` 只放 `My_State.Dodging`，无敌帧只能由 GE 在 Active 段挂；排查用 Error 级日志 + 固定 Key 屏幕消息 + DLL 时间戳；完美闪避要求「被打中但被无敌帧挡掉」，闪出去没被打中是不会触发的。**

# 第 123 章 完美闪避反馈：音效分层与子弹时间（本地慢动作）及 Static Cue 的坑

## 123.1 这一章做了什么

- 完美闪避的反馈链补上了：**音效**和**子弹时间（本地慢动作）**，都是在 `My_GC_PerfectDodge` 这个 Cue 里触发，逻辑落到 `MY_BP_AuraController`。
- 音效：纯 Python（无 numpy，只用 `wave` / `array`）合成了三段 WAV，放在 `Content/Assets/Sounds/Abilities/Dodge/`：
  - `SFX_PerfectDodge.wav`（1.7s）：扫频 whoosh（240→2900→650Hz）+ sub drop（160→44Hz 指数衰减）+ 非谐波水晶 chime（6 个泛音 1864~7458Hz 微失谐）+ click + Schroeder 混响（4 comb + 2 allpass），归一化峰值 0.89。
  - `SFX_Dodge.wav`（0.6s）：普通闪避的扫频风声 + 低频布料噪声 + 轻混响，峰值 0.82。
  - `SFX_PerfectDodge_Layer.wav`（1.6s）：**分层版**，去掉 whoosh，只留 chime + sub drop，专门叠在普通闪避音效之上。
- `Config/DefaultGameplayTags.ini` 新增 `GameplayCue.My_Dodge`（普通闪避 Cue `My_GC_Dodge` 已建蓝图，接入收尾留给明天）。
- 子弹时间已跑通，但中间踩了 4 个跟 GAS / 蓝图机制强相关的坑，**坑比实现本身更值得记**。

## 123.2 普通闪避音 + 完美闪避音会不会重叠

- 会。`DodgeCueTag` 在 `ActivateAbility` 按下那一刻 `ExecuteGameplayCue`，`PerfectDodgeCueTag` 在 `OnPerfectDodgeEvent`（擦身判定命中那一刻）才触发，两段在时间上重叠。
- `SFX_Dodge` 的 RMS 每 0.1s：0.221 → 0.092 → 0.021 → 0.005，前 0.3s 最响。
- 三方案：A 普通闪避不播音（只留完美闪避）；B **分层**（普通闪避播风声 whoosh，完美闪避只叠 chime + sub drop 的分层版）；C 完美闪避触发时把普通闪避音停掉/压低（ducking）。
- 选 B：`My_GC_Dodge` 播 `SFX_Dodge`，`My_GC_PerfectDodge` 改用 `SFX_PerfectDodge_Layer`（还没导入替换）。

## 123.3 时间膨胀机制（源码依据）

| 项 | 源码 | 结论 |
|---|---|---|
| `AWorldSettings::TimeDilation` | `WorldSettings.h:761` `UPROPERTY(transient, replicated)`；`WorldSettings.cpp:300` `DOREPLIFETIME` | 服务器改会**复制给所有客户端** |
| 世界每帧怎么用它 | `LevelTick.cpp:1374` `DeltaSeconds *= Info->GetEffectiveTimeDilation()` | 所有 Actor tick 的 DeltaTime 都被缩放 |
| 网络是否受影响 | `LevelTick.cpp:1672` `BroadcastTickFlush(RealDeltaSeconds)`（注释 undilated） | 网络 flush 用真实时间，**不受慢动作影响** |
| `AActor::CustomTimeDilation` | `Actor.h:617`（不复制）；`Actor.h:4220` `ExecuteTickHelper`：`DeltaTime * MyOwner->CustomTimeDilation` 作用到所有组件 | 只改本进程该 Actor 的倍率，服务器和客户端各自独立 |

- **实际倍率 = 世界倍率 × CustomTimeDilation**。
- 想「世界 0.3、自己正常」→ 给本地玩家 Custom 设 `1 / 0.3 = 3.3333`。

## 123.4 子弹时间方案选型与权限模型

三种做法：

1. **3.1 全服慢动作**：直接 `Set Global Time Dilation(0.3)`。单机完全够；Listen Server 下服务器世界时间被改 → 复制给全服，所有玩家一起慢。
2. **3.2 全客户端本地慢**：所有客户端各自改本地世界 0.3 + 各自给本地玩家补 Custom。能做出「只有闪避者觉得快」，但改的是每个进程的世界，复杂。
3. **3.2 简化版（本方案 X，采用）**：**只在闪避者所在客户端进程**做慢动作：本地 `Set Global Time Dilation(0.3)` + 本地玩家 `Set Custom Time Dilation(3.3333)` + Timer 0.075s 后恢复 1.0 / 1.0。**服务器和其他客户端完全不碰**。

### 为什么只改本地不会出问题：谁模拟、谁预测

| 角色 | 服务器进程 | 客户端 A 进程 | 客户端 B 进程 |
|---|---|---|---|
| 玩家 A 角色 | Authority 模拟 | **AutonomousProxy 本地预测** | SimulatedProxy 收复制 |
| 玩家 B 角色 | Authority 模拟 | SimulatedProxy 收复制 | **AutonomousProxy 本地预测** |
| 敌人（哥布林） | Authority 模拟 | SimulatedProxy 收复制 | SimulatedProxy 收复制 |

- 客户端 A 本地世界里，**只有自己的角色是「两边各模拟一份」**，所以世界倍率只有它是服务器 × 本地两套不一致 —— 给它补 `CustomTimeDilation(3.3333)` 把本地倍率拉回 1.0，就和服务器一致了，不会橡皮筋。
- 敌人 / 其他玩家在自己屏幕上是 **SimulatedProxy**：`SimulatedTick` 只按复制过来的位置插值、`SmoothClientPosition` 平滑（约 0.1s 追平）。慢动作 0.25s 内它们只是「在 A 屏幕上看起来慢了点」，服务器上它们照跑。
- **会不会闪跳 / 闪退**：不会闪退。A 屏幕上其他角色落后服务器的距离 ≈ 速度 × 0.175s（慢动作 0.25s 里少走的部分），恢复后用约 0.1s 平滑追回来；只有特别快的投射物可能有一小跳。

### `Get Player Controller(PlayerIndex)` 的 0 是什么

- `GameplayStatics.cpp:312`：先遍历 `GameInstance->GetLocalPlayers()`（本地玩家 PC），再遍历 `GameState->PlayerArray`（远程 PC，仅服务器端能拿到），最后 `PlayerControllerIterator` 兜底。
- **index 0 = 本进程的主本地玩家**，不是「网络里第 0 号玩家」。只有分屏 / 一台机器多个本地玩家（魂斗罗式）时才有 index 1、2 的本地玩家（`CreatePlayer` 创建）。
- 注释里说 `Get Player Character` 取 PC 的 Pawn、非 `ACharacter` 返回 null 就是这个意思。

### Timer 为什么填 0.075 而不是 0.25

- `Set Timer by Event` 走**世界时间**：`LevelTick.cpp:1576` `TimerManager->Tick(DeltaSeconds)` 里的 DeltaSeconds 已经被膨胀过。
- 真实想持续 0.25s → 世界慢 0.3 倍 → Timer 要填 `0.25 × 0.3 = 0.075`。
- 通用公式：**Timer 值 = 想要的真实秒数 × 当前世界倍率**。Timer 回调本身在同一调用栈里触发，回调里 `GetWorld()` 在 PC 上永远有效（这点见 123.5 的坑 2）。

## 123.5 蓝图踩坑四连（本章最值钱的部分）

### 坑 1：只勾 Pure 不勾 Const → 连上 Branch 就报错

报错：`Function ... can modify state and cannot be called on 'self' because it is a read-only Target in this context`。

- `CallFunctionHandler.cpp:398`：`bIsNonConstFunction = !HasAnyFunctionFlags(FUNC_Const|FUNC_Static)` —— 判断的是 **Const 标志**，不是 Pure 标志。
- Pure 复选框只设 `FUNC_BlueprintPure`；`Const` 复选框才设 `FUNC_Const`。
- **`Const` 在 Details 面板被折叠进 `▶ Advanced`**（`BlueprintDetailsCustomization.cpp:4049` 的 `AddCustomRow(..., true)`），所以一开始找不到。
- 纯节点悬空不被编译，所以「不连 Branch 正常，一连就报错」——连到条件上才触发编译。

### 坑 2：`Accessed None`（Static Cue 的 `GetWorld()` 在 Timer 回调里是 null）

报错：`Accessed None trying to read property CallFunc_GetPlayerCharacter_ReturnValue` / `Set CustomTimeDilation`，结果子弹时间恢复不了。

- 原因：Static Cue 的蓝图节点跑在 **CDO** 上（日志里 `Default__My_GC_PerfectDodge_C`），它不在场景里。
- `UGameplayCueNotify_Static::GetWorld()` 返回 `UGameplayCueManager::GetCachedWorldForGameplayCueNotifies()` → 静态 `CurrentWorld`：
  - `GameplayCueManager.cpp:205` 在 `RouteGameplayCue` 里设成 `TargetActor->GetWorld()`，`:228` 函数结束置回 `nullptr`。
  - 所以 **`GetWorld()` 只在 OnExecute 这次调用栈里有效**；Timer 回调在几十毫秒后的另一帧执行，`CurrentWorld` 已是 null。
  - 于是回调里 `Get Player Character` 拿 null、`Set Global Time Dilation`（World Context 无效）静默失效。

### 坑 3：函数图里没有 `Add Custom Event`

- 在 EventGraph 从 `Set Timer by Event` 的 Event 引脚拖出来有 `Add Custom Event...`（`BlueprintEventNodeSpawner.cpp:118` 的菜单名），在 `OnExecute` 函数图里没有。
- 原因：**Custom Event 只能定义在 EventGraph（Ubergraph）**，它是图的入口节点；函数图的入口只有 `FunctionEntry`，不能放事件节点（`BlueprintEditor.cpp:5759` 明文 `"cannot be placed in function graph"`）。
- 正确做法：事件建在 EventGraph，函数图里从 Event 引脚搜索选择**已有的那个事件**（或者直接用 `Set Timer by Function Name` 填字符串函数名，但改名不会自动同步，不推荐）。

### 坑 4：`Variable 'CachedPlayer' is read-only within this context`（最隐蔽）

- 现象：`OnExecute` 图里写 `Set CachedPlayer` 就报只读；把写变量挪进 `ApplyBulletTime` 函数再被 `OnExecute` 调用，又会报「非 const 函数不能在只读 self 上调用」。
- 根因：**`GameplayCueNotify_Static::OnExecute` 在 C++ 里就是 `const` 函数**（`GameplayCueNotify_Static.h:44`）：

  ```cpp
  bool OnExecute(AActor* MyTarget, const FGameplayCueParameters& Parameters) const;
  ```

  蓝图 override 之后，整个 `OnExecute` 图都是 **const 上下文**（`self` 只读）：
  - `Set` 成员变量 → `VariableSetHandler.cpp:110` 报 `read-only within this context`（注意变量本身并没有勾 BlueprintReadOnly）；
  - 调 `self` 上的非 const 函数（包括自己写的普通蓝图函数、Custom Event）→ `CallFunctionHandler.cpp:417` 报 `can modify state ... read-only Target`。
  - 而调别的对象的非 const 函数（Target 是别的 Actor）不受限制。

## 123.6 最终落地结构（职责分离）

Static Cue 定位是**无状态、纯表现**，所以把「有跨帧状态的慢动作」挪到 PlayerController：

- `My_GC_PerfectDodge`（Static）`OnExecute` 只留：
  - `Play Sound 2D`（音效）；
  - `ShouldApplyBulletTimeLocally`（Pure + Const 都勾）：`Is Standalone OR (NOT Is Server AND 本地玩家有 My_State.Dodging)`；
  - `Branch` → True → `Get Player Controller(0)`（World Context 用 self，此刻有效）→ `Cast to MY_BP_AuraController` → 调用 Custom Event `ApplyPerfectDodgeSlowMo`。
- `MY_BP_AuraController`（真 Actor、非 const、`GetWorld()` 永远有效）的 **EventGraph** 里两个 Custom Event：
  - `ApplyPerfectDodgeSlowMo`：`Set Global Time Dilation(0.3)`（World Context = self）→ `Set Custom Time Dilation(3.3333)`（Target = `Get Controlled Pawn`）→ `Set Timer by Event(0.075)` 绑定 `EndPerfectDodgeSlowMo`。
  - `EndPerfectDodgeSlowMo`：`Set Global Time Dilation(1.0)` + `Set Custom Time Dilation(1.0)`（同样 World Context = self / Target = Controlled Pawn）。
- **不需要 `CachedPlayer` 变量了**，因为回调的 self 就是 PC，`GetWorld()` 一直有效。

## 123.7 Listen Server 下的行为与取舍

| 模式 | NetMode | Is Standalone | Is Server | 是否触发子弹时间 |
|---|---|---|---|---|
| Standalone | `NM_Standalone` | true | true（无 NetDriver 时 `IsServer` 默认 true） | ✅ 靠 OR 左边 |
| ListenServer 主机（Number=1） | `NM_ListenServer` | false | true | ❌（`NOT IsServer` 为 false） |
| ListenServer 客户端（Number=2） | `NM_Client` | false | false | ✅ 看本地玩家有没有 `My_State.Dodging` |

- `Is Standalone`（`UKismetSystemLibrary::IsStandalone`）判 `NetMode == NM_Standalone`；`Is Server`（`UWorld::IsServer`）无 NetDriver 返回 true、有 NetDriver 问 NetDriver。
- **主机为什么补不了**：主机没有「本地那一份角色」，它的角色就是服务器 Authority 那份（和客户端的 AutonomousProxy 不同）。主机改 Global 会复制全服；只给自己 Custom 3.3333 而不慢世界 → 只是自己 3.33 倍速（连动画、冷却、闪避距离都放大），不是子弹时间。
- 结论：**ListenServer 下主机没有子弹时间是结构性取舍**，演示用 Standalone 或客户端窗口，笔记/文档写明即可。
- 顺带理解：PIE 单机秒进是因为一个进程一个世界、不走连接；ListenServer 是**两个进程各自加载一份地图** + 网络握手 + 服务器 `PostLogin`/`RestartPlayer` spawn Pawn 再复制，所以会停在 `Waiting for players to load the map...`，且客户端刚连上时 `Get Player Character(0)` 可能还是 null。

## 123.8 一句话总结

> **子弹时间在本地客户端做（世界 0.3 + 本地玩家 Custom 3.3333 + 按世界倍率折算的 0.075s Timer），只碰本地预测角色所以不橡皮筋，ListenServer 主机端不做是合理取舍；Static Cue 的 `OnExecute` 是 C++ `const`（存不了任何成员变量）且 `GetWorld()` 只在 `OnExecute` 调用栈内有效（Timer 回调里为 null），所以带跨帧状态的逻辑必须放到真正的 Actor（这里是 PlayerController）上，Custom Event 只能建在 EventGraph；纯函数要 Pure + Const 同时勾。**

## 124. 完美闪避视听反馈闭环收尾（后处理暗角 + Niagara 拖尾迭代复盘 + 单帧/窗口判定辨析）

## 124.1 这一章做了什么

- 把完美闪避的视听反馈链补齐：音效（`SFX_PerfectDodge_Layer`）+ 本地子弹时间（世界 0.3 + 本地玩家 Custom 3.3333，放 `MY_BP_AuraController`）+ 后处理材质暗角/冷色调（`AddOrUpdateBlendable` / `RemoveBlendable`，慢动作开始加、Timer 回调里移除）+ GameplayCue 触发 Niagara 拖尾 `NS_PerfectDodgeTrail`。
- Cue（`My_GC_PerfectDodge`）里用 `Spawn System at Location` 生成系统资产（**Niagara System 才能直接 Spawn，Emitter 资产不能单独生成到世界**），勾 `bAutoDestroy` / `bAutoActivate` 防残留；`Location` / `Rotation` 由 `Parameters` 算出。
- 拖尾形态经历了多轮迭代（Ribbon 光带 → Velocity Aligned 光丝扇面 → M_SoulGlow 圆点 Box → 负 X 反甩 → A-B 中点正向流 → 柔光圆/细线调整），最终**保留一版可用的拖尾收工，不再在粒子参数上死磕**。本章把踩过的确定性原理沉淀下来，美术参数细节不再追。

## 124.2 贴图 / UV / 材质 / 特效的关系 & 5.2 Additive 的真实公式（源码核实）

- 分工一句话：**贴图（Texture）是静态像素颜色表；UV 是表面/面片上每个像素查贴图的坐标（0~1）；材质（Material）是对每个像素算一次的数学公式（用 `Texture Sample` 查贴图，用 `Particle Color` 读粒子数据）；特效（Niagara）负责生成/移动一堆小面片（或条带），每个面片套上材质去渲染。**
- 为什么粒子爆炸不是一出生就贴上爆炸图：模拟线程先算完这一帧粒子的位置/寿命/尺寸/颜色，渲染器（Sprite / Ribbon Renderer）再按这份数据把面片摆到对应世界位置并交给材质画像素。

- **纠错记录：UE 5.2 里 Additive 的 `Opacity` 引脚也是亮白激活的**，不是灰的。
  - 源码依据 1：`Material.cpp` 的 `IsPropertyActive_Internal` 里 `MP_Opacity` 的 Active 条件是 `(bIsTranslucentBlendMode && !IsModulateBlendMode(BlendMode)) || ...`，5.2 中 Additive 属于 Translucent BlendMode，所以 `Opacity` 保持激活（刚改 Blend Mode 没点 `Apply` 时引脚颜色是旧的，点 `Apply` 才刷新）。
  - 源码依据 2：`BasePassPixelShader.usf` 的 Additive 分支：`Out.MRT[0] = half4(Color * Fogging.a * Opacity, 0.0f);` → **屏幕最终色 = 背景 + (Emissive Color × Opacity)**。
  - 所以 Opacity 在 Additive 下是**亮度缩放器**，不是普通半透明遮挡；粒子黑色部分 `+0` 不改变背景（黑=透明），不需要连 Opacity 也能靠颜色黑隐。
  - **淡出两种写法二选一**：① `Opacity` 留空（默认 1.0），把 `Particle Color.A` 乘进 `Emissive Color`（推荐）；② `Emissive` 不乘 A，`Particle Color.A` 单独连 `Opacity`。两边同时用会算成 α² 导致中段过暗；`Opacity` 是单通道标量，绝不能把 `Particle Color` 的 `RGBA`（float4）直接连进去。

## 124.3 Niagara 编辑器（5.2）实测结论

- **加发射器入口**：在 `System Overview` 网格空白处按 **`E`** 或右键 `Add Emitter...`（不是左上 `Parameters` 面板，那是属性查看器）。
- **不要选 `Create an empty emitter`**：源码 `NiagaraSystemViewModel.cpp` 的 `AddEmptyEmitter` 创建的是零模块、零渲染器的空壳（没有 `Initialize Particle`、没有 `Particle State` 寿命销毁、没有 `Solve Forces and Velocity` 速度积分，粒子不动也不会死）。要用模板选 **`Fountain`**（自带完整出生/寿命/速度/渲染栈，不用即可禁用某模块但别删 `Solve Forces and Velocity` 和 `Particle State`）。
- **5.2 参数名对齐**：
  - `Initialize Particle`（V2）里**没有初速度设置**，初速度只由 `Add Velocity` 模块写（`Velocity Mode` = `Linear` / `From Point` / `In Cone`；`Rotation Coordinate = Local` 表示按发射器本地坐标旋转速度向量）。
  - `Sprite Size Mode` 下拉里固定非等比宽高叫 **`Non-Uniform`**（不是旧名 `Custom`），随机非等比是 `Random Non-Uniform`；选 `Non-Uniform` 后生效的是 **`Sprite Size`（X/Y）**，改 `Uniform Sprite Size` 不生效。
  - `Shape Location` 选 **`Box / Plane`** + `Box / Plane Mode = Box`：尺寸参数是 **`Box Size`**；`Box Midpoint` 默认 `(0.5, 0.5, 0.5)` 是盒内相对比例位置，**不是厘米偏移**（往上抬盒子用蓝图生成 `Location` 的 Z 或模块 `Offset`）。
  - 堆栈自上而下执行：橙色 Emitter 组管发射器本身，绿色 `Particle Spawn` 出生时跑一次、`Particle Update` 每帧每颗粒子跑（力模块必须在 `Solve Forces and Velocity` **上面**才生效），红色 `Render` 放渲染器。
- **材质长相决定粒子长相（连踩三个材质坑）**：
  - `M_SoulGlow` 内部是 `SphereMask` + `TwoSidedSign` 等做的球体边缘光，贴在普通粒子上画出来是一弯一弯的**月牙形边缘光**，不是圆点。
  - `M_DodgeTrail` 只连 `Particle Color × Constant` 不接贴图/遮罩时，输出的是**纯色无柔边方块**（方形硬边）。在材质里搜 `Distance` 容易误搜到距离场算子 `DistanceField_Union`；算 UV 离中心距离应写 `Length(TexCoord - 0.5)`，再 `×2 → OneMinus → Saturate`（Saturate 防四角负数在 Additive 下吸黑背景）。注意改完材质要点 `Apply` 再 `Ctrl+S`，否则 uasset 里根本没存上遮罩节点。
  - `M_Spark`（`Assets/Effects/Shared/M_Spark`）只有 `TextureSample(sparkle_01) × ParticleColor` 且为 Additive，自带火花贴图柔边，不需要手连节点，配 `Velocity Aligned` 拉伸比纯色材质更接近柔和细线。

## 124.4 子弹时间下 Niagara 的 Custom Time Dilation

- Niagara 组件默认跟随世界时间：`Set Global Time Dilation(0.3)` 会让粒子的 `DeltaSeconds` 也乘 0.3，原本 0.22s 的寿命在屏幕上要飘 `0.22 ÷ 0.3 ≈ 0.73s`，拖尾显得慢吞吞。
- 解法：`UNiagaraComponent` 自带 `SetCustomTimeDilation(float Dilation = 1.0f)`（`NiagaraComponent.h:293`），只缩放这一个组件的时间步长，且 `Dilation != 1.0` 时自动开启 Solo 模式不影响别的 Niagara 组件。
- **必须接在 `Branch(ShouldApplyBulletTimeLocally)` 的 `True` 分支里**：True 分支（世界被调慢 0.3）设 `3.3333`（0.3 × 3.3333 ≈ 1.0 恢复正常速度）；False 分支不接（默认 1.0）。**如果串在 Branch 前面的主干道上**，没开慢放的一端会 3.33 倍速播放，寿命 0.65s 直接缩成 0.2s 一闪就没。
- const 避坑：`OnExecute` 是 const 不能 `Promote to Variable` 存 `Return Value`，直接从 `Spawn System at Location` 的 `Return Value` 拉线穿过 Branch 连到 `Set Custom Time Dilation` 的 Target 即可（蓝图数据引脚可以跨分支直接连线）。

## 124.5 拖尾「方向怪、像喷气、像平面」的代码时序根因（重要复盘）

- **C++ 位移和 Cue 触发不在同一时刻**：`My_AuraDodgeAbility::ActivateAbility` 一按下就执行 `ApplyDisplacement`（`DodgeSpeed=1600`、距离 300cm 约 0.19s 滚完；若有 Montage 走 Motion Warping），而完美闪避 Cue 是在敌人伤害命中无敌帧、由 `My_ExeCalc_Damage`（`My_State.Invulnerable` + `My_State.Dodging` 同时存在时发 `My_Event.PerfectDodge`）或近战擦身圈触发时才 `ExecuteGameplayCue`——**等 Cue 执行时人物位移早已结束、人已经站在终点不动了**。紧贴哥布林时角色胶囊体还会被碰撞挡住根本挪不动。
- 因此在「人已经站定」的前提下做拖尾会出现几种固定错觉：
  - 生成在旧起点 `DodgeStartLocation`（哥布林脚边）+ 沿 `+Normal` 往前冲 → 像从哥布林那扔一根棒子穿过人往前飞；
  - 生成在当前位置 + 沿 `-Normal`（负 X）高速甩 → 当 `Normal` 朝左上方时 `-Normal` 朝右下方哥布林，看着像「人从背后往哥布林方向喷气」；
  - 局部 Z 太薄（例如高度只有 90cm、中心在离地 50cm → 只覆盖离地 5~95cm 大腿段）且 Z 初速≈0 → 粒子锁在水平切片里移动，俯视角下看就是一张平面薄饼；
  - `Drag` 太大（如 10）配小初速 → 线性阻尼总行程 ≈ `v0 / Drag`，粒子一生只移动十几厘米（屏幕几像素），视觉上完全不动。
- **工种认知（今晚最大的收获）**：特效（VFX）在游戏公司本来就是独立专业工种，吃材质/贴图知识和配色、节奏、疏密审美。客户端程序在特效上的职责边界是：**用 GameplayCue 把特效在各端正确触发出来、把位置/方向/距离等参数传对、生命周期管好（bAutoDestroy）、跟慢动作/后处理/音效串成反馈链**。粒子美术本身优先用现成 VFX 包微调，求职 demo 不要拿自己的短板去跟专职美术拼参数。

## 124.6 完美闪避难触发：单帧判定 vs 窗口判定 vs Sweep（扫掠）

- **当前工程真实实现**：
  - 敌人近战 `My_GA_MeleeAttack`（继承 `My_AuraMelleAttack`）在蒙太奇触发的**单个时刻**，用 `GetLivePlayersWithRadius`（`My_AuraAbilitySystemLibrary.cpp` 底层是 `World->OverlapMultiByObjectType(MakeSphere(Radius))` 静态球重叠，不是 Sweep）做一次性查询：内圈 `Hit Radius` 走 `ApplyDamageEffect` 扣血，外圈 `Perfect Dodge Radius` 配合 `My_State.Invulnerable` / `My_State.Dodging` 判定完美闪避。
  - 玩家闪避无敌帧：`StartupTime`（BP 已覆盖为按下即生效）结束后 `OnActiveBegin` 挂 `Invulnerable` GE，持续 `ActiveTime`（C++ `My_AuraTimelineAbility.h` 默认 `0.30f`）；`My_State.Dodging` 是 GA 的 `ActivationOwnedTags`，整段技能激活期间存在。
- **为什么自己操作也觉得难触发**：
  1. **判定只有一个瞬间且是静态球重叠**：敌人动画挥半天，但只有那一瞬拍一张球形快照。而闪避位移 300cm，如果那一瞬你已经滚出了判定半径（哪怕无敌帧还开着），`Overlap` 根本查不到你 → 完美闪避不触发！只有贴身没挪多远时才容易中。
  2. **无敌帧窗口和敌人伤害帧没对齐**：玩家纯靠看抬手动画猜下落点，没有明显预警，卡不准那 0.3s。
- **三个概念分清楚（别混）**：
  - **`AnimNotify`（单帧通知）**：时间轴上的一个点，那一帧执行一次。
  - **`AnimNotifyState`（区间通知 / 攻击窗口）**：时间轴上的一段横条（`NotifyBegin` ~ `NotifyEnd`，比如持续 0.15~0.2s），在区间内每个 Tick 都执行逻辑——**这就是「不是一帧判断，而是给一个特定窗口判断」对应的标准 UE 机制**。
  - **`Sweep`（扫掠）**：指几何检测方式（如 `SweepMultiByChannel`），把碰撞体从「上一帧位置」连续扫到「当前帧位置」，防止挥刀太快一帧穿过目标（隧道漏检）。**窗口决定「测多久」，Sweep 决定「怎么测才不断线」**，两者可以一起用也可以只用窗口。
- **明天代码侧改法（逻辑由自己写）**：把敌人单帧判定改为短攻击窗口（`AnimNotifyState` 或 `Set Timer by Event` 每 0.05s 一次共持续 0.15~0.2s，配合已命中的 `HasHitTarget` 数组去重，保证一次挥砍只结算一次伤害），并适度放大 `Perfect Dodge Radius`（比如比 `Hit Radius` 大一圈）+ 保持 `StartupTime = 0`、`ActiveTime` 0.3~0.35 之间调手感。这比改蒙太奇美术动画有效得多。

## 124.7 一句话总结

> **完美闪避反馈链（Cue 驱动音效 + 本地子弹时间 + 后处理 Blendable 暗角 + Niagara Spawn）在工程上已经闭环；拖尾反复显丑的根因是「Cue 触发时人物位移早已结束」，而 Additive 材质公式是 `背景 + Emissive × Opacity`、Niagara 在子弹时间里要靠 `SetCustomTimeDilation(3.3333)` 放在本地慢放 True 分支里才能避免慢飘/瞬没；完美闪避手感难按的主因是敌人伤害只在单帧做静态球形 Overlap，闪避一滚出半径就查不到人，正解是代码上改成短攻击窗口（`AnimNotifyState`/定时多次检测 + 去重）而非死磕蒙太奇单帧。**

## 125. 完美闪避手感定版（外圈断线根因 + 掉血拦截）与近战/受击/求职路线图

## 125.1 完美闪避 2~3 成命中率的断线根因与最终可用原型

- **头号根因（解析 `My_GA_MeleeAttack.uasset` 内联 Pin 实锤）**：外圈 `Perfect Dodge Radius = 300` 支路的 `Send Gameplay Event to Actor` 的 `Actor` 输入引脚**根本没连线（空对象）**。引擎 `UAbilitySystemBlueprintLibrary::SendGameplayEventToActor` 第一行 `if (::IsValid(Actor))` 为 false 直接静默返回，不发事件也不报错——所以 3 米外圈从建好那天起触发次数就是 **0**。补上 `For Each Loop` 的 `Array Element` → `Actor` 后外圈立刻生效。
- **修通后立刻变 10/10 无脑的根因**：修通前只靠内圈 50cm 球在单帧 `My_AN_MontageEvent` 上触发（10 次中 2~3 次）；修通外圈后又挂上循环 Timer，此时：
  1. 资产里实际 `Active Time = 0.38s`（不是 C++ 默认 0.30），决定 `My_State.Invulnerable` Tag 存活 0.38s；外圈 `Branch` 只查这个 Tag，加上往后 0.18s 窗口，按键有效容错是 `[T-0.34s, T+0.16s]` ≈ **0.50s**；
  2. 外圈半径 300cm（直径 6m）远大于内圈 50cm（半径 0.5m），站在刀本来打不到的外圈位置按一下 Shift 也白送完美闪避；
  3. 由此暴露两个补丁 bug：**无敌挡住伤害也飙血**（内圈 `ApplyDamageEffect` 后无条件 `Set Has Hit Target = true`）、**T 帧掉血后补按 Shift 也触发完美闪避**（外圈窗口在 T 之后跑，后挂上的无敌 Tag 被后续 tick 扫到）。
- **最终可用原型（纯蓝图改 `My_GA_MeleeAttack` + `My_GA_Dodge`，用户实测反馈「还行」）**：
  - `My_GA_Dodge` Class Defaults：`Startup Time = 0`、`Active Time = 0.22`（覆盖后无敌 GE 持续 0.22s）。
  - `My_GA_MeleeAttack` Class Defaults：`Hit Radius = 50`、`Perfect Dodge Radius = 180`。
  - `Sequence` 只保留两个口（`Sequence` 同步先跑完 `Then 0` 整条链再跑 `Then 1`）：
    - `Then 0`（内圈伤害只判一次）：矛尖 50cm 球 → `ForEachLoop` → `IsNotFriend` → `ApplyDamageEffect` → 新增 `Branch(目标 ASC HasMatchingGameplayTag(My_State.Invulnerable))`，只把 **`False`** 接到原 `Set Has Hit Target = true`；`Completed` 后原 `Branch(Has Hit Target)` 为 True 才播 `GameplayCue.My_MeleeImpact`。注意 `ApplyDamageEffect` 本身不能跳过（内圈无敌分支还靠它触发 ExecCalc 完美闪避事件）。
    - `Then 1`（启动完美闪避窗口 Timer）：`Has Authority (True)` → `Branch(Has Hit Target)` 只把 **`False`** 往后接 → 第一个 `Set Timer by Function Name`（`Function Name = OnPerfectDodgeWindowTick`、`Time = 0.02`、`Looping = true`）→ 串第二个 `Set Timer by Function Name`（`Function Name = StopPerfectDodgeWindow`、`Time = 0.11`、`Looping = false`，避开 0.10 与 0.02 倍数同帧撞车，干净产生 0.02/0.04/0.06/0.08/0.10 共 5 次采样）。
  - 自定义事件 `OnPerfectDodgeWindowTick`：执行引脚**只**连外圈 `GetLivePlayersWithRadius`（`PerfectDodgeRadius`）的 `execute` → `ForEachLoop` → `Dodging AND Invulnerable` → `SendGameplayEventToActor`（`Actor` 连 `Array Element`）。绝不循环内圈伤害，避免 0.2s 内连扣多次血。
  - 自定义事件 `StopPerfectDodgeWindow`：放一个 `Clear Timer by Function Name`（`Object` 不连默认 self、`Function Name = OnPerfectDodgeWindowTick`）。
  - 重写 `On End Ability`（`Functions → Override → On End Ability`，不是 `End Ability`）：里面调 `Clear Timer by Function Name`（同上）。`Parent` 没连没问题——引擎 `GameplayAbility.h` 里 `K2_OnEndAbility` 是 `BlueprintImplementableEvent`，没有 C++ 父级函数体。`Has Authority` 在这里保留作判定归服务器的保险（`SendGameplayEventToActor` 不是 RPC，在哪台机器调只发给哪台机器的 ASC）。

## 125.2 工业近战判定：AnimNotifyState 窗口 + Sweep + AlreadyHitActors

- **为什么一帧 16ms 也会漏刀（隧道效应 Tunneling）**：一帧虽短，但 2m 长矛发力转半圈约 0.1s（6 帧），矛尖走过的弧长 `2m × π ≈ 6.3m`，平均每帧跳约 **1 米**（速度约 60m/s ≈ 216km/h），超过角色胶囊直径（约 0.8m）。两帧各自拍球形快照（Overlap）都没罩住人，但中间刀弧穿身而过，且漏判**静默不报错**。`Overlap` 是拍照片，`Sweep` 是把碰撞体从上帧位置扫到这帧位置「拖一条走廊」。
- **`AnimNotify` vs `AnimNotifyState` vs `Sweep`**：
  - `AnimNotify`（点通知）：时间轴一个点，响一次（`My_AN_MontageEvent`）。
  - `AnimNotifyState`（区间状态）：时间轴上一根绿条，进条 `Received_NotifyBegin`、期间每帧 `Received_NotifyTick`、出条或蒙太奇被打断时 `Received_NotifyEnd`（自带打断收尾）。
  - `Sweep`（扫掠）：不是「扇形函数」。大刀横扫的扇面形状是刀身在 0.12s 内连续扫过的轨迹走廊拼出来的包络；直刺则是一条向前直线走廊，非常适合矛尖小球的 Sweep。
- **工业近战通用结构**：
  1. `NotifyBegin`：清空本刀已命中名单 `AlreadyHitActors`，记录刀起点位置 `LastLoc`；
  2. `NotifyTick`（每帧）：从 `LastLoc` 到当前刀位置做武器 Sweep → 过滤敌我（`IsNotFriend`）和 `AlreadyHitActors` → 调 `ApplyDamageEffect` → 加入名单并更新 `LastLoc`（**不记名单会在 0.12s 里一刀扣 7 次血**）；
  3. 真正改属性伤害包 `Has Authority` 只在服务器执行。
- **`AnimNotifyState` 铁律（引擎源码 `AnimNotifyState.h:18` 证实）**：类声明为 `const`、三个 `Received_Notify*` 事件也是 `const`——多个角色同时播放同一蒙太奇时**共享同一个 NotifyState 对象**。绝不能把 `LastLoc` 或 `AlreadyHitActors` 存在 NotifyState 成员变量里（两只哥布林同屏会互相覆盖），必须存在每只角色自己的组件或 GA 实例上。
- **为什么工业管道下完美闪避更好按又不容易假**：判定时机由「刀真正碰到玩家身体的那一瞬间」决定，而不是固定的 T 帧。玩家滚出了刀路 → 刀没碰到他，属于普通成功闪避（不掉血也不弹完美特效）；刀碰到他那瞬有无敌 Tag → 触发完美闪避；刀没碰到他前他没无敌掉血 → 立即进 `AlreadyHitActors`，本刀不再碰他，掉血后补按 Shift 天然无效。

## 125.3 GAS 伤害计算与表现分离（别把 Cue、GE、ExecCalc 混一起）

- 四个概念各管一件事：
  1. `ApplyDamageEffect`：**不是引擎内置函数**，是项目自己在 `My_AuraAbilitySystemLibrary.cpp` 封装的投递工具（造 Spec、填 SetByCaller、调 `ApplyGameplayEffectSpecToSelf`），本身不算公式也不播特效。
  2. `ExecCalc`（`My_ExeCalc_Damage`）：**算盘**。只做属性计算、往 `OutExecutionOutput` 写 `IncomingDamage`、或在无敌分支早退并发 `HandleGameplayEvent(My_Event.PerfectDodge)`（**逻辑事件不是 Cue**，不含任何粒子/音效代码）。暴击和格挡也是在这里用 `SetIsCriticalHit` / `SetIsBlockedHit` 往 `EffectContext` 塞布尔标记。
  3. `AttributeSet::HandleIncomingDamage`（`My_AuraAttributeSet.cpp`，在 `PostGameplayEffectExecute` 中当属性为 `IncomingDamage` 时调用）：第一关 `LocalIncomingDamage > 0.f`（无敌早退根本进不来），通过后扣血、死亡调 `Die`、非致命 `TryActivateAbilitiesByTag(My_EffectGranted_HitReact)` 激活受击 GA、击退，最后读 `bBlock`/`bCritical` 调 `ShowDamageText` 跳字。
  4. `Cue`（GameplayCue，特效音效专用）：**演员/特效师**，只播粒子声音不改血量。完美闪避的拖尾 Cue 依然是玩家的闪避 GA（`My_AuraDodgeAbility::OnPerfectDodgeEvent`）接住 GameplayEvent 后播的——GA 依然管专属表现，只是 `ExecCalc` 用事件传话筒解耦。

## 125.4 时间轴 GA 状态机与 IASA / 输入缓冲的真实关系（精读自研代码）

- **GA 状态机是什么**：技能生命周期分阶段、每个阶段只干特定事、满足条件切换或结束。本项目的 `UMy_AuraTimelineAbility` 就是 Timer 驱动的状态机：顺序 `Startup → Active（OnActiveBegin 挂无敌）→ Recovery`，外加三条离开路径（外部打断 `OnMontageInterrupted`、IASA 后被新技能接走 `HandleOtherAbilityActivated`、总长 Timer 自然结束 `HandleTimelineFinished`），三条路统一收口到 `EndAbility`（`StopTimeline` 清全部 Timer 和回调 + `OnTimelineCleanup` 摘无敌 GE），杜绝中途打断残留永久无敌。
- **IASA（取消窗口）与输入缓冲是两回事，但配合工作**：
  - IASA 到点 `HandleCancelWindowOpen` 调 `SetShouldBlockOtherAbilities(false)` 撤掉 `BlockAbilitiesWithTag`（本工程 `My_GA_Dodge` 里配的是火球/爆裂/奥术碎片三个技能）的封锁，并挂 `ASC->AbilityActivatedCallbacks`：一旦有新技能激活就 `FinishTimeline(true)` 让位结束。
  - 输入缓冲（`My_AuraAbilitySystemComponent.cpp`）：只要技能勾了 `bEnableInputBuffer`（默认 false，闪避 C++ 里开了 true），**按下瞬间（Pressed）就写入 `BufferedInputTag` 和 `Now + 0.15s` 过期时间**（不管 IASA 开没开）；按住期间 `Held` 每帧 `TryActivateAbility`；**松开（Released）不清缓冲**，由 `TickComponent` 在未过期前每帧 `TryActivateAbility`（要求 `!AbilitySpec.IsActive()`）。
  - 为什么「看起来 IASA 之后才能放出缓冲技能」：因为 IASA 前缓冲每帧重试一直被 `BlockAbilitiesWithTag`（或被 `IsActive()` / `ActivationOwnedTags` 的 `Dodging` Tag）挡住返回 false；IASA 撤掉封锁那一帧后的第一次重试立刻成功，随后回调让当前闪避 GA 让位结束。按得比 IASA 开启早超过 0.15s 则缓冲已过期作废。
- **不等式坑（改完 `Active Time` 后暴露）**：必须满足 `Startup + Active <= CancelWindowTime < Startup + Active + Recovery`（总长）。今晚把 `Active Time` 改成 0.22 后总长变成 `0.37s`，而 `Cancel Window Time` 还是 `0.4s`——`EndTimer` 在 0.37s 先触发结束技能，`StopTimeline` 会把 0.40s 的 `CancelWindowTimer` 清掉，导致 `HandleCancelWindowOpen` 永不执行。**明天改 `Cancel Window Time = 0.3` 修正**。

## 125.5 记下的后续重构欠账与受击冲击力备忘（封版前不擅动）

- **用户亲口确认「现在先记住，后面再改」的两处不合理**：
  1. 飙血 `GameplayCue.My_MeleeImpact` 不该由敌人近战 GA 手动判 `Has Hit Target` 播，后续挪到 `My_AuraAttributeSet::HandleIncomingDamage` 的 `LocalIncomingDamage > 0` 分支（或受击 GA）触发，届时删掉 `Has Hit Target` 变量；
  2. 完美闪避判定与一堆 `Set Timer by Function Name` 不该塞在每个敌人近战 GA 里，后续改为统一近战命中管道（短窗口真实 Overlap/Sweep + 本刀 `HitActors` 去重），统一走 `ExecCalc` 按 Tag 分流（精准格挡 `ParryWindow` → 闪避无敌 → 普通扣血）。代码放基类（C++ `UMy_AuraMelleAttack` 目前为空壳，或蓝图子类继承只改默认值/重写 `GetAttackMontage`），禁止每个 GA 复制粘贴。
- **受击冲击力系统（Poise / PoiseDamage / SuperArmor）**：攻击带削韧值、受击方有韧性或霸体帧。轻攻击冲击不够不打断动作（Boss 颤动但不还手停招，可用 Additive 局部骨骼抖动或材质闪白表现）；重攻击削韧够才激活受击硬直 GA；只狼核心另有 `Posture` 架势条打满 → 破防 → 处决。
  - 当前项目封版前只做极简轻重分级（30~60 分钟）：加 `ImpactDamage` → 照 `SetIsCriticalHit` 模式经 `EffectContext` 传给 `HandleIncomingDamage` → Boss（Actor Tag `Boss`）或霸体目标 `ImpactDamage < 阈值` 时跳过 `HitReact` 激活，保留掉血跳字。方向受击（Dot 前后 / Cross 左右 → 4 向 BlendSpace）和架势条留给后续/独立游戏。

## 125.6 个人求职定位与 1~2 月总任务路线（结合真实背景制定）

- **现实背景与定位**：华科计算机 2022 届本科（985 硬底牌）+ 成都维塔士实习大半年；2023 年中后约 3 年半空窗（主播探索/学 C++ 未求职）。主攻 **UE 客户端（战斗 / Gameplay / GAS 方向）**，学的 GAS、状态机、网络预测、判定都属于核心客户端方向。当前项目自定义 `My_` C++ 约 1.5 万行（144 个文件），底子够投，短板在视觉卖相与 3 分钟演示高潮。
- **AI 与行业认知**：「一句话生成游戏」替代不了需要网络同步、多资产联调和线上兜底的商业战斗客户端岗位；AI 是自己的生产力杠杆，不会用 AI 的纯搬运工才危险。真正要对抗的是「空窗期继续变长 + 一直准备不投递」。
- **投递策略（A/B/C 三档 + 内推破机筛，严禁编造工作经历）**：
  - A 档（上岸主力）：游戏研发外包 / 驻场开发岗（含维塔士系、驻场大厂外包），对空窗容忍度高，用 1~2 年商业履历洗白 gap 后再跳槽；
  - B 档（重点争取）：中型自研团队、独立游戏工作室、微信/抖音小游戏研发（成都、广州、深圳、武汉等）；
  - C 档（顺手投）：大厂正式初级岗，不当唯一指望。
  - 内推：找华科 2022 届同学（手里有内推码且有奖金）和维塔士前同事/mentor，发 90 秒作品视频内推，直接绕过 HR 空窗机筛。
  - 空窗期话术：坦诚承认当年方向摇摆、短暂做过直播，落点在「近一年多确定做游戏客户端并独立完成了这套 GAS 项目，现在稳定想做程序」，30 秒说完拉回技术。
- **1 月总任务（封版 → 首批投递 → 拿面试练手 → 边面边补八股）**：
  1. **1/1~1/3（收尾缓冲，12/31 已封版）**：检查仓库可编译、打 Windows 包测试跑通、B 站视频/网盘链接与简历最终校对；
  2. **1/4 那一周（关键节点：不等 1 月中，立刻投第一批）**：投递第一批 30~50 份（专挑 A 档外包和 B 档非首选中型公司当免费模拟考），同步联系内推；开始准备 C++ 基础（多态/STL/移动语义/智能指针）与网络同步八股；
  3. **1 月中下旬（面试复盘驱动迭代）**：每面完一场记录被问倒的题和 gap 追问，每周复盘补漏；GAS 八股结合自己项目讲（ExecCalc、GameplayCue 复制、InstancingPolicy、预测回滚）；Demo 只修阻断性 Bug 或补 1 个面试官普遍提到的核心点，不再大改架构。
- **2 月总任务（春招高峰冲刺 +  Offer 抉择）**：
  1. 春节后（2 月中下旬~3 月初）是春招与社招 HC 释放高峰：加大内推与投递密度（每周新增 50~100 次有效投递），重点投复工后新放出的 B 档中型自研岗和外包驻场岗；
  2. 面试表现专项训练：能白板画 GAS 数据流图（GA→GE→ExecCalc→AttributeSet→Cue）、讲清自己闪避/子弹时间/联机存档的实现取舍；可针对性补 2~3 天算法高频题（链表/二叉树/字符串，若目标公司考笔试）；
  3. 拿到外包或中小自研 offer 后理性评估：以「先回行业积累商业履历、洗掉 gap」为第一优先，除非手头已有更合适的中型自研 offer，不为了虚无的大厂幻想继续空耗。

## 125.7 明天（12/26）任务清单

1. 参数小修（10 分钟）：`My_GA_Dodge` 的 `Cancel Window Time` 改为 `0.3`，Compile + Save。
2. 闪避动画限时试水（2 小时硬上限）：Mixamo 或免费包找 Roll/Dash 蒙太奇配进 `DodgeMontage`；若超 2 小时或 Motion Warp / 无敌时长出问题，立刻清回 `None` 回退现有手感。
3. 主任务：搭 Boss 竞技场（2~3 小时）——现有地图圈平地，放一个放大 1.5 倍并打 Actor Tag `Boss` 的哥布林当 Boss，配 Boss 血条，先给 2 招（轻攻击 + 抬手明显慢的重劈）能正常打能躲。
4. 求职准备（30 分钟）：列出 5 个华科同学 + 2 个维塔士前同事/mentor 的联系名单。
5. 红线：23:30 前收工睡觉，不做背包商店、不重构近战 Timer、不熬夜刷 B 站。

## 125.8 一句话总结

> **完美闪避此前极难触发的首因是外圈 `Send Gameplay Event to Actor` 的 `Actor` 断线导致 300cm 圈从未生效、全靠 50cm 内圈单帧碰运气；修好断线后通过「`Has Hit Target` 只在目标非无敌时才置真 + 外圈 Timer 只在未掉血时启动 + `Active Time=0.22` 与外圈 180cm 圈」定版了可接受手感，但这套放在敌人近战 GA 里的 Timer 只是原型补丁，后续应重构为「刀身窗口真实命中 + `HitActors` 去重 + `ExecCalc` 按 Tag 统一分流闪避/弹反」，飙血也应归还到 `AttributeSet` 真扣血后处理；求职上按 12/31 封版冲刺 Boss 战与格挡演示，1 月第一周就用外包/中小自研练手首批投递并靠内推绕过空窗机筛。**

## 126 联机收尾：双人飙血误判、完美闪避 GC 本地化、Debuff 动态 GE 与闪避时间轴定版

## 126.1 Listen Server 两人「完美闪避仍飙血」不是网络 bug，是布尔语义问题

- **现象**：Standalone 正常（被打中飙血、之后完美闪避不飙）；Listen Server（主机/客户端）被打中飙血一次后，再完美闪避（无伤害、无跳字）仍然飙血。
- **根因**：`Has Hit Target` 是「这一刀有没有打到**任何人**」，不是「有没有打到你」。PIE 两人都站在哥布林 50cm 内圈里 → 你闪避（`Invulnerable=True` 不置位），另一个窗口的角色没动被打中（`False` → `Set Has Hit Target = true`）→ `Completed → Branch(Has Hit Target)` → `ExecuteGameplayCueWithParams`；服务器调 Execute 会 NetMulticast 给所有端 → 两边一起飙血。
- **为什么看不到跳字**：`ShowDamageText` 发给**被打中的人自己的 Controller**（`My_AuraAttributeSet.cpp:339` `TargetCharacter->Controller`），另一个窗口的角色掉血/跳字只在他那个窗口显示。
- **同源的坑**：`Then 1` 的 `Branch(Has Hit Target)` 也吃这颗布尔 → 一人被打中时，另一人的外圈完美闪避窗口不会开。
- **修法**：蓝图最小改法是先把飙血从 `Completed` 挪进 `Then 0` 循环、接在 `Branch(Invulnerable)` 的 `False` 引脚后面（per-target 播）；正解仍是 125.5 记的挪到 `HandleIncomingDamage` 的 `LocalIncomingDamage > 0` 分支。

## 126.2 GameplayCue 接口分类与复制规则（引擎源码核实）

- `ExecuteGameplayCue`（瞬时 Cue）/ `AddGameplayCue` + `RemoveGameplayCue`（持续 Cue）：都走 `UGameplayCueManager::FlushPendingCues`（`GameplayCueManager.cpp:1401-1450`）：`bHasAuthority = IsOwnerActorAuthoritative()`；服务器调 → `Call_InvokeGameplayCueExecuted_WithParams`（**NetMulticast 给所有端**）；客户端调 → 只有 `PredictionKey.IsLocalClientKey()`（在 `FScopedPredictionWindow` 内）才本地 `InvokeGameplayCueEvent`，否则**什么都不播**。
- `InvokeGameplayCueEvent(Tag, EventType, Params)`：直接 `HandleGameplayCue`，**纯本地、不复制、不看权威/预测 Key** → 想「只自己看」就用它。
- 结论：不是「Execute 只有服务器能调」，而是「服务器调会广播，客户端调基本播不出来」。
- 笔记 123 章说的 const 是 `UGameplayCueNotify_Static::OnExecute` 回调（蓝图不能 Set 成员、`GetWorld()` 只在调用栈内有效），跟 ASC 的 `ExecuteGameplayCue` 不是一回事。

## 126.3 完美闪避 GC 位置不对 & 播给所有人：改 Client RPC + 本地播

- **现象**：主机或客户端任一方完美闪避，两台机器都播；主机自己闪避位置对，主机看远程客户端闪避拖尾不在角色身后（跑到前面）。
- **执行链**：`My_ExeCalc_Damage` 只在服务器跑 → `HandleGameplayEvent(PerfectDodge)` 只有**服务器那份**闪避 GA 收得到（客户端那份 GA 一直在等但永远等不到）；服务器 GA 调 `ExecuteGameplayCue` → 多播；`CueParams.Location = DodgeStartLocation` 是服务器那份（P1）。客户端本地预测按下的起点是 P0，服务器收到 RPC 才激活，P1 已前移；客户端自己看角色在前、拖尾在后所以「看着对」，主机看远程角色是插值滞后的 → 拖尾跑到角色前面。
- **修法（两处 C++，尚未落地）**：
  1. `My_AuraDodgeAbility::OnPerfectDodgeEvent`：`GetActorInfo().IsLocallyControlled()` → `ASC->InvokeGameplayCueEvent(PerfectDodgeCueTag, EGameplayCueEvent::Executed, CueParams)`（用本地 `DodgeStartLocation`）；否则 `HasAuthority()` → `MyASC->Client_NotifyPerfectDodge()`。用 `IsLocallyControlled()` 不用 `HasAuthority()`（Listen Server 主机也是权威，会重发 RPC）；其底层是 `PlayerController->IsLocalController()`（`GameplayAbilityTypes.cpp:105`）。
  2. `UMy_AuraAbilitySystemComponent::Client_NotifyPerfectDodge()`（`UFUNCTION(Client, Reliable)`）：实现里 `HandleGameplayEvent(My_Event_PerfectDodge)` 把事件在客户端重放，客户端闪避 GA 收到后走同一个函数、命中本地分支。
- **注意**：客户端不要用 `ExecuteGameplayCue` 播（回调里没有预测 Key，不播）；RPC 到达时客户端闪避 GA 要还活着（无敌 0.18s 在总时长 0.6s 内，够）；客户端 `Payload.Instigator` 为空，Cue 若用到要把攻击者带进 RPC 参数。

## 126.4 Listen Server 红字排查：Debuff 动态 GE 不能联机 + 纹理流送池 + 断线日志

- `LogAbilitySystem: Error: FActiveGameplayEffect::PostReplicatedAdd Received ReplicatedGameplayEffect with no UGameplayEffect def. (BP_Goblin_C_0)` / `PreReplicatedRemove ...`：客户端收到服务器上哥布林的 Active GE 复制但 `Spec.Def` 解析为 null → 丢弃。根因是 `UMy_AuraAttributeSet::Debuff()`（`My_AuraAttributeSet.cpp:224`）`NewObject<UGameplayEffect>(GetTransientPackage(), ...)` 动态 GE 只在服务器内存、没有资产路径；单机同进程看不出，有客户端就报。影响：客户端上该 Debuff GE 被丢弃（无 Burn/Stun Tag、无周期表现）。
- **修法**：改资产 GE `My_GE_Debuff`（HasDuration、Period 固定、Duration/Modifier 用 SetByCaller `My_Debuff_Duration`/`My_Debuff_Damage`、`bExecutePeriodicEffectOnApplication=false`），`Debuff()` 用 `MakeOutgoingSpec` + `SetByCaller` + `DynamicGrantedTags.AddTag(...)`（DynamicGrantedTags 随 spec 复制，`GameplayEffect.cpp:3394` 还会 `AddMinimalReplicationGameplayTags`）；`DebuffEffectClass` 因 AttributeSet 是 C++ 默认子对象没法在 Class Defaults 选 → 放 `UMy_AuraDamageGameplayAbility` 经 `FMY_AuraGamePlayEffectContext`（`My_AuraAbilityTypes.h`）带到目标端（加字段 + NetSerialize），临时可 `LoadClass` 硬编码路径止血。
- 开局屏幕上红字 `TEXTURE STREAMING POOL OVER 300.246 MiB BUDGET`：纹理流送池超预算警告（PIE 常见），与 GAS 无关，`r.Streaming.PoolSize 4000` 可消。
- PIE 退出/关主机窗口时的 `LogNet: - Result=HostClosedConnection` / `Result=Cleanup`：`UNetDriver::Shutdown()`（`NetDriver.cpp:1604-1613`）向客户端发关闭原因，正常日志，不用管。

## 126.5 闪避时间轴与 1 秒蒙太奇的对齐（Active / Recovery / CancelWindow 各管什么）

- 蒙太奇 `AS_Dodge_Roll_Aura_RT3` 30 帧 1.0s，Warp 窗口 1→18 帧（0.03~0.60s）。`EndAbility` 会停蒙太奇（`CreatePlayMontageAndWaitProxy(..., bStopWhenAbilityEnds=true)`）→ 总时长 0.34s 时动画只播到第 10 帧、位移也只走一半。
- 三个参数各管一件事：`Active Time` = 无敌帧 = 完美闪避窗口（唯一难度旋钮）；`Recovery Time` = 时间轴总长 = 动画播到哪（不是「后摇惩罚」，手感不靠它）；`Cancel Window Time` = 允许接下一个技能的时间点（IASA）。约束 `Startup + Active ≤ CancelWindow < 总时长`。
- 定版参数：Startup 0 / Active 0.18 / Recovery 0.42 / Cancel 0.30 → 总 0.60（位移走完、可连闪）；想要动画完整就 Recovery 0.82 → 总 1.00（再闪间隔 = 总时长，`InstancedPerActor` 的 `IsActive()` 挡重复激活）。`Dodging` Tag 跟总时长走，无敌帧 GE 自己按 ActiveTime 到期，互不影响。
- 完美闪避总容错（外圈保留 180cm + 0.11s 时）= Active 0.22 + 外圈 0.11 = 0.33s（橙色最后采样在 T+0.10，严格约 0.32s）：早按极限 = 无敌帧长度；晚按极限 = `StopPerfectDodgeWindow` 0.11s（T 帧没人被打中才启动，每 0.02s 扫 180cm）。Active 0.18 → 0.29s；0.16 → 0.27s。不想加第二窗口就只压 Active，别动外圈。

## 126.6 一句话总结

> **联机这边今天真正的收获是分清「谁收到事件、谁有权播」：伤害判定和 GameplayEvent 只在服务器发生，客户端那份 LocalPredicted GA 永远收不到，所以完美闪避 GC 要「服务器判定 → Client RPC 只通知拥有者 → 拥有者用本地 `DodgeStartLocation` 调 `InvokeGameplayCueEvent` 本地播」，而服务器调 `ExecuteGameplayCue` 天生会 NetMulticast 给所有人；`Has Hit Target` 这种「整刀一个布尔」在多玩家下必然误判，飙血最终该归到 `HandleIncomingDamage` 的真扣血分支；闪避时间轴上 `Active` 管无敌/完美闪避难度、`Recovery` 管动画长度、`CancelWindow` 管手感，总时长至少要覆盖蒙太奇 Warp 窗口（0.60s），Active 压到 0.18 即可把总容错从 0.33s 收到 0.29s；顺手排掉两条假报错（Debuff 动态 GE 不能复制、纹理流送池超预算）和一条正常断线日志。**

## 127 飙血归管线、完美闪避去重与近战判定参数化（封版前收尾）

## 127.1 今天做了什么（一页速览）

- **凌晨（`00aaa8d`，笔记 126）**：联机收尾三件事——双人「完美闪避仍飙血」= `Has Hit Target` 布尔语义问题；完美闪避 GC 本地化方案（`IsLocallyControlled` 分流 + Client RPC 重放事件 + `InvokeGameplayCueEvent` 本地播）；Debuff 动态 GE 不能联机、闪避时间轴定版。
- **下午（`a5c4a8f`）**：完美闪避 GC 本地化**落地**——`My_AuraDodgeAbility::OnPerfectDodgeEvent` 改本地/远端分流；`UMy_AuraAbilitySystemComponent::Client_NotifyPerfectDodge()`（`Client, Reliable`）在客户端 `HandleGameplayEvent(My_Event_PerfectDodge)` 重放；修 C2248（RPC 声明误放 protected，挪到 public）。
- **傍晚（`1c071e8`）**：飙血从敌人近战 GA 挪进 `HandleIncomingDamage`；`SetDamageType` 提到 `if (bDebuff)` 外；Cue 参数补全 + 多招式 `MontageTag` 反查；近战 GA 标签互斥防重复激活；判定半径 `MeleeHitRadius=50 / MeleePerfectDodgeRadius=180` 上移角色基类 + Combat 接口（每个敌人 BP 可改）。

## 127.2 为什么把飙血挪进 HandleIncomingDamage（统一管线）

- **一句话**：飙血是「**结果**」（真的扣到血才播），不是「**意图**」（这一刀有没有打到某人）。放 GA 里只能用 `Has Hit Target` 这种整刀布尔去猜，多目标 / 多玩家必错。
- `My_AuraAttributeSet::HandleIncomingDamage`（`PostGameplayEffectExecute` → `IncomingDamage` 变化）里 `LocalIncomingDamage > 0.f` 是**唯一**「真扣血」分支：
  - 完美闪避 / 完美弹反 / 格挡免伤在 `My_ExeCalc_Damage` 早退，不发 `IncomingDamage` → 根本进不到这里 → 天然不飙血；
  - 一刀打中两个人 → 各扣各的血 → 各播一团血，不再靠布尔误判；
  - 以后远程、元素反应、DOT 只要走同一条 GE + ExecCalc 就自动覆盖，GA 蓝图不用复制逻辑；
  - 用 `DamageType.MatchesTag(My_DamageType.Physical)` 限定「近战才飙血」（火球不飙）。
- 踩的坑：`My_ExeCalc_Damage::My_DetermineDebuff` 里 `SetDamageType` 原来只在 `if (bDebuff)` 内写 → 没触发 Debuff 时 Context 里 `DamageType` 为空 → `MatchesTag(Physical)` 永远 false → 飙血不播。**必须提到 `if (bDebuff)` 外无条件写**。

## 127.3 Cue 参数补全与多招式 MontageTag 反查

- Cue 蓝图 `BreakGameplayCueParameters` 用到的字段：`Instigator`、`EffectCauser`、`Location`、`MatchedTagName`、`OriginalTag`、`AggregatedSourceTags`、`AggregatedTargetTags`。C++ 只填了前三个 → Tag 容器为空 → `ForEachLoop` 空转、`GetTaggedMontageByTag` 拿不到 `SocketTag`/`ImpactSound` → Niagara 不播。补全后正常。
- 多招式敌人（Ghoul 左右手）：不能用 `AttackMontages[0]` 写死。用 `Props.SourceCharacter->GetCurrentMontage()`（`Character.h:719`）去 `AttackMontages` 里找 `Montage == CurrentMontage` 的那条取 `MontageTag`，查不到再退回 `[0]`。

## 127.4 敌人挥一半换招：GA 被重复激活的根因与修法

- **现象**：Ghoul 左手攻击挥到一半被换成右手蒙太奇。哥布林没有是因为它只有 1 个蒙太奇、动作短，被掩盖了。
- **根因三步**：
  1. BT 任务 `My_BTT_Attack_Enemy` 调 `TryActivateAbilitiesByTag(My_Abilities.Attack)` 后立刻 `FinishExecute(true)`，不等技能结束，BT 下一轮回来又调一次；
  2. `My_GA_MeleeAttack` 的 Instancing Policy 是默认 `InstancedPerExecution`（`GameplayAbility.cpp:81`）；引擎只在 `InstancedPerActor` 时才挡「已激活中」（`AbilitySystemComponent_Abilities.cpp:1553-1568`）；`CanActivateAbility`（`:298`）根本不查 `IsActive()`；
  3. 第二次激活成功 → 新实例 `PlayMontageAndWait` 顶掉旧蒙太奇 → 旧 GA `On Interrupted` → `EndAbility`。
- **修法（纯蓝图，保留 PerExecution）**：`Activation Owned Tags` 和 `Activation Blocked Tags` **都填同一个 tag**（`My_Abilities.Attack`）。激活时 `PreActivate` 把 owned tag 当 loose tag 加进 ASC（`GameplayAbility.cpp:793`），`EndAbility` 摘掉（`:686`）；再激活时 `DoesAbilitySatisfyTagRequirements` 用 ASC 拥有的 tag 撞 `ActivationBlockedTags`（`:222`）→ 直接 false；`GetOwnedGameplayTags` 读同一个 tag 容器（`AbilitySystemComponent.h:556`）。每次激活仍是新实例 → 变量天然清零，没有 PerActor 的残留问题。
- 对比 PerActor：也能挡，但实例复用后 `HasHitTarget` / Timer 要自己在 `ActivateAbility` 开头重置；`bRetriggerInstancedAbility` 千万别勾（先 End 再重开，正好打断）。

## 127.5 完美闪避现在有两条路径；外圈是手搓 NotifyState

- **路径 ①（管线，正式）**：`My_ExeCalc_Damage.cpp:186-201`，目标有 `Invulnerable` + `Dodging` → `TargetASC->HandleGameplayEvent(My_Event_PerfectDodge)` → `return` 不扣血。**远程也走这条**：`My_ProjectileActor.cpp:118` 命中时同样 `ApplyDamageEffect` → 同一个 GE/ExecCalc。
- **路径 ②（近战 GA 外圈，临时）**：`Then 1` 里 `Branch(HasHitTarget)` 只走 False → `OnPerfectDodgeWindowTick`（0.02s 循环）+ `StopPerfectDodgeWindow`（0.11s）→ `GetLivePlayersWithRadius(PerfectDodgeRadius)` 找 `Dodging` + `Invulnerable` 的玩家 → `SendGameplayEventToActor`。两条都发，闪避 GA 用 `bPerfectDodgeTriggered` 去重。
- `Has Hit Target` 现在唯一用途就是给 ② 当开关（飙血搬走后不再管飙血）。要删必须连 ② 一起删，否则外圈 Timer 不启动、② 失效；删了之后完美闪避只剩 ①，判定范围从 180 缩到 `HitRadius`，更难触发，要调 i-frame 或 `HitRadius`，别把外圈加回来。
- **重构方向（封版后/做格挡时）**：蒙太奇换成 `AnimNotifyState`（`NotifyBegin/Tick/End`）做命中窗口 + 窗口内 `GetLivePlayersWithRadius` / Sweep + `HitActors` 去重（一刀一人只结算一次）→ 不需要 180 外圈、不需要 `HasHitTarget`、不需要 Timer。注意 `UAnimNotifyState` 是 const 共享对象（`AnimNotifyState.h:18`），`HitActors` / 上次位置必须存敌人自己（GA 实例或组件），不能存 NotifyState 成员。完美格挡不需要第二个球（不位移，直接伤害球 → ExecCalc 按 `Blocking` + `ParryWindow` 分流）。

## 127.6 近战判定半径按敌人配（方案 A 落地）

- 问题：所有敌人共用同一个 `My_GA_MeleeAttack`，半径是它身上的变量 → 哥布林 / Ghoul 都是 50 / 180；`My_DA_CharacterClassInfo` 按 3 个职业分，同职业的不同体型敌人也分不开。
- 改法：`AMyCharacter_Base` 加 `MeleeHitRadius = 50` / `MeleePerfectDodgeRadius = 180`（`EditAnywhere, BlueprintReadOnly, Category = "My_Character|Common|Melee"`）；`IMy_CombatInterface` 加 `GetMeleeHitRadius()` / `GetMeleePerfectDodgeRadius()`（`BlueprintNativeEvent`），基类 `_Implementation` 直接 return 成员；GA 蓝图两处 `GetLivePlayersWithRadius` 的 Radius 从 `GetAvatarActorFromActorInfo()` 拖接口调用；删 BP 变量 `HitRadius` / `PerfectDodgeRadius`。
- 以后换 Sweep 这两个参数作废（范围由武器碰撞体决定）；按招式不同范围（方案 B）可把半径塞 `FMy_TaggedMontage`，等重构时一起做。

## 127.7 一句话总结

> **今天的主线是「把表现从 GA 里赶回管线」：飙血只看 `HandleIncomingDamage` 里真扣血（`IncomingDamage > 0`）的目标，完美闪避/格挡在 ExecCalc 早退天然不播，`SetDamageType` 必须无条件写进 Context 才有得判；敌人 GA 里 `Has Hit Target` 那个整刀布尔在多玩家下必错，外圈 Timer 只是单帧 Notify 的补丁，正解是 AnimNotifyState 窗口 + Sweep + HitActors 去重（NotifyState 是 const 共享，状态存敌人自己）；GA 被重复激活是因为 BT 任务立刻 FinishExecute + 默认 PerExecution 引擎不挡，标签互斥（Owned + Blocked 同 tag）零残留解决；最后把近战判定半径从 GA 变量上移到角色基类 + Combat 接口，每个敌人 BP 按体型配。**

## 128 格挡 / 完美格挡设计定案（Hold-to-Block + Timed Parry）与明天实施步骤

## 128.1 一句话定案

格挡是「**按住维持的状态型 GA**」（Hold-to-Block / Guard State），不是闪避那种 `Startup/Active/Recovery` 时间轴技能；弹反 = 按下后前 0.18s 的 **ParryWindow** 内挡到伤害。没有后摇，按住期间 `My_State.Blocking` 一直挂着。

## 128.2 格斗游戏那套帧数据要不要抄：不要，借思路不借精度

- 格斗游戏（街霸 6）：60fps 固定、1v1、无走位无延迟 → 才谈得上帧精确：startup / active / recovery、**Block Stun**（普通防御后仰的几帧不能出招）、**Frame Advantage**（攻击方后摇 < 防御方硬直 → 能继续压制 = block string 压制）。
- 我们是俯视角 3D ARPG + 联机：有移动、多敌人、ping 抖动 → 帧精确没意义，工作量还爆炸。
- 只借三个东西：① 弹反窗口（0.18s）；② 普通格挡吃 **Chip Damage**（×0.2）；③ 弹反 = 免伤 + 攻击者吃硬直（复用 `My_EffectGranted_HitReact`，等价于格斗的「弹反 → 大破绽」）。
- 可选、封版前可先不做：**Block Stun**（挡下后 0.15~0.2s 不能行动，用 Timer + 一个状态 tag 就能做，不需要帧）；**Guard Meter / Guard Crush**（连续挡攒槽破防）留到封版后。
- 表现层：弹反 = Deflect Spark Cue（接触点爆闪 + 横向光条 + 火星）+ 0.06s Hitstop + 短慢动作（复用 `MY_BP_AuraController` 的子弹时间，抽成带 Scale/Duration 参数的函数）+ 音效；普通格挡 = 循环动画 + 小火星/格挡音（可选）。

## 128.3 判定链（ExecCalc 四支，顺序固定）

1. `My_State.Invulnerable`（闪避无敌帧）→ 完美闪避（已有，`:186-202`）
2. `My_State.Blocking` + `My_State.ParryWindow` → **完美格挡**：免伤 `return` + `TargetASC->HandleGameplayEvent(My_Event.PerfectBlock)` + 攻击者 `TryActivateAbilitiesByTag(My_EffectGranted_HitReact)`（注意 `SourceASC` 是 const，要 `const_cast`）+ 服务器 `ExecuteGameplayCue(My_PerfectBlock)` 多播
3. `My_State.Blocking`（无 ParryWindow）→ **普通格挡**：`Damage *= 0.2f` + `SetIsBlockedHit(true)`；`HandleIncomingDamage` 里 `if (!bBlock && ...)` 跳过飙血
4. 否则正常扣血

**教程随机格挡避让**：`TargetBlockChance`（`:229-247` 取值、`:311-317` 掷骰）跟玩家格挡共用 `IsBlockedHit` → 玩家 `BlockChance` 设 0 + 掷骰包一层 `if (!bPlayerBlocked)`；敌人侧保留。

## 128.4 资产与 Tag 清单

- Tag（`My_AuraGamePlayTags_Singleton`）：`My_InputTag_Block`、`My_Abilities_Block`、`My_State_Blocking`、`My_State_ParryWindow`、`My_Event_PerfectBlock`；ini 加 `GameplayCue.My_PerfectBlock`
- 输入：`IA_Block`（Digital bool）→ `My_DA_InputConfig` 绑 `My_InputTag.Block`
- GA：`UMy_AuraBlockAbility : UMy_AuraGameplayAbilityBase`（**不继承 Timeline**，那个到点自动结束）；`LocalPredicted` + `InstancedPerActor`；`ActivateAbility` **不调 Super**（同闪避，会双 Commit）；`WaitInputRelease(this, false)` → 松开 `EndAbility`；`ParryWindowTime = 0.18f`
- 蓝图 `My_GA_Block`：父类 `My_AuraBlockAbility`；`StartUpInputTag = My_InputTag.Block`；`ActivationOwnedTags = My_State.Blocking`；`bEnableInputBuffer = false`；`BlockMontage = My_AM_Block`
- 动画：`Blocking_mixamo_com` 是一次性抬手（已在 `SK_Aura` 骨架上，原地可用）；要循环就 Mixamo 下 `Great Sword Blocking Idle`（双手长武器横握 = 法杖横握）直接导入 `SK_Aura`（不勾 Enable Root Motion）；最省做法：`Blocking_mixamo_com` 的蒙太奇取消 `Enable Auto Blend Out` → 停在最后一帧
- 特效：Fab 免费 `Realistic Starter VFX Pack Vol 2`（含 Hit / Sparks / Blood，UE 4.18–5.9 可用）；`Niagara Examples Pack` 只有 5.7 用不了
- 互斥：`My_GA_Block` 配 `Block Abilities with Tag`（挡闪避/法术），或给闪避/法术 GA 的 `ActivationBlockedTags` 加 `My_State.Blocking`

## 128.5 明天步骤（约 3~4 小时）

1. Tag + ini（10 分钟）
2. `IA_Block` + `My_DA_InputConfig`（10 分钟）
3. C++ `My_AuraBlockAbility`（40 分钟）
4. `My_GA_Block` 蓝图（15 分钟）
5. `My_ExeCalc_Damage` 两分支（20 分钟）
6. `My_AuraAttributeSet` 飙血跳过格挡 + 玩家 BlockChance 设 0（5 分钟）
7. `My_GC_PerfectBlock`（30 分钟）+ 子弹时间抽参数做短慢动作
8. 动画 `My_AM_Block`（30 分钟）
9. 测 4 条：按住举手/松开收招；0.18s 内被打免伤+火花+敌人硬直；0.18s 后被打掉 20% 不飙血；按住格挡按闪避被挡（30 分钟）
10. 联机 Listen Server 复测（30 分钟）

## 128.6 一句话总结

> **格挡不做格斗游戏那套帧数据（Block Stun / Frame Advantage 是 60fps 1v1 无延迟的产物），只借「窗口 + 削血 + 弹反硬直」三个概念：Hold-to-Block 状态 GA 挂 `Blocking`，前 0.18s 挂 `ParryWindow`，ExecCalc 里 ParryWindow → 免伤 + 发事件 + 攻击者 HitReact，只有 Blocking → ×0.2 + `IsBlockedHit` 且不飙血；教程的随机格挡 `BlockChance` 要避让（玩家设 0 + 掷骰加 `!bPlayerBlocked`）；表现 = Deflect Spark Cue + 0.06s hitstop + 短慢动作；动画用 Mixamo `Great Sword Blocking Idle` 或 `Blocking_mixamo_com` 停最后一帧。**

## 128 格挡 / 完美格挡设计定案（Hold-to-Block + Timed Parry）与明天实施步骤

## 128.1 一句话定案

格挡是「**按住维持的状态型 GA**」（Hold-to-Block / Guard State），不是闪避那种 `Startup/Active/Recovery` 时间轴技能；弹反 = 按下后前 0.18s 的 **ParryWindow** 内挡到伤害。没有后摇，按住期间 `My_State.Blocking` 一直挂着。

## 128.2 格斗游戏那套帧数据要不要抄：不要，借思路不借精度

- 格斗游戏（街霸 6）：60fps 固定、1v1、无走位无延迟 → 才谈得上帧精确：startup / active / recovery、**Block Stun**（普通防御后仰的几帧不能出招）、**Frame Advantage**（攻击方后摇 < 防御方硬直 → 能继续压制 = block string 压制）。
- 我们是俯视角 3D ARPG + 联机：有移动、多敌人、ping 抖动 → 帧精确没意义，工作量还爆炸。
- 只借三个东西：① 弹反窗口（0.18s）；② 普通格挡吃 **Chip Damage**（×0.2）；③ 弹反 = 免伤 + 攻击者吃硬直（复用 `My_EffectGranted_HitReact`，等价于格斗的「弹反 → 大破绽」）。
- 可选、封版前可先不做：**Block Stun**（挡下后 0.15~0.2s 不能行动，用 Timer + 一个状态 tag 就能做，不需要帧）；**Guard Meter / Guard Crush**（连续挡攒槽破防）留到封版后。
- 表现层：弹反 = Deflect Spark Cue（接触点爆闪 + 横向光条 + 火星）+ 0.06s Hitstop + 短慢动作（复用 `MY_BP_AuraController` 的子弹时间，抽成带 Scale/Duration 参数的函数）+ 音效；普通格挡 = 循环动画 + 小火星/格挡音（可选）。

## 128.3 判定链（ExecCalc 四支，顺序固定）

1. `My_State.Invulnerable`（闪避无敌帧）→ 完美闪避（已有，`:186-202`）
2. `My_State.Blocking` + `My_State.ParryWindow` → **完美格挡**：免伤 `return` + `TargetASC->HandleGameplayEvent(My_Event.PerfectBlock)` + 攻击者 `TryActivateAbilitiesByTag(My_EffectGranted_HitReact)`（注意 `SourceASC` 是 const，要 `const_cast`）+ 服务器 `ExecuteGameplayCue(My_PerfectBlock)` 多播
3. `My_State.Blocking`（无 ParryWindow）→ **普通格挡**：`Damage *= 0.2f` + `SetIsBlockedHit(true)`；`HandleIncomingDamage` 里 `if (!bBlock && ...)` 跳过飙血
4. 否则正常扣血

**教程随机格挡避让**：`TargetBlockChance`（`:229-247` 取值、`:311-317` 掷骰）跟玩家格挡共用 `IsBlockedHit` → 玩家 `BlockChance` 设 0 + 掷骰包一层 `if (!bPlayerBlocked)`；敌人侧保留。

## 128.4 资产与 Tag 清单

- Tag（`My_AuraGamePlayTags_Singleton`）：`My_InputTag_Block`、`My_Abilities_Block`、`My_State_Blocking`、`My_State_ParryWindow`、`My_Event_PerfectBlock`；ini 加 `GameplayCue.My_PerfectBlock`
- 输入：`IA_Block`（Digital bool）→ `My_DA_InputConfig` 绑 `My_InputTag.Block`
- GA：`UMy_AuraBlockAbility : UMy_AuraGameplayAbilityBase`（**不继承 Timeline**，那个到点自动结束）；`LocalPredicted` + `InstancedPerActor`；`ActivateAbility` **不调 Super**（同闪避，会双 Commit）；`WaitInputRelease(this, false)` → 松开 `EndAbility`；`ParryWindowTime = 0.18f`
- 蓝图 `My_GA_Block`：父类 `My_AuraBlockAbility`；`StartUpInputTag = My_InputTag.Block`；`ActivationOwnedTags = My_State.Blocking`；`bEnableInputBuffer = false`；`BlockMontage = My_AM_Block`
- 动画：`Blocking_mixamo_com` 是一次性抬手（已在 `SK_Aura` 骨架上，原地可用）；要循环就 Mixamo 下 `Great Sword Blocking Idle`（双手长武器横握 = 法杖横握）直接导入 `SK_Aura`（不勾 Enable Root Motion）；最省做法：`Blocking_mixamo_com` 的蒙太奇取消 `Enable Auto Blend Out` → 停在最后一帧
- 特效：Fab 免费 `Realistic Starter VFX Pack Vol 2`（含 Hit / Sparks / Blood，UE 4.18–5.9 可用）；`Niagara Examples Pack` 只有 5.7 用不了
- 互斥：`My_GA_Block` 配 `Block Abilities with Tag`（挡闪避/法术），或给闪避/法术 GA 的 `ActivationBlockedTags` 加 `My_State.Blocking`

## 128.5 明天步骤（约 3~4 小时）

1. Tag + ini（10 分钟）
2. `IA_Block` + `My_DA_InputConfig`（10 分钟）
3. C++ `My_AuraBlockAbility`（40 分钟）
4. `My_GA_Block` 蓝图（15 分钟）
5. `My_ExeCalc_Damage` 两分支（20 分钟）
6. `My_AuraAttributeSet` 飙血跳过格挡 + 玩家 BlockChance 设 0（5 分钟）
7. `My_GC_PerfectBlock`（30 分钟）+ 子弹时间抽参数做短慢动作
8. 动画 `My_AM_Block`（30 分钟）
9. 测 4 条：按住举手/松开收招；0.18s 内被打免伤+火花+敌人硬直；0.18s 后被打掉 20% 不飙血；按住格挡按闪避被挡（30 分钟）
10. 联机 Listen Server 复测（30 分钟）

## 128.6 一句话总结

> **格挡不做格斗游戏那套帧数据（Block Stun / Frame Advantage 是 60fps 1v1 无延迟的产物），只借「窗口 + 削血 + 弹反硬直」三个概念：Hold-to-Block 状态 GA 挂 `Blocking`，前 0.18s 挂 `ParryWindow`，ExecCalc 里 ParryWindow → 免伤 + 发事件 + 攻击者 HitReact，只有 Blocking → ×0.2 + `IsBlockedHit` 且不飙血；教程的随机格挡 `BlockChance` 要避让（玩家设 0 + 掷骰加 `!bPlayerBlocked`）；表现 = Deflect Spark Cue + 0.06s hitstop + 短慢动作；动画用 Mixamo `Great Sword Blocking Idle` 或 `Blocking_mixamo_com` 停最后一帧。**

## 129 完美格挡落地：NotifyState 窗口、本地播 Cue、Hitstop 与 Niagara 弹反特效

## 129.1 一句话回顾

格挡从「按住 Blocking + 窗口内 ParryWindow」到表现层全部打通：窗口由蒙太奇上的 `My_AnimNotifyState_ParryWindow` 开关；弹反 Cue 改成「事件 → GA 本地 Invoke + Client RPC 重放」只给本机看；Hitstop 由 GC 调 Controller 冻双方时间；特效换成自建 Niagara（7 个 emitter）+ 自建加色材质；旧 Cascade 包待清理。

## 129.2 完美格挡 Cue：为什么不用 ExecuteGameplayCue 多播

- `ExecuteGameplayCue`（`AbilitySystemComponent.cpp:1277`）→ `GameplayCueManager::InvokeGameplayCueExecuted_WithParams` → `FlushPendingCues`（`GameplayCueManager.cpp:1401`）三分支：
  - 服务器：`NetMulticast_InvokeGameplayCueExecuted_WithParams` → **多播给所有客户端**（含自己）；
  - 客户端且 `ScopedPredictionKey.IsLocalClientKey()`：**本地先播**（预测），之后服务器多播回来时 `NetMulticast_..._Implementation`（`AbilitySystemComponent.cpp:1441`）看到 `PredictionKey.IsLocalClientKey()==true` → 跳过不重播；
  - 客户端不在预测窗口：静默丢弃。
- `InvokeGameplayCueEvent`（`:1261`）只有 `GameplayCueManager->HandleGameplayCue`，**只本机**，不看权威、不复制、不去重。
- 结论：ExecCalc 只在服务器跑 → `ExecuteGameplayCue` 走「服务器多播」；我们只要本机看、位置用本机数据 → 改成：
  `ExecCalc 只发 My_Event.PerfectBlock → Block GA 的 WaitGameplayEvent 收到 → IsLocallyControlled() 时 InvokeGameplayCueEvent(PerfectBlockCueTag) → 否则（服务器 + 操控者在客户端）Client_NotifyPerfectBlock(Attacker) → 客户端重放事件 → 客户端 GA 本地 Invoke`。
- `PerfectBlockCueTag` 必须填 **`GameplayCue.My_PerfectBlock`**（Cue 管理器按 GameplayCue.* 找通知资产），填成 `My_Event.PerfectBlock` 会静默不播。

## 129.3 Payload.Instigator 不是引擎填的

- `FGameplayEventData` 构造函数只把 Instigator/Target/OptionalObject 置空、EventMagnitude=0（`GameplayAbilityTypes.h:240`）；`HandleGameplayEvent`（`AbilitySystemComponent_Abilities.cpp:2237`）只转发 payload 指针；`SendGameplayEventToActor` 也透传。
- 引擎唯一自己填 Instigator 的地方是 `MonitoredTagChanged`（`:2352`，Tag 触发 GA 那条路）。
- 我们两处赋值：ExecCalc 完美格挡分支 `Payload.Instigator = SourceAvatar`（攻击者）；`Client_NotifyPerfectBlock_Implementation` 里 `Payload.Instigator = Attacker`（RPC 参数）。
- UE5.2 `Instigator` 是 `TObjectPtr<const AActor>`，`.Get()` 返回 `const AActor*`，赋给 `AActor*` 要 `const_cast`（同闪避 `My_AuraDodgeAbility.cpp:118`）。

## 129.4 弹反窗口与 MinHoldTime

- 窗口完全由蒙太奇 NotifyState 控制（Begin 挂 `My_State.ParryWindow`，End 摘），跟 C++ Timer 无关。
- 窗口真实时长 = `帧号 / 30 / BlockMontagePlayRate`（PlayRate 2.5、17→32 帧 → 0.227s~0.427s）。
- `MinHoldTime`（0.4s）只决定「松手后何时 EndAbility」：点按松手后等满 0.4s 才结束（期间 Blocking 仍挂、蒙太奇照播、窗口照开）；松手晚于它则立刻结束。
- **约束**：`MinHoldTime ≥ 窗口结束时间`，否则点按会在窗口结束前收招切掉尾巴（0.4 vs 0.427 差 27ms，建议 0.45）；反过来若比窗口开始还短，点按就弹不出完美。注释已写进 `My_AuraBlockAbility.h`。

## 129.5 完美格挡特效：堕落之主 2 拆解 + Niagara 七层

参考（30.2s 起 0.5s 内）：① 核心白闪 0.10s ② 水平长光 0.24s ③ 外环 0.34s ④ 内环延迟 0.04s ⑤ 放射尖刺 24 根 0.20~0.30s ⑥ 火星 40 颗 0.35~0.65s ⑦ 暖色余辉 0.50s。全部 HDR 加色 + Bloom，不循环。

资产位置（自建都进 MyBlueprints）：
- `Content/MyBlueprints/FX/Niagaras/NS_My_PerfectBlock`（`NS_PerfectDodgeTrail` 也挪到同目录）
- `Content/MyBlueprints/FX/Materials/`：`M_PerfectBlock_Add`（Additive + Unlit + ParticleColor + Texture × Intensity）+ `MI_PB_Flare / MI_PB_Streak / MI_PB_Impact`
- `Content/MyBlueprints/FX/Textures/`：`T_Flare_A / T_Flare_D / T_Impact_Flare`（从旧包 Migrate）
- 复用共享材质：`Content/Assets/Effects/Shared/` 的 `M_Ring`（环）、`M_DefaultSprite`（柔光）、`M_Spark`（星点）

5.2 Niagara 关键点：
- `Add Velocity` 的 `Velocity Mode = From Point` 自动算方向：`normalize(ParticlePos - VelocityOrigin)`，零向量用随机单位向量兜底；`Velocity Origin` 保持默认绑定 `ENGINE.EMITTER.SimulationPosition`（发射器位置），别改 (0,0,0)；参数叫 `Velocity Speed`（不是 Velocity Scale）。
- `Drag` 是阻力不是拉力；`Gravity Force` 的 `Gravity` 向量 (0,0,-350)。
- Sprite Renderer：`Alignment = Velocity Aligned` 让贴图长轴（Y）沿速度方向 → 8×70 的细长条变成向外的光针；`Unaligned` 是屏幕竖直；Render 才是真正把粒子画出来（前面模块只算数据）。
- 依赖（unmet dependencies）：
  - `Spawn Burst Instantaneous` 依赖 **Emitter State**（`EmitterLifeCycle`）；
  - `Scale Sprite Size` 依赖 **Particle State**（`UpdateAge`，它要 `Particles.NormalizedAge` 采样曲线）→ Particle State 放最上面；
  - `Add Velocity` 依赖 **Solve Forces and Velocity**（Post，Particle Update 求解器，力模块要放它上面）+ **Apply Initial Forces**（Particle Spawn）；点报错里的 Fix issue 自动加。
- `Emitter State → Life Cycle Mode = System` 没有 Loop 选项（跟随系统，系统播完自动结束）；改 Self 才会出现 Loop。
- **System 默认 `Loop Behavior = Infinite`**：系统不结束、过一段时间重播、Auto Destroy 也回收不了 → System 节点里改 **Once**。
- 曲线输入：`Scale Alpha` / `Scale Factor` 右侧小箭头 → `Float from Curve` → 点曲线加关键帧；横轴是归一化年龄 0~1（改 Lifetime 会自动等比拉长）。
- 调试：PIE `slomo 0.1`；时间轴顶部 240 fps 是帧率不是播放速度，用暂停 + 单步/拖播放头看。

## 129.6 Hitstop（完美格挡停帧）

- `My_GC_PerfectBlock::OnExecute` → `Get World → Get First Player Controller → Cast MY_BP_AuraController` → 自定义事件 `ApplyPerfectBlockHitStop(Attacker)`；玩家 Pawn 与攻击者 `Set Custom Time Dilation 0.02`，`HitStopTimerHandle` 0.09s 后恢复 1.0（别复用 `SlowMoTimeHandle`）；不动 Global Time Dilation。
- GC 的 `OnExecute` 是 const；`GetWorld()` 只在调用栈内有效（Static Cue 返回 `GameplayCueManager::CurrentWorld`），Timer 里为 null → 跨帧状态放 Controller。

## 129.7 清理与资源判断

- `Content/Realistic_Starter_VFX_Pack_Vol2`（111M）：唯一引用者是 `My_GC_PerfectBlock`；**GC 里旧的 `SpawnEmitterAtLocation`（P_Sparks_C）节点还没删干净**（资产里仍能搜到引用）→ 删节点 + 保存后再整包删。
- `FreeSampleAnimationSet`（44M）被 `AS_Dodge_Roll` 引用、`StylizedPortalShaders`（100M）被 `My_BP_Entrance` 引用、`Fantastic_Village_Pack`（1.2G）被 `My_BP_Chest` 引用 → 都不能直接删。
- UE5.2 兼容性：Fab 上 2025 年后的免费 Niagara 包（官方 Niagara Examples Pack 5.7、Muzzle Flash 5.4）5.2 打不开；Niagara Slash 支持 5.1–5.8 但和弹反不搭 → 自建最稳。

## 129.8 一句话总结

> **弹反 Cue 改成「事件 → 本机 Invoke + Client RPC 重放」只给拥有者看（ExecuteGameplayCue 是服务器多播）；FGameplayEventData 的 Instigator 全靠自己填；弹反窗口归 NotifyState、MinHoldTime 只决定松手后何时收招且必须 ≥ 窗口结束；特效用 7 个 emitter 的 Niagara（From Point 自动给方向、Velocity Aligned 拉成光针、Particle State 是 Scale Sprite Size 的前置依赖、System 要改 Once）；GC 换 Spawn System at Location + 删旧 Cascade 节点后再删旧包。**

## 130 Boss 战落地（一）：削韧/危招管线、Boss 类与招式调度器、伤害管线分阶段、蒙太奇与双球去重、死亡布娃娃与消融

## 130.1 一句话回顾

Boss（Grux）从 C++ 到蓝图全链路打通：削韧（Poise）与危招（Unblockable）走「Params → SetByCaller/DynamicAssetTag → ExecCalc → Context → HandleIncomingDamage」；`AEnemy_BossCharacter`（Threat 表 + ResetBoss）与 `UMy_BossCombatComponent`（招式表、权重随机、冷却读 GA 的 Cooldown GE）做调度；ExecCalc 与 HandleIncomingDamage 拆成 6 阶段管线；蓝图侧 5 GE + 5 GA + 4 蒙太奇（Slot `UpperBody`）+ 双刀双球去重；死亡布娃娃（`AddImpulse` bVelChange 必须 false）+ 消融（遍历所有材质槽、Weapon 空网格判空）。

## 130.2 削韧（Poise）与危招（Unblockable）：「通道 + 水源」

- 通道（C++）：
  - `FMy_DamageEffectParams` 加 `PoiseDamage`（float）、`bUnblockable`（bool）；`FMY_AuraGamePlayEffectContext` 加 `PoiseDamage`（NetSerialize 位 20，位数 21）。
  - `ApplyDamageEffect`：`AssignTagSetByCallerMagnitude(My_EffectData_Poise, Params.PoiseDamage)`；`bUnblockable` → `Spec->AddDynamicAssetTag(My_Attack_Unblockable)`。
  - `My_ExeCalc_Damage`：`bUnblockable = Spec.GetDynamicAssetTags().HasTag(My_Attack.Unblockable)`，`!bUnblockable` 才进 Blocking 分支；`SetPoiseDamage(Context, SetByCaller(My_EffectData_Poise))`。`Invulnerable`（无敌帧）分支在最前，不受影响。
  - `HandleIncomingDamage → HandleSurvivingDamage`：`PoiseDamage >= 阈值` 才 `TryActivate(HitReact)`（`AEnemy_Characte::CanBeInterruptedByPoise`：发怒后 `My_State.Enraged` 用 `EnragedPoiseThreshold`）。
- 水源（基类字段）：`My_AuraDamageGameplayAbility` 加 `PoiseDamage`（默认 0）、`bUnblockable`（默认 false），`MakeDamageEffectParamsFromClassDefaults` 里填进 Params。不加这两个字段，Make 打包出来的 Params 永远是 0/false（结构体有字段 ≠ 有人赋值）。
- 阈值：`AEnemy_Characte`：`bCanEnrage / EnrageHealthPercent 0.5 / PoiseThreshold 30 / EnragedPoiseThreshold 60 / bEnrageTriggered`；小怪阈值 0 = 任何伤害都硬直（行为不变）。
- **玩家侧没有 PoiseThreshold / 没有 HitReact GA** → Boss 攻击的 `PoiseDamage` 对玩家无效（削韧是单向的：玩家打 Boss 有效）；玩家韧性留 T2。
- `bStaggerOnParry`：完美格挡时攻击者是否吃 HitReact（ExecCalc 完美格挡分支读）；小怪 true，Boss 设 **false**（弹反 Boss 只免伤 + 特效 + Hitstop，不打断；打断 Boss 靠高削韧攻击）。

## 130.3 Boss 类与招式调度器

- `AEnemy_BossCharacter`（继承 `AEnemy_Characte`）：`AddThreat`（HandleIncomingDamage 按伤害记仇）、`GetThreatTarget`（最高仇恨；新目标要超当前 10% 且等 `TargetSwitchWindup` 0.5s 才换；没人记仇时回退 `IMy_Enemy_Interface::Execute_GetCombatTarget`）、`ResetBoss`（清仇恨/清 Enraged/回满血/回出生点 + 调组件 `ResetMoves`）。**暴露 `GetThreatTarget` 为 `UFUNCTION(BlueprintCallable)`**（BT Service 要调）。
- `UMy_BossCombatComponent`（挂在 Boss 蓝图）：`FMy_BossMove` = `AbilityTag / Weight / MinRange / MaxRange / bOnlyWhenEnraged / bOnlyBeforeEnraged`（**没有 Cooldown 字段**）；`Moves` 数组、`MinAttackInterval 0.6`、`EnragedMinAttackInterval 0.35`、`bShowDebug`。
  - `CanStartMove(Target)`（BT Service 写黑板 `bCanAttack`）、`TryActivateMove(Target)`（BT Task 调）、`IsBusy()`（`GetCurrentMinAttackInterval`：发怒用 0.35，或 `GetCurrentMontage() != nullptr`）、`ResetMoves()`。
  - 选招：`PickMoveIndex` 过滤可用（Tag 有效、权重>0、**不在冷却**、阶段、距离）→ 排除上一招 → 按 Weight 加权随机；只剩上一招可用时允许重复；无候选返回 `INDEX_NONE`。
  - **冷却不存组件**：`IsMoveOnCooldown(AbilityTag)` 遍历 `ASC->GetActivatableAbilities()` 找 `Spec.Ability->AbilityTags.HasTag(Tag)` 的 spec → `GetCooldownTags()`（Cooldown GE 的 GrantedTags）→ `ASC->HasAnyMatchingGameplayTags(*CooldownTags)`（与引擎 `CheckCooldown` 同款判定）。UE5.2 的 ASC 没有 `GetCooldownTimeRemaining`。
  - `TryActivateMove` 只有 `TryActivateAbilitiesByTag` 成功才更新 `LastMoveIndex/LastMoveTime`（失败不占冷却/间隔）。
  - `bOnlyWhenEnraged` 与 `bOnlyBeforeEnraged` 互斥；两个都不勾 = 两阶段都能用。

## 130.4 伤害管线分阶段重构

- `My_ExeCalc_Damage.cpp`：`Execute_Implementation` 只剩 6 步调用；`FMy_DamageCalcContext` 传数据；匿名命名空间 static 函数：`My_HandleDefense`（无敌帧/完美闪避、完美格挡/普通格挡）、`My_CaptureAttributes`、`My_ApplyResistance`、`My_ApplyBlock`、`My_ApplyArmor`、`My_ApplyCritical`、`My_ApplyRadialFalloff`；`My_DetermineDebuff` 原函数。
- `My_AuraAttributeSet.cpp::HandleIncomingDamage`：6 阶段（取伤害清零 → 扣血 → 致命/存活分流 → Boss 逻辑 → 表现 → Debuff），拆成私有成员：`ApplyHealthLoss / HandleFatalDamage / HandleSurvivingDamage / HandleBossLogic / ShowDamageFeedback / PlayMeleeImpactCue`。
- 踩坑：参数名 `IncomingDamage` 遮蔽属性成员 → C4458（项目警告当错误），改 `InDamage`。

## 130.5 蓝图侧（Boss 战）

- Boss 蓝图 `My_BP_Boss_Grux`（父类 `AEnemy_BossCharacter`）：Mesh=Grux、Anim Class=`Grux_AnimBlueprint`、`bCanEnrage`✓、`EnrageHealthPercent 0.5`、`PoiseThreshold 30`、`EnragedPoiseThreshold 60`、`bStaggerOnParry` **不勾**、`RightHandSockName = FX_Trail_R_01`、`LeftHandSockName = FX_Trail_L_01`、`MeleeHitRadius 200`、`MeleePerfectDodgeRadius 180`、`AIControllerClass = My_BP_AuraAIController`、`BehaviorTree = My_BT_Enemy`（临时）、挂 `My_BossCombatComponent` 招式表 4 行（Cleave3/Slam/Leap/Fireball，Fireball `bOnlyWhenEnraged`✓）。
- GE 5 个（父类 `GameplayEffect`，Has Duration，无 Modifier）：`My_GE_Boss_Cd_Cleave3 4s / Slam 8s / Leap 6s / Fireball 7s`（GrantedTags `My_CoolDown.Boss.*`，ini 注册）+ `My_GE_Boss_Invuln 1.5s`（GrantedTags `My_State.Invulnerable`）。
- GA 5 个：`My_GA_Boss_Cleave3/Slam/Leap`（复制 `My_GA_MeleeAttack`，父类 `My_AuraMelleAttack`→`My_AuraDamageGameplayAbility`）、`My_GA_Boss_Fireball`（复制 `My_GA_EnemyFIrebolt`）、`My_GA_Boss_Enrage`（新建 `My_AuraGameplayAbilityBase`）。Ability Tags = `My_Abilities.Boss.*`；Cooldown GE 填上（Enrage 不填）；固定蒙太奇（删 `Get Attack Montage → Random → Break → Set`）；`WaitGameplayEvent` EventTag = `My_Event.Montage.Boss.Cleave3/Slam/Leap`（ini 注册，`Only Trigger Once` 不勾）；`Get Weapon Sock Location` 的 SocketTag 引脚填 `My_CombatSocket.LeftHand/RightHand`；伤害参数 `Damage 20~30 / Physical / Poise 20 / bUnblockable`（Cleave3 false、Slam/Leap true）/ Debuff 0 / DeathImpulse 0；`Net Execution Policy = Server Only`。
- 双刀双球去重：Cleave3/Leap 左右各一次 `Get Weapon Sock Location` → 各一次 `GetLivePlayersWithRadius`（球心 = 对应刀尖）→ `HitActors` 数组每段 `Clear`，循环里 `Contains` 已在本段打过就跳过 → 同一段同一目标只结算一次；段与段之间不去重（四段 = 4 次伤害）。
- 蒙太奇：`My_AM_Boss_Cleave3`（`PrimaryAttack_FourStrikes`）、`My_AM_Boss_Slam`（`PrimaryAttack_RA`）、`My_AM_Boss_Leap`（`Stampede` → `Stampede_Knockup`，击飞帧挂通知）、`My_AM_Boss_Enrage`（`Ultimate_Roar`）；Slot = `UpperBody`；受击 `My_AM_Boss_HitReact`（`HitReact_Front`）需要全身播 → 给 `Grux_AnimBlueprint` 在 Output Pose 前加一个 `FullBody` Slot 节点，受击蒙太奇 Slot 改 `FullBody`。
- `AttackMontage` 数组（3 项：Cleave3/Slam/Leap；Enrage 不填）：`MontageTag = My_Montage.Attack.1/2/3`（Cue 查表 key）、`SocketTag` 留空（Cue 只用 ImpactSound 了）、`ImpactSound = Grux_Effort_PainHeavy_01`。Cue 链：`PlayMeleeImpactCue` 用 `GetCurrentMontage()` 在数组找 `Matched` → `CueParams.AggregatedSourceTags/TargetTags.AddTag(Matched->MontageTag)` → `My_GC_MeleeImpact` 用 `GetTaggedMontageByTag(Instigator, MontageTag)` 回数组找同 tag 项拿 `ImpactSound`（C++ `MyCharacter_Base.cpp:90` 遍历自己的 AttackMontage 数组）。
- MotionWarping：`My_UpdateFacingTarget`（`IMy_CombatInterface` 的 `BlueprintImplementableEvent`，只能蓝图实现）→ `Add or Update Warp Target from Location`（Warp Target Name `FacingTarget`）；Leap 蒙太奇上的 `MotionWarping` 通知 = `Root Motion Modifier` **Skew Warp**，`Warp Translation`✓ + `Ignore ZAxis`✓ + `Warp Rotation` Facing → Root Motion 位移缩放到玩家当时位置；`Moves` 里 Leap `MaxRange` 收窄到 900~1000（Skew Warp 太远不自然）。
- 出场动画：`Grux_AnimBlueprint` 自带 `LevelStart`，不用管。

## 130.6 崩溃与表现问题排查

- `AEnemy_Characte::PossessedBy`：Boss 蓝图 `AIControllerClass` 默认 `AAIController` → `Cast<AMy_AuraAIController>` 得 null → `AuraAIController->GetBlackboardComponent()` 崩（栈在 `FObjectHandle::Resolve`）；`BehaviorTree` 也为空。修：C++ 加判空 `if (AuraAIController == nullptr || BehaviorTree == nullptr) return;`；蓝图 `AIControllerClass = My_BP_AuraAIController`、`BehaviorTree` 填 BT。
- `BeginPlay` 的 `CastChecked<UMy_AuraUserWidget>(HealthBar->GetUserWidgetObject())`：Boss 蓝图 `HealthBar` 的 Widget Class 空 → `CastChecked` 失败 Fatal；改 `Cast` + 判空（`HealthBar ? Cast<...>(...) : nullptr`）。
- 血条不显示：`HealthBar`（WidgetComponent）的 `Space` 必须和哥布林一样 **`Screen`**（World 会按世界平面渲染被挡、编辑器里显示白板）；`Draw Size`/`Relative Scale`/`Pivot` 对齐哥布林。`My_WBP_EnemyHealthBar` 里 `BP Enemy Base` 的 Cast 要从 `MY_BP_Enemy_Base` 改成 C++ 基类 **`Enemy_Characte`**（Boss 不是 `MY_BP_Enemy_Base` 子类）。
- 死亡乱飞：`MulticastHandleDeath` 里 `AddImpulse(DeathImpulse, NAME_None, true)` 第三个参数 `bVelChange=true` 把 `DeathImpulse`（默认 14000）当**速度变化** → 140 m/s。改 `false`（按质量算冲量）；删掉临时加的 `bUseRagdollOnDeath`（所有敌人死亡都布娃娃）。
- 消融：`StartDissolveTimeline` 是 `BlueprintImplementableEvent`，Boss 蓝图自己实现（Timeline → `Set Scalar Parameter Value(Dissolve)` on MID）；`Dissolve()` 遍历 `GetNumMaterials()` 所有槽设同一个 MID；`Weapon` 空网格判空 `Weapon->GetSkinnedAsset() != nullptr`（Grux 武器合在角色网格里）；Grux 无专用消融材质 → 新建 `M_Grux_Dissolve`（Masked + T_Noise01 + Dissolve + Emissive 边缘）+ `MI_Grux_Dissolve`（5 槽共用一个 MID，全身同色消融，先这样）。
- 纹理流送池：`TEXTURE STREAMING POOL OVER 61 MiB BUDGET` → `DefaultEngine.ini` `r.Streaming.PoolSize` 1000 → 4000。
- `GetWeaponSockLocation` 参数名 `MontageTag` 改 **`SocketTag`**（它按 `My_CombatSocket.*` 取位置，和 MontageTag 无关）；蓝图节点引脚名随之变，编译后检查旧 GA 的连线。

## 130.7 一句话总结

> **削韧/危招靠「基类字段（水源）+ Params/SetByCaller/DynamicAssetTag（通道）+ ExecCalc 分流 + HandleIncomingDamage 阈值」；Boss 调度器不存冷却，读 GA 的 Cooldown GE（GetCooldownTags + HasAnyMatchingGameplayTags）；`AddImpulse` 的 bVelChange 是速度变化不是冲量；`Space=Screen` 才是头顶血条；Grux 双刀用 `FX_Trail_L_01/R_01` 两个 socket 各测一球 + HitActors 去重；MotionWarping 靠 Skew Warp 的 Warp Translation 对齐目标。**

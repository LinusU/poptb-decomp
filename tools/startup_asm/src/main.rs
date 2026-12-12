//! Local PE32 instruction round trip for unreconstructed startup contributions.
//! Keep the instruction identity (including short/near and operand direction)
//! and effective-address form. No original instruction bytes enter the assembler.
use iced_x86::{
    Code, Decoder, DecoderOptions, Encoder, Formatter, Instruction, IntelFormatter, OpKind,
    Register,
};
use std::collections::HashMap;
use std::io::{self, Read, Write};

fn decode(data: &[u8], ip: u64) {
    let mut fmt = IntelFormatter::new();
    for ins in Decoder::with_ip(32, data, ip, DecoderOptions::NONE) {
        assert!(!ins.is_invalid(), "invalid instruction at {:x}", ins.ip());
        let mut line = format!("{:08x} {:?}", ins.ip(), ins.code());
        if ins.has_rep_prefix() {
            line += " rep";
        }
        if ins.has_repne_prefix() {
            line += " repne";
        }
        if ins.has_lock_prefix() {
            line += " lock";
        }
        if ins.has_segment_prefix() {
            line += &format!(" seg:{:?}", ins.segment_prefix());
        }
        for (n, kind) in ins.op_kinds().enumerate() {
            line += &match kind {
                OpKind::Register => format!(" {:?}", ins.op_register(n as u32)),
                OpKind::NearBranch32 => format!(" target:{:08x}", ins.near_branch32()),
                OpKind::Memory => format!(
                    " mem:{:?}:{:?}:{}:{}:{:x}",
                    ins.memory_base(),
                    ins.memory_index(),
                    ins.memory_index_scale(),
                    ins.memory_displ_size(),
                    ins.memory_displacement32()
                ),
                OpKind::MemoryESDI | OpKind::MemoryESEDI | OpKind::MemorySegESI => {
                    format!(" {kind:?}")
                }
                _ => format!(" {kind:?}:{:x}", ins.immediate(n as u32)),
            };
        }
        let mut comment = String::new();
        fmt.format(&ins, &mut comment);
        println!("{line} ; {comment}");
    }
}

fn encode(source: &str, mut ip: u64) -> Vec<u8> {
    let codes: HashMap<_, _> = Code::values().map(|x| (format!("{x:?}"), x)).collect();
    let regs: HashMap<_, _> = Register::values().map(|x| (format!("{x:?}"), x)).collect();
    let mut enc = Encoder::new(32);
    for line in source.lines() {
        let mut words = line.split(';').next().unwrap().split_whitespace();
        let Some(address) = words.next() else {
            continue;
        };
        assert_eq!(
            u64::from_str_radix(address, 16).unwrap(),
            ip,
            "layout drift: {line}"
        );
        let mut ins = Instruction::default();
        ins.set_code(codes[words.next().unwrap()]);
        let mut n = 0;
        for word in words {
            let f: Vec<_> = word.split(':').collect();
            let kind = match f[0] {
                "rep" => {
                    ins.set_has_rep_prefix(true);
                    continue;
                }
                "repne" => {
                    ins.set_has_repne_prefix(true);
                    continue;
                }
                "lock" => {
                    ins.set_has_lock_prefix(true);
                    continue;
                }
                "seg" => {
                    ins.set_segment_prefix(regs[f[1]]);
                    continue;
                }
                "target" => {
                    ins.set_near_branch32(u32::from_str_radix(f[1], 16).unwrap());
                    OpKind::NearBranch32
                }
                "mem" => {
                    ins.set_memory_base(regs[f[1]]);
                    ins.set_memory_index(regs[f[2]]);
                    ins.set_memory_index_scale(f[3].parse().unwrap());
                    ins.set_memory_displ_size(f[4].parse().unwrap());
                    ins.set_memory_displacement32(u32::from_str_radix(f[5], 16).unwrap());
                    OpKind::Memory
                }
                "MemoryESDI" => OpKind::MemoryESDI,
                "MemoryESEDI" => OpKind::MemoryESEDI,
                "MemorySegESI" => OpKind::MemorySegESI,
                k if k.starts_with("Immediate") => {
                    let kind = OpKind::values().find(|x| format!("{x:?}") == k).unwrap();
                    ins.set_op_kind(n, kind);
                    ins.set_immediate_u64(n, u64::from_str_radix(f[1], 16).unwrap());
                    kind
                }
                reg => {
                    ins.set_op_register(n, regs[reg]);
                    OpKind::Register
                }
            };
            ins.set_op_kind(n, kind);
            n += 1;
        }
        assert_eq!(n, ins.op_count(), "wrong operand count: {line}");
        ip += enc
            .encode(&ins, ip)
            .unwrap_or_else(|e| panic!("{line}: {e}")) as u64;
    }
    enc.take_buffer()
}

fn main() {
    let args: Vec<_> = std::env::args().collect();
    let ip = u64::from_str_radix(&args[2], 16).unwrap();
    let mut data = vec![];
    io::stdin().read_to_end(&mut data).unwrap();
    match args[1].as_str() {
        "decode" => decode(&data, ip),
        "encode" => io::stdout()
            .write_all(&encode(std::str::from_utf8(&data).unwrap(), ip))
            .unwrap(),
        _ => panic!("expected decode or encode and hex VA"),
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn relative_calls_use_the_target_address() {
        let asm = "00401000 Call_rel32_32 target:00401010\n00401005 Retnd";
        assert_eq!(encode(asm, 0x401000), [0xe8, 11, 0, 0, 0, 0xc3]);
    }

    #[test]
    fn register_direction_and_address_forms_survive() {
        let asm = "00401000 Mov_r32_rm32 EBP ESP
                   00401002 Mov_r32_rm32 EAX mem:ESP:None:1:1:0
                   00401006 Mov_EAX_moffs32 seg:FS EAX mem:None:None:1:4:0";
        assert_eq!(
            encode(asm, 0x401000),
            [0x8b, 0xec, 0x8b, 0x44, 0x24, 0, 0x64, 0xa1, 0, 0, 0, 0]
        );
    }
}

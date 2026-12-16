import AppKit
import Foundation
import Vision

// Decode and OCR every original PNG without altering it. Index sheets are
// temporary review aids and are never used as evidence.
let arguments = CommandLine.arguments
guard arguments.count == 3 else {
    fputs("usage: inspect <list of PNG paths> <review directory>\n", stderr)
    exit(2)
}

let list = try String(contentsOfFile: arguments[1], encoding: .utf8)
let paths = list.split(separator: "\n").map(String.init)
let review = URL(fileURLWithPath: arguments[2], isDirectory: true)
try FileManager.default.createDirectory(at: review, withIntermediateDirectories: true)
let encoder = JSONEncoder()
let jsonFile = review.appendingPathComponent("ocr.jsonl")
FileManager.default.createFile(atPath: jsonFile.path, contents: nil)
let jsonOutput = try FileHandle(forWritingTo: jsonFile)
defer { try? jsonOutput.close() }

struct Observation: Codable {
    let text: String
    let x: CGFloat
    let y: CGFloat
    let width: CGFloat
    let height: CGFloat
}
struct Entry: Codable {
    let path: String
    let width: Int
    let height: Int
    let lines: [Observation]
}

let cols = 5
let rows = 4
let cell = CGSize(width: 225, height: 285)
let sheetSize = CGSize(width: cell.width * CGFloat(cols), height: cell.height * CGFloat(rows))

for start in stride(from: 0, to: paths.count, by: cols * rows) {
    try autoreleasepool {
        let sheet = NSImage(size: sheetSize)
        sheet.lockFocusFlipped(true)
        NSColor(white: 0.17, alpha: 1).setFill()
        NSBezierPath(rect: CGRect(origin: .zero, size: sheetSize)).fill()
        for index in start..<min(paths.count, start + cols * rows) {
            let path = paths[index]
            let url = URL(fileURLWithPath: path)
            guard let image = NSImage(contentsOf: url),
                  let bitmap = image.cgImage(forProposedRect: nil, context: nil, hints: nil) else {
                throw CocoaError(.fileReadCorruptFile, userInfo: [NSFilePathErrorKey: path])
            }
            let request = VNRecognizeTextRequest()
            request.recognitionLevel = .accurate
            request.usesLanguageCorrection = false
            try VNImageRequestHandler(cgImage: bitmap).perform([request])
            let lines = (request.results ?? []).compactMap { result -> Observation? in
                guard let candidate = result.topCandidates(1).first else { return nil }
                let box = result.boundingBox
                return Observation(text: candidate.string, x: box.minX, y: box.minY,
                                   width: box.width, height: box.height)
            }
            try jsonOutput.write(contentsOf: encoder.encode(
                Entry(path: path, width: bitmap.width, height: bitmap.height, lines: lines)))
            try jsonOutput.write(contentsOf: Data([10]))
            let n = index - start
            let origin = CGPoint(x: CGFloat(n % cols) * cell.width,
                                 y: CGFloat(n / cols) * cell.height)
            let scale = min((cell.width - 8) / CGFloat(bitmap.width),
                            (cell.height - 25) / CGFloat(bitmap.height))
            image.draw(in: CGRect(x: origin.x + 4, y: origin.y + 19,
                                  width: CGFloat(bitmap.width) * scale,
                                  height: CGFloat(bitmap.height) * scale),
                       from: .zero, operation: .sourceOver, fraction: 1,
                       respectFlipped: true, hints: nil)
            let label = url.pathComponents.suffix(3).joined(separator: "/")
            (label as NSString).draw(at: CGPoint(x: origin.x + 4, y: origin.y + 4),
                                     withAttributes: [.font: NSFont.monospacedSystemFont(ofSize: 8, weight: .regular),
                                                      .foregroundColor: NSColor.white])
        }
        sheet.unlockFocus()
        guard let bitmap = sheet.tiffRepresentation.flatMap({ NSBitmapImageRep(data: $0) }),
              let encoded = bitmap.representation(using: .png, properties: [:]) else {
            throw CocoaError(.fileWriteUnknown)
        }
        try encoded.write(to: review.appendingPathComponent(
            String(format: "sheet-%02d.png", start / (cols * rows) + 1)))
    }
}

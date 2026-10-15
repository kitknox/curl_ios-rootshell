// swift-tools-version: 6.2
import PackageDescription

let package = Package(
    name: "curl_ios-rootshell",
    platforms: [
        .iOS(.v18),
        .macCatalyst(.v18),
        .visionOS(.v26),
    ],
    products: [
        .library(name: "curl_ios", targets: ["curl_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "curl_ios",
            url: "https://github.com/kitknox/curl_ios-rootshell/releases/download/v0.2.2/curl_ios.xcframework.zip",
            checksum: "e287e7b8791a2c48670a695f9dc109a6f6dec69ac9ae119f78a43892b7ea5e1a"
        ),
    ]
)

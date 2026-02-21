// swift-tools-version:5.3
import PackageDescription

let package = Package(
    name: "curl_ios",
    products: [
        .library(name: "curl_ios", targets: ["curl_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "curl_ios",
            path: ".build/curl_ios.xcframework"
        ),
    ]
)
